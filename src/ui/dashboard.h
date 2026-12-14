#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QString>

class Dashboard : public QMainWindow
{
    Q_OBJECT

public:
    explicit Dashboard(QWidget *parent = nullptr);

private:
    QStackedWidget *pages;

    QWidget *createDashboard();
    QWidget *createTopicPage(const QString &topic);
    QWidget *createTheoryPage(const QString &topic, int backIndex);

    void openTopic(const QString &topic);
};

#endif