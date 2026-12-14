#include "dashboard.h"
#include "simulator_page.h"

#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTextBrowser>
#include <QMessageBox>
#include <QFrame>
#include <QStringList>

Dashboard::Dashboard(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("NovaOS - Operating System Simulator");
    resize(1250, 800);
    setMinimumSize(1000, 650);

    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #F5F0E6;
            color: #49372C;
            font-family: "Segoe UI";
        }

        QWidget#sidebar {
            background-color: #382820;
            border: none;
        }

        QWidget#sidebar QLabel {
            color: #F5E6D3;
            background: transparent;
            border: none;
        }

        QWidget#sidebar QLabel#logo {
            font-family: Georgia;
            font-size: 25px;
            font-weight: bold;
            color: #F5E6D3;
        }

        QWidget#sidebar QLabel#subtitle {
            font-family: Georgia;
            font-size: 13px;
            font-weight: bold;
            color: #CBA987;
        }

        QWidget#sidebar QLabel#menuTitle {
            color: #CBA987;
            font-size: 12px;
            font-weight: bold;
        }

        QWidget#sidebar QLabel#footer {
            color: #CBA987;
            font-size: 10px;
        }

        QWidget#sidebar QPushButton {
            background-color: transparent;
            color: #F5E6D3;
            border: none;
            border-radius: 7px;
            text-align: left;
            padding: 12px 12px;
            font-size: 12px;
        }

        QWidget#sidebar QPushButton:hover {
            background-color: #594233;
            color: #FFFFFF;
        }

        QLabel#pageTitle {
            font-family: Georgia;
            font-size: 34px;
            font-weight: bold;
            color: #382820;
        }

        QLabel#description {
            font-family: Georgia;
            font-size: 17px;
            color: #80634D;
        }

        QPushButton {
            background-color: #80634D;
            color: #FFFCF5;
            border: none;
            border-radius: 8px;
            padding: 12px 20px;
            font-size: 14px;
        }

        QPushButton:hover {
            background-color: #624936;
        }

        QPushButton#topicCard {
            background-color: #FFFCF5;
            color: #49372C;
            border: 1px solid #E5DDCE;
            border-radius: 12px;
            padding: 22px;
            text-align: left;
            font-size: 16px;
            font-weight: bold;
        }

        QPushButton#topicCard:hover {
            background-color: #EDE3D3;
            border: 1px solid #80634D;
        }

        QPushButton#actionButton {
            background-color: #49372C;
            color: #F5E6D3;
            font-weight: bold;
            padding: 14px;
        }

        QPushButton#actionButton:hover {
            background-color: #684B38;
        }

        QTextBrowser {
            background-color: #FFFCF5;
            color: #49372C;
            border: 1px solid #E5DDCE;
            border-radius: 10px;
            padding: 18px;
            font-size: 15px;
        }
    )");

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // LEFT SIDEBAR
    QWidget *sidebar = new QWidget;
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(245);

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(18, 26, 18, 20);
    sideLayout->setSpacing(9);

    QLabel *logo = new QLabel("NOVA OS");
    logo->setObjectName("logo");

    QLabel *subtitle = new QLabel("OPERATING SYSTEM\nSIMULATOR");
    subtitle->setObjectName("subtitle");

    sideLayout->addWidget(logo);
    sideLayout->addWidget(subtitle);
    sideLayout->addSpacing(28);

    QPushButton *homeButton = new QPushButton("⌂   Dashboard");
    sideLayout->addWidget(homeButton);

    QLabel *menuTitle = new QLabel("LEARNING MODULES");
    menuTitle->setObjectName("menuTitle");
    sideLayout->addSpacing(24);
    sideLayout->addWidget(menuTitle);

    QStringList sidebarTopics = {
        "Operating System",
        "Process Management",
        "Process Control Block (PCB)",
        "CPU Scheduling",
        "Process Synchronization",
        "Deadlock",
        "Memory Management",
        "Virtual Memory",
        "Page Replacement",
        "Disk Scheduling",
        "File System"
    };

    QStringList icons = {
        "◈", "▣", "▤", "◷", "⇄", "◇",
        "▦", "▧", "▥", "◉", "▤"
    };

    for (int i = 0; i < sidebarTopics.size(); ++i) {
        QPushButton *button = new QPushButton(
            icons[i] + "   " + sidebarTopics[i]
        );

        connect(button, &QPushButton::clicked, this,
                [this, sidebarTopics, i]() {
                    openTopic(sidebarTopics[i]);
                });

        sideLayout->addWidget(button);
    }

    sideLayout->addStretch();

    QLabel *footer = new QLabel("NovaOS v1.0 | C++ & Qt 6");
    footer->setObjectName("footer");
    sideLayout->addWidget(footer);

    // MAIN PAGE STACK
    pages = new QStackedWidget(this);
    pages->addWidget(createDashboard());

    connect(homeButton, &QPushButton::clicked, this, [this]() {
        pages->setCurrentIndex(0);
    });

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(pages, 1);
}

QWidget *Dashboard::createDashboard()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(45, 35, 45, 35);
    layout->setSpacing(20);

    QLabel *title = new QLabel("NovaOS");
    title->setObjectName("pageTitle");

    QLabel *description = new QLabel(
        "Operating System Simulator"
    );
    description->setObjectName("description");

    QLabel *intro = new QLabel(
        "Learn operating system concepts and explore practical algorithms."
    );
    intro->setWordWrap(true);
    intro->setStyleSheet("font-size: 15px;");

    layout->addWidget(title);
    layout->addWidget(description);
    layout->addWidget(intro);

    QLabel *sectionTitle = new QLabel("Course Topics");
    sectionTitle->setStyleSheet(
        "font-size: 22px; font-weight: bold; margin-top: 15px;"
    );
    layout->addWidget(sectionTitle);

    QStringList topics = {
        "Operating System",
        "Process Management",
        "Process Control Block (PCB)",
        "CPU Scheduling",
        "Process Synchronization",
        "Deadlock",
        "Memory Management",
        "Virtual Memory",
        "Page Replacement",
        "Disk Scheduling",
        "File System"
    };

    QGridLayout *grid = new QGridLayout;
    grid->setSpacing(15);

    for (int i = 0; i < topics.size(); i++) {
        QPushButton *button = new QPushButton(topics[i]);
        button->setObjectName("topicCard");
        button->setMinimumHeight(75);

        connect(button, &QPushButton::clicked, this,
                [this, topic = topics[i]]() {
                    openTopic(topic);
                });

        grid->addWidget(button, i / 3, i % 3);
    }

    layout->addLayout(grid);
    layout->addStretch();

    QLabel *footer = new QLabel("NovaOS | Operating System Learning Project");
    footer->setStyleSheet("color: #80634D;");
    layout->addWidget(footer);

    return page;
}

void Dashboard::openTopic(const QString &topic)
{
    QWidget *topicPage = createTopicPage(topic);
    pages->addWidget(topicPage);
    pages->setCurrentWidget(topicPage);
}

QWidget *Dashboard::createTopicPage(const QString &topic)
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(45, 35, 45, 35);
    layout->setSpacing(20);

    QPushButton *backButton = new QPushButton("← Back to Home");
    backButton->setMaximumWidth(170);

    connect(backButton, &QPushButton::clicked, this, [this]() {
        pages->setCurrentIndex(0);
    });

    QLabel *title = new QLabel(topic);
    title->setObjectName("pageTitle");

    QLabel *description = new QLabel(
        "Explore the theory and practical concepts of this topic."
    );
    description->setObjectName("description");

    QPushButton *theoryButton = new QPushButton("Explore Theory");
    theoryButton->setMinimumHeight(50);

    QPushButton *practicalButton = new QPushButton("Practical Simulator");
    practicalButton->setMinimumHeight(50);

    connect(theoryButton, &QPushButton::clicked, this,
            [this, topic]() {
                int backIndex = pages->currentIndex();

                QWidget *theoryPage =
                    createTheoryPage(topic, backIndex);

                pages->addWidget(theoryPage);
                pages->setCurrentWidget(theoryPage);
            });

    connect(practicalButton, &QPushButton::clicked, this,
            [this, topic]() {
                // Build the complete simulator page BEFORE adding it to the stack.
                // This avoids adding the simulator as a top-level stack page and
                // then re-parenting it, which could leave an empty-looking page.
                const int backIndex = pages->currentIndex();

                auto *container = new QWidget;
                auto *containerLayout = new QVBoxLayout(container);
                containerLayout->setContentsMargins(24, 20, 24, 20);
                containerLayout->setSpacing(12);

                auto *back = new QPushButton("← Back to Topic", container);
                back->setMaximumWidth(180);
                connect(back, &QPushButton::clicked, this, [this, backIndex]() {
                    pages->setCurrentIndex(backIndex);
                });

                auto *simulator = new SimulatorPage(topic, container);
                containerLayout->addWidget(back);
                containerLayout->addWidget(simulator, 1);

                pages->addWidget(container);
                pages->setCurrentWidget(container);
            });

    layout->addWidget(backButton);
    layout->addSpacing(15);
    layout->addWidget(title);
    layout->addWidget(description);
    layout->addSpacing(25);
    layout->addWidget(theoryButton);
    layout->addWidget(practicalButton);
    layout->addStretch();

    return page;
}

QWidget *Dashboard::createTheoryPage(
    const QString &topic,
    int backIndex
)
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(40, 30, 40, 30);
    layout->setSpacing(15);

    QPushButton *backButton = new QPushButton("← Back to Topic");
    backButton->setMaximumWidth(170);

    connect(backButton, &QPushButton::clicked, this,
            [this, backIndex]() {
                pages->setCurrentIndex(backIndex);
            });

    QLabel *title = new QLabel(topic + " - Theory");
    title->setObjectName("pageTitle");

    QTextBrowser *theory = new QTextBrowser;
    theory->setOpenExternalLinks(true);

    QString content;

    if (topic == "Operating System") {
        content = R"(
            <h2>Introduction</h2>
            <p>An Operating System (OS) is system software that manages
            computer hardware and software resources. It provides an
            interface between users and computer hardware.</p>

            <h2>Main Functions</h2>
            <ul>
                <li>Process Management</li>
                <li>Memory Management</li>
                <li>File Management</li>
                <li>Device Management</li>
                <li>Security and Protection</li>
            </ul>

            <h2>Types of Operating Systems</h2>
            <ul>
                <li>Batch Operating System</li>
                <li>Time-Sharing Operating System</li>
                <li>Distributed Operating System</li>
                <li>Real-Time Operating System</li>
                <li>Network Operating System</li>
            </ul>
        )";
    }
    else if (topic == "Process Management") {
        content = R"(
            <h2>Introduction</h2>
            <p>Process management is the activity of managing processes
            during their execution in an operating system.</p>

            <h2>Process States</h2>
            <ul>
                <li>New: Process is being created.</li>
                <li>Ready: Process is waiting for CPU time.</li>
                <li>Running: Process is being executed.</li>
                <li>Waiting: Process is waiting for an event.</li>
                <li>Terminated: Process has finished execution.</li>
            </ul>

            <h2>Main Activities</h2>
            <ul>
                <li>Process creation and termination</li>
                <li>Process scheduling</li>
                <li>Process synchronization</li>
                <li>Communication between processes</li>
            </ul>
        )";
    }
    else if (topic == "Process Control Block (PCB)") {
        content = R"(
            <h2>What is PCB?</h2>
            <p>A Process Control Block (PCB) is a data structure maintained
            by the operating system for every process.</p>

            <h2>Information Stored in PCB</h2>
            <ul>
                <li>Process ID (PID)</li>
                <li>Process State</li>
                <li>Program Counter</li>
                <li>CPU Registers</li>
                <li>CPU Scheduling Information</li>
                <li>Memory Management Information</li>
                <li>I/O Status Information</li>
            </ul>

            <h2>Importance</h2>
            <p>The PCB helps the operating system track processes and
            perform context switching.</p>
        )";
    }
    else if (topic == "CPU Scheduling") {
        content = R"(
            <h2>Introduction</h2>
            <p>CPU Scheduling is the method used by an operating system
            to select a process from the ready queue for execution.</p>

            <h2>Scheduling Algorithms</h2>
            <ul>
                <li>FCFS: First Come First Served</li>
                <li>SJF: Shortest Job First</li>
                <li>Priority Scheduling</li>
                <li>Round Robin Scheduling</li>
            </ul>

            <h2>Important Terms</h2>
            <ul>
                <li>Arrival Time: Time when a process enters the ready queue.</li>
                <li>Burst Time: CPU time required by a process.</li>
                <li>Waiting Time: Time spent waiting in the ready queue.</li>
                <li>Turnaround Time: Completion time minus arrival time.</li>
            </ul>

            <h2>Scheduling Criteria</h2>
            <ul>
                <li>CPU Utilization</li>
                <li>Throughput</li>
                <li>Waiting Time</li>
                <li>Turnaround Time</li>
                <li>Response Time</li>
            </ul>
        )";
    }
    else if (topic == "Process Synchronization") {
        content = R"(
            <h2>Introduction</h2>
            <p>Process synchronization coordinates processes that share
            resources to prevent inconsistent results.</p>

            <h2>Critical Section</h2>
            <p>A critical section is the part of a program where shared
            data or resources are accessed.</p>

            <h2>Race Condition</h2>
            <p>A race condition occurs when the result depends on the
            order or timing of process execution.</p>

            <h2>Synchronization Tools</h2>
            <ul>
                <li>Mutex Locks</li>
                <li>Semaphores</li>
                <li>Monitors</li>
            </ul>

            <h2>Critical Section Requirements</h2>
            <ul>
                <li>Mutual Exclusion</li>
                <li>Progress</li>
                <li>Bounded Waiting</li>
            </ul>
        )";
    }
    else if (topic == "Deadlock") {
        content = R"(
            <h2>Introduction</h2>
            <p>Deadlock is a situation in which a group of processes
            cannot continue because each process is waiting for a
            resource held by another process.</p>

            <h2>Four Necessary Conditions</h2>
            <ul>
                <li>Mutual Exclusion</li>
                <li>Hold and Wait</li>
                <li>No Preemption</li>
                <li>Circular Wait</li>
            </ul>

            <h2>Deadlock Handling</h2>
            <ul>
                <li>Deadlock Prevention</li>
                <li>Deadlock Avoidance</li>
                <li>Deadlock Detection</li>
                <li>Deadlock Recovery</li>
            </ul>

            <h2>Banker's Algorithm</h2>
            <p>Banker's Algorithm is a deadlock avoidance algorithm
            that checks whether granting a resource request keeps
            the system in a safe state.</p>
        )";
    }
    else if (topic == "Memory Management") {
        content = R"(
            <h2>Introduction</h2>
            <p>Memory management is the process of controlling and
            coordinating computer memory.</p>

            <h2>Main Functions</h2>
            <ul>
                <li>Memory allocation</li>
                <li>Memory deallocation</li>
                <li>Memory protection</li>
                <li>Address translation</li>
            </ul>

            <h2>Memory Allocation Methods</h2>
            <ul>
                <li>First Fit</li>
                <li>Best Fit</li>
                <li>Worst Fit</li>
            </ul>

            <h2>Memory Concepts</h2>
            <ul>
                <li>Internal Fragmentation</li>
                <li>External Fragmentation</li>
                <li>Paging</li>
                <li>Segmentation</li>
            </ul>
        )";
    }
    else if (topic == "Virtual Memory") {
        content = R"(
            <h2>Introduction</h2>
            <p>Virtual memory allows a process to execute without
            requiring all of its instructions and data to be in
            physical memory at the same time.</p>

            <h2>Important Concepts</h2>
            <ul>
                <li>Paging</li>
                <li>Segmentation</li>
                <li>Demand Paging</li>
                <li>Page Fault</li>
                <li>Page Table</li>
            </ul>

            <h2>Advantages</h2>
            <ul>
                <li>Allows larger programs to execute.</li>
                <li>Improves memory utilization.</li>
                <li>Supports multiprogramming.</li>
            </ul>
        )";
    }
    else if (topic == "Page Replacement") {
        content = R"(
            <h2>Introduction</h2>
            <p>Page replacement is used when a page fault occurs
            and there is no free frame available in physical memory.</p>

            <h2>Page Replacement Algorithms</h2>
            <ul>
                <li>FIFO: Replaces the page that entered memory first.</li>
                <li>LRU: Replaces the page that has not been used for the longest time.</li>
                <li>Optimal: Replaces the page that will not be used for the longest time in the future.</li>
            </ul>

            <h2>Page Fault</h2>
            <p>A page fault occurs when a process accesses a page
            that is not currently available in physical memory.</p>
        )";
    }
    else if (topic == "Disk Scheduling") {
        content = R"(
            <h2>Introduction</h2>
            <p>Disk scheduling determines the order in which disk
            I/O requests are serviced.</p>

            <h2>Disk Scheduling Algorithms</h2>
            <ul>
                <li>FCFS: First Come First Served</li>
                <li>SSTF: Shortest Seek Time First</li>
                <li>SCAN: Disk arm moves in one direction and then reverses.</li>
                <li>C-SCAN: Disk arm services requests in one direction.</li>
                <li>LOOK: Similar to SCAN, but reverses at the last request.</li>
                <li>C-LOOK: Similar to C-SCAN, but jumps between request limits.</li>
            </ul>

            <h2>Objective</h2>
            <p>The main objective is to reduce seek time and improve
            disk performance.</p>
        )";
    }
    else if (topic == "File System") {
        content = R"(
            <h2>Introduction</h2>
            <p>A file system is the method used by an operating system
            to organize, store, retrieve, and manage files.</p>

            <h2>File Operations</h2>
            <ul>
                <li>Create</li>
                <li>Open</li>
                <li>Read</li>
                <li>Write</li>
                <li>Close</li>
                <li>Delete</li>
            </ul>

            <h2>File Allocation Methods</h2>
            <ul>
                <li>Contiguous Allocation</li>
                <li>Linked Allocation</li>
                <li>Indexed Allocation</li>
            </ul>

            <h2>Directory Structure</h2>
            <p>Directories organize files and help users locate
            stored information.</p>
        )";
    }
    else {
        content = "<h2>Theory Not Available</h2>"
                  "<p>Content for this topic will be added later.</p>";
    }

    theory->setHtml(content);

    layout->addWidget(backButton);
    layout->addWidget(title);
    layout->addWidget(theory);

    return page;
}