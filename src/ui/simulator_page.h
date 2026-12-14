#ifndef NOVAOS_SIMULATOR_PAGE_H
#define NOVAOS_SIMULATOR_PAGE_H

#include <QWidget>
#include <QString>

class QComboBox;
class QLineEdit;
class QPlainTextEdit;
class QTextBrowser;
class QLabel;

class SimulatorPage : public QWidget
{
    Q_OBJECT
public:
    explicit SimulatorPage(const QString& topic, QWidget *parent = nullptr);

private:
    QString topicName;
    QComboBox *algorithmBox;
    QLineEdit *optionsEdit;
    QPlainTextEdit *inputEdit;
    QTextBrowser *outputBrowser;
    QLabel *formatLabel;

    void runSimulation();
    void loadExample();
};

#endif
