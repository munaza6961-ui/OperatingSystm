#include "simulator_page.h"

#include "cpu_scheduling.h"
#include "disk_scheduling.h"
#include "memory_management.h"
#include "page_replacement.h"
#include "synchronization.h"
#include "bankers_algorithm.h"

#include <QComboBox>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QTextBrowser>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QStringList>
#include <QRegularExpression>

#include <sstream>
#include <stdexcept>

using namespace novaos;

namespace {
QStringList splitCsv(const QString& line) {
    QStringList values = line.split(',', Qt::SkipEmptyParts);
    for (QString& value : values) value = value.trimmed();
    return values;
}
std::vector<int> parseInts(const QString& line) {
    std::vector<int> out;
    for (const QString& part : splitCsv(line)) {
        bool ok = false;
        int value = part.toInt(&ok);
        if (!ok) throw std::runtime_error("Please enter comma-separated whole numbers.");
        out.push_back(value);
    }
    return out;
}
QString htmlEscape(const std::string& s) {
    return QString::fromStdString(s).toHtmlEscaped();
}
QString metricTable(const std::vector<ProcessMetrics>& rows) {
    QString html = "<table border='1' cellspacing='0' cellpadding='6'><tr>"
                   "<th>Process</th><th>AT</th><th>BT</th><th>Priority</th>"
                   "<th>CT</th><th>TAT</th><th>WT</th></tr>";
    for (const auto& p : rows) {
        html += "<tr><td>" + htmlEscape(p.id) + "</td><td>" +
            QString::number(p.arrivalTime) + "</td><td>" +
            QString::number(p.burstTime) + "</td><td>" +
            QString::number(p.priority) + "</td><td>" +
            QString::number(p.completionTime) + "</td><td>" +
            QString::number(p.turnaroundTime) + "</td><td>" +
            QString::number(p.waitingTime) + "</td></tr>";
    }
    return html + "</table>";
}
}

SimulatorPage::SimulatorPage(const QString& topic, QWidget *parent)
    : QWidget(parent), topicName(topic)
{
    setStyleSheet(R"(
        QWidget { background:#F5F0E6; color:#49372C; font-family:"Segoe UI"; }
        QLabel#heading { font-family:Georgia; font-size:28px; font-weight:bold; color:#382820; }
        QComboBox, QLineEdit, QPlainTextEdit {
            background:#FFFCF5; border:1px solid #DCCFBD; border-radius:7px;
            padding:8px; color:#49372C;
        }
        QPushButton { background:#49372C; color:#FFFCF5; border:0; border-radius:7px; padding:10px 18px; }
        QPushButton:hover { background:#684B38; }
        QTextBrowser { background:#FFFCF5; border:1px solid #E5DDCE; border-radius:8px; padding:12px; }
    )");

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 25, 32, 25);
    auto *heading = new QLabel(topic + " Simulator");
    heading->setObjectName("heading");
    layout->addWidget(heading);

    algorithmBox = new QComboBox(this);
    if (topic == "CPU Scheduling")
        algorithmBox->addItems({"FCFS", "SJF (Non-preemptive)", "SRTF", "Priority (Non-preemptive)", "Round Robin"});
    else if (topic == "Disk Scheduling")
        algorithmBox->addItems({"FCFS", "SSTF", "SCAN", "C-SCAN", "LOOK", "C-LOOK"});
    else if (topic == "Memory Management")
        algorithmBox->addItems({"First Fit", "Best Fit", "Worst Fit"});
    else if (topic == "Page Replacement" || topic == "Virtual Memory")
        algorithmBox->addItems({"FIFO", "LRU", "Optimal"});
    else if (topic == "Process Synchronization")
        algorithmBox->addItems({"Producer-Consumer", "Semaphore"});
    else if (topic == "Deadlock")
        algorithmBox->addItems({"Banker's Algorithm"});
    else
        algorithmBox->addItems({"Educational overview"});

    auto *form = new QFormLayout;
    form->addRow("Algorithm:", algorithmBox);
    optionsEdit = new QLineEdit(this);
    form->addRow("Extra options:", optionsEdit);
    inputEdit = new QPlainTextEdit(this);
    inputEdit->setMinimumHeight(155);
    formatLabel = new QLabel(this);
    formatLabel->setWordWrap(true);
    layout->addLayout(form);
    layout->addWidget(new QLabel("Input data:"));
    layout->addWidget(inputEdit);
    layout->addWidget(formatLabel);

    auto *buttons = new QHBoxLayout;
    auto *runButton = new QPushButton("Run Simulation", this);
    auto *clearButton = new QPushButton("Clear", this);
    buttons->addWidget(runButton);
    buttons->addWidget(clearButton);
    buttons->addStretch();
    layout->addLayout(buttons);

    outputBrowser = new QTextBrowser(this);
    outputBrowser->setMinimumHeight(220);
    layout->addWidget(outputBrowser, 1);

    connect(runButton, &QPushButton::clicked, this, &SimulatorPage::runSimulation);
    // Keep sample inputs/options in sync with the selected algorithm.
    connect(algorithmBox, &QComboBox::currentTextChanged,
            this, [this](const QString&) { loadExample(); });
    connect(clearButton, &QPushButton::clicked, this, [this]() {
        inputEdit->clear(); optionsEdit->clear(); outputBrowser->clear();
    });
    loadExample();
}

void SimulatorPage::loadExample()
{
    const QString a = algorithmBox->currentText();
    if (topicName == "CPU Scheduling") {
        optionsEdit->setPlaceholderText("Round Robin quantum (e.g. 2)");
        optionsEdit->setText(a == "Round Robin" ? "2" : "");
        formatLabel->setText("Example for " + a + ". One process per line: ProcessID,ArrivalTime,BurstTime,Priority. Lower priority number = higher priority.");
        inputEdit->setPlainText("P1,0,5,2\nP2,1,3,1\nP3,2,1,3");
    } else if (topicName == "Disk Scheduling") {
        optionsEdit->setPlaceholderText("Initial head,disk size,direction (L/R),head latency (ms/cylinder)");
        optionsEdit->setText("53,200,R,0.5");
        formatLabel->setText("Example for " + a + ". Enter disk requests as comma-separated cylinder numbers. Extra options: initialHead,diskSize,R-or-L,head latency rate in ms/cylinder.");
        inputEdit->setPlainText("98,183,37,122,14,124,65,67");
    } else if (topicName == "Memory Management") {
        optionsEdit->setPlaceholderText("Process sizes (comma-separated)");
        optionsEdit->setText("212,417,112,426");
        formatLabel->setText("Example for " + a + ". Input line: memory block sizes. Extra options: process sizes. Each process is allocated to at most one block.");
        inputEdit->setPlainText("100,500,200,300,600");
    } else if (topicName == "Page Replacement" || topicName == "Virtual Memory") {
        optionsEdit->setPlaceholderText("Number of frames");
        optionsEdit->setText("3");
        formatLabel->setText("Example for " + a + ". Input line: page reference string. Extra options: frame count.");
        inputEdit->setPlainText("7,0,1,2,0,3,0,4,2,3,0,3,2");
    } else if (topicName == "Process Synchronization") {
        optionsEdit->setPlaceholderText("Buffer capacity (Producer-Consumer) or initial semaphore count");
        optionsEdit->setText(algorithmBox->currentIndex() == 0 ? "2" : "1");
        formatLabel->setText("Example for " + a + ". Producer-Consumer: comma-separated items. Semaphore: operations separated by commas (wait,signal).");
        inputEdit->setPlainText(algorithmBox->currentIndex() == 0 ? "10,20,30,40" : "wait,wait,signal,wait");
    } else if (topicName == "Deadlock") {
        optionsEdit->clear();
        optionsEdit->setPlaceholderText("No extra options required");
        formatLabel->setText("Example for " + a + ". Three sections separated by |. Rows are semicolon-separated; values in each row are comma-separated.");
        inputEdit->setPlainText("0,1,0;2,0,0;3,0,2;2,1,1;0,0,2 | 7,5,3;3,2,2;9,0,2;2,2,2;4,3,3 | 3,3,2");
    } else {
        formatLabel->setText("This topic currently provides theory rather than a practical algorithm.");
        optionsEdit->clear();
        optionsEdit->setPlaceholderText("No options");
        inputEdit->clear();
    }
    outputBrowser->clear();
}

void SimulatorPage::runSimulation()
{
    try {
        QString html = "<h2>Simulation Results</h2>";
        const QString selected = algorithmBox->currentText();

        if (topicName == "CPU Scheduling") {
            std::vector<Process> processes;
            const QStringList lines = inputEdit->toPlainText().split('\n', Qt::SkipEmptyParts);
            for (const QString& line : lines) {
                QStringList c = line.split(',', Qt::KeepEmptyParts);
                if (c.size() < 3 || c.size() > 4) throw std::runtime_error("Each process line must be ID,Arrival,Burst[,Priority].");
                bool okA=false, okB=false, okP=true;
                int at=c[1].trimmed().toInt(&okA), bt=c[2].trimmed().toInt(&okB);
                int pr= c.size()==4 ? c[3].trimmed().toInt(&okP) : 1;
                if (!okA || !okB || !okP) throw std::runtime_error("Invalid numeric value in process row.");
                processes.push_back({c[0].trimmed().toStdString(), at, bt, pr});
            }
            CpuAlgorithm alg = CpuAlgorithm::FCFS;
            if (selected.startsWith("SJF")) alg=CpuAlgorithm::SJF;
            else if (selected == "SRTF") alg=CpuAlgorithm::SRTF;
            else if (selected.startsWith("Priority")) alg=CpuAlgorithm::Priority;
            else if (selected == "Round Robin") alg=CpuAlgorithm::RoundRobin;
            bool ok=false; int quantum=optionsEdit->text().toInt(&ok);
            auto r=CpuScheduling::run(processes, alg, alg==CpuAlgorithm::RoundRobin ? (ok?quantum:0) : 1);
            html += "<h3>Gantt Chart</h3><p>";
            for (const auto& g:r.gantt)
                html += "[" + QString::number(g.startTime) + " - " + QString::number(g.endTime) +
                        ": <b>" + htmlEscape(g.processId) + "</b>] &nbsp;";
            html += "</p>" + metricTable(r.processes);
            html += "<p><b>Average Waiting Time:</b> " + QString::number(r.averageWaitingTime,'f',2) +
                    "<br><b>Average Turnaround Time:</b> " + QString::number(r.averageTurnaroundTime,'f',2) + "</p>";
            html += "<p>CT = completion time; TAT = CT - arrival time; WT = TAT - burst time.</p>";
        } else if (topicName == "Disk Scheduling") {
            auto req=parseInts(inputEdit->toPlainText().replace('\n', ','));
            QStringList opt=optionsEdit->text().split(',',Qt::SkipEmptyParts);
            if(opt.size()!=4) throw std::runtime_error("Extra options must be initialHead,diskSize,R-or-L,head latency rate in ms/cylinder.");
            bool ok1=false,ok2=false; int head=opt[0].trimmed().toInt(&ok1), size=opt[1].trimmed().toInt(&ok2);
            if(!ok1||!ok2) throw std::runtime_error("Invalid disk head or size.");
            bool okRate=false;
            double headLatencyRate=opt[3].trimmed().toDouble(&okRate);
            if(!okRate) throw std::runtime_error("Enter a valid head latency rate in milliseconds per cylinder.");
            DiskAlgorithm alg=DiskAlgorithm::FCFS;
            if(selected=="SSTF") alg=DiskAlgorithm::SSTF; else if(selected=="SCAN") alg=DiskAlgorithm::SCAN;
            else if(selected=="C-SCAN") alg=DiskAlgorithm::CSCAN; else if(selected=="LOOK") alg=DiskAlgorithm::LOOK;
            else if(selected=="C-LOOK") alg=DiskAlgorithm::CLOOK;
            auto r=DiskScheduling::run(req,head,size,alg,opt[2].trimmed().toUpper()=="L"?DiskDirection::Left:DiskDirection::Right,headLatencyRate);
            html += "<p><b>Head sequence:</b> ";
            for(const auto& s:r.sequence) html += QString::number(s.cylinder)+" (+"+QString::number(s.movementFromPrevious)+") → ";
            html += "</p><p><b>Total head movement:</b> "+QString::number(r.totalHeadMovement)+
                    "<br><b>Average movement/request:</b> "+QString::number(r.averageMovementPerRequest,'f',2)+
                    "<br><b>Head latency rate:</b> "+QString::number(headLatencyRate,'f',2)+" ms/cylinder"+
                    "<br><b>Total seek time:</b> "+QString::number(r.totalSeekTimeMs,'f',2)+" ms"+
                    "<br><b>Average seek time/request:</b> "+QString::number(r.averageSeekTimePerRequestMs,'f',2)+" ms</p>";
        } else if (topicName == "Memory Management") {
            auto blocks=parseInts(inputEdit->toPlainText().replace('\n', ','));
            auto sizes=parseInts(optionsEdit->text());
            AllocationStrategy s=selected=="Best Fit"?AllocationStrategy::BestFit:
                selected=="Worst Fit"?AllocationStrategy::WorstFit:AllocationStrategy::FirstFit;
            auto r=MemoryManagement::allocate(blocks,sizes,s);
            html += "<table border='1' cellpadding='6'><tr><th>Process</th><th>Size</th><th>Allocated Block</th><th>Status</th></tr>";
            for(const auto& x:r.allocations)
                html += "<tr><td>P"+QString::number(x.processId)+"</td><td>"+QString::number(x.processSize)+
                    "</td><td>"+(x.allocated?QString::number(x.blockId):QString("-"))+"</td><td>"+
                    (x.allocated?QString("Allocated"):QString("Not allocated"))+"</td></tr>";
            html += "</table><p>Allocated: "+QString::number(r.allocatedCount)+" | Not allocated: "+QString::number(r.unallocatedCount)+"</p>";
            html += "<p><b>Remaining block sizes:</b> ";
            for(const auto& b:r.blocks) html += "B"+QString::number(b.id)+": "+QString::number(b.remainingSize)+" &nbsp;";
        } else if (topicName == "Page Replacement" || topicName == "Virtual Memory") {
            auto refs=parseInts(inputEdit->toPlainText().replace('\n', ','));
            bool ok=false; int frames=optionsEdit->text().toInt(&ok);
            if(!ok) throw std::runtime_error("Enter a valid frame count in Extra options.");
            PageAlgorithm a=selected=="LRU"?PageAlgorithm::LRU:selected=="Optimal"?PageAlgorithm::Optimal:PageAlgorithm::FIFO;
            auto r=PageReplacement::run(refs,frames,a);
            html += "<table border='1' cellpadding='5'><tr><th>Page</th>";
            for(int i=0;i<frames;++i) html += "<th>Frame "+QString::number(i+1)+"</th>";
            html += "<th>Result</th></tr>";
            for(const auto& st:r.steps) {
                html += "<tr><td>"+QString::number(st.page)+"</td>";
                for(int v:st.frames) html += "<td>"+(v<0?QString("-"):QString::number(v))+"</td>";
                html += "<td>"+(st.hit?QString("HIT"):QString("FAULT"))+"</td></tr>";
            }
            html += "</table><p><b>Page hits:</b> "+QString::number(r.pageHits)+
                    " | <b>Page faults:</b> "+QString::number(r.pageFaults)+"</p>";
        } else if (topicName == "Process Synchronization") {
            if(selected=="Producer-Consumer") {
                auto items=parseInts(inputEdit->toPlainText().replace('\n', ','));
                bool ok=false; int cap=optionsEdit->text().toInt(&ok);
                if(!ok) throw std::runtime_error("Enter buffer capacity in Extra options.");
                auto r=Synchronization::producerConsumer(items,cap);
                html += "<p><b>Event log</b></p><ol>";
                for(const auto& e:r.log) html += "<li>"+QString::fromStdString(e.message)+" (value "+QString::number(e.value)+")</li>";
                html += "</ol><p><b>Final buffer:</b> ";
                for(int v:r.finalBuffer) html += QString::number(v)+" ";
            } else {
                bool ok=false; int initial=optionsEdit->text().toInt(&ok);
                if(!ok) throw std::runtime_error("Enter initial semaphore count in Extra options.");
                QStringList ops=splitCsv(inputEdit->toPlainText().replace('\n', ','));
                std::vector<std::string> operations;
                for(const auto& op:ops) operations.push_back(op.toStdString());
                auto log=Synchronization::semaphoreSimulation(initial,operations);
                html += "<ol>";
                for(const auto& e:log) html += "<li>"+QString::fromStdString(e.message)+" Current count: "+QString::number(e.value)+"</li>";
                html += "</ol>";
            }
        } else if (topicName == "Deadlock") {
            QStringList sections=inputEdit->toPlainText().split('|');
            if(sections.size()!=3) throw std::runtime_error("Enter Allocation | Maximum | Available.");
            auto parseMatrix=[](const QString& text) {
                std::vector<std::vector<int>> matrix;
                for(const QString& row:text.split(';',Qt::SkipEmptyParts)) matrix.push_back(parseInts(row));
                return matrix;
            };
            auto allocation=parseMatrix(sections[0]);
            auto maximum=parseMatrix(sections[1]);
            auto available=parseInts(sections[2]);
            auto r=BankersAlgorithm::checkSafety(allocation,maximum,available);
            html += "<h3>"+QString::fromStdString(r.message)+"</h3><p><b>Need Matrix</b></p><table border='1' cellpadding='5'>";
            for(std::size_t i=0;i<r.need.size();++i) {
                html += "<tr><td>P"+QString::number(i)+"</td>";
                for(int v:r.need[i]) html += "<td>"+QString::number(v)+"</td>";
                html += "</tr>";
            }
            html += "</table><p><b>Safe sequence:</b> ";
            for(int p:r.safeSequence) html += "P"+QString::number(p)+" → ";
        } else {
            html += "<p>This topic is theory-only in the current project plan.</p>";
        }
        outputBrowser->setHtml(html);
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Input / Simulation Error", ex.what());
    }
}
