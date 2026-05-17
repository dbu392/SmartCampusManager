#ifndef SECURITYCHECKWINDOW_H
#define SECURITYCHECKWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>

class SecurityCheckWindow : public QWidget
{
    Q_OBJECT

public:
    explicit SecurityCheckWindow(int userId, const QString &role, QWidget *parent = nullptr);

private slots:
    void searchItem();

private:
    int m_userId;
    QString m_role;

    QLineEdit *serialEdit;
    QPushButton *searchBtn;
    QTableWidget *table;
    QLabel *resultLabel;
    QPushButton *allowExitBtn;
    QPushButton *denyExitBtn;
    QPushButton *clearBtn;
    void setupUI();
};

#endif