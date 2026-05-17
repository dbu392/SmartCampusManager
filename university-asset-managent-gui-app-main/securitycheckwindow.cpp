#include "securitycheckwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDatabase>

SecurityCheckWindow::SecurityCheckWindow(int userId,
                                         const QString &role,
                                         QWidget *parent)
    : QWidget(parent), m_userId(userId), m_role(role)
{
    setWindowFlags(
        Qt::Window |
        Qt::WindowMinimizeButtonHint |
        Qt::WindowMaximizeButtonHint |
        Qt::WindowCloseButtonHint
        );

    setupUI();
}

void SecurityCheckWindow::setupUI()
{
    setWindowTitle("Security Exit Check");
    setMinimumSize(800, 500);

    setStyleSheet(R"(
    QWidget {
        background-color:#11111b;
        color:#cdd6f4;
        font-family:Segoe UI;
    }

    QLabel#title {
        font-size:26px;
        font-weight:bold;
        color:#cba6f7;
    }

    QLineEdit {
        background:#313244;
        color:#cdd6f4;
        border:1px solid #45475a;
        border-radius:8px;
        padding:10px;
        font-size:14px;
    }

    QLineEdit:focus {
        border:2px solid #0f6e56;
    }

    QPushButton {
        background:#0f6e56;
        color:white;
        border:none;
        border-radius:8px;
        padding:10px 18px;
        font-weight:bold;
        font-size:13px;
    }

    QPushButton:hover {
        background:#1D9E75;
    }

    QTableWidget {
        background:#181825;
        alternate-background-color:#1e1e2e;
        color:#cdd6f4;
        border:none;
        gridline-color:#313244;
        selection-background-color:#45475a;
    }

    QTableWidget::item {
        padding:8px;
        background:#181825;
    }

    QHeaderView::section {
        background:#313244;
        color:#cba6f7;
        padding:10px;
        border:none;
        font-weight:bold;
    }

    QScrollBar:vertical {
        background:#11111b;
        width:10px;
    }

    QScrollBar::handle:vertical {
        background:#45475a;
        border-radius:5px;
    }

    QMessageBox {
        background:#1e1e2e;
    }
)");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    mainLayout->setSpacing(16);

    QLabel *title = new QLabel("🛡 Security Exit Check");
    title->setObjectName("title");
    mainLayout->addWidget(title);

    QLabel *info = new QLabel("Enter laptop/phone serial number to verify the owner before leaving campus.");
    mainLayout->addWidget(info);

    QHBoxLayout *searchLayout = new QHBoxLayout();

    serialEdit = new QLineEdit();
    serialEdit->setPlaceholderText("Enter serial number...");

    searchBtn = new QPushButton("Search");

    searchLayout->addWidget(serialEdit);
    searchLayout->addWidget(searchBtn);

    mainLayout->addLayout(searchLayout);

    resultLabel = new QLabel("");
    QHBoxLayout *actionLayout = new QHBoxLayout();

    allowExitBtn = new QPushButton("✅ Allow Exit");
    denyExitBtn  = new QPushButton("❌ Deny Exit");
    clearBtn     = new QPushButton("🧹 Clear");

    allowExitBtn->setStyleSheet("background:#16a085;color:white;border-radius:8px;padding:10px;font-weight:bold;");
    denyExitBtn->setStyleSheet("background:#c0392b;color:white;border-radius:8px;padding:10px;font-weight:bold;");
    clearBtn->setStyleSheet("background:#34495e;color:white;border-radius:8px;padding:10px;font-weight:bold;");

    allowExitBtn->setEnabled(false);
    denyExitBtn->setEnabled(false);

    actionLayout->addWidget(allowExitBtn);
    actionLayout->addWidget(denyExitBtn);
    actionLayout->addWidget(clearBtn);

    mainLayout->addLayout(actionLayout);
    mainLayout->addWidget(resultLabel);

    table = new QTableWidget();
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels({
        "Item ID",
        "Owner",
        "Student ID",
        "Item Name",
        "Category",
        "Brand",
        "Status"
    });

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);

    mainLayout->addWidget(table);

    connect(searchBtn, &QPushButton::clicked, this, &SecurityCheckWindow::searchItem);
    connect(serialEdit, &QLineEdit::returnPressed, this, &SecurityCheckWindow::searchItem);
    connect(allowExitBtn, &QPushButton::clicked, this, [=]() {
        QMessageBox::information(this, "Exit Allowed",
                                 "Exit approved. Student item verified.");
    });

    connect(denyExitBtn, &QPushButton::clicked, this, [=]() {
        QMessageBox::warning(this, "Exit Denied",
                             "Exit denied. Item is not verified.");
    });

    connect(clearBtn, &QPushButton::clicked, this, [=]() {
        serialEdit->clear();
        table->setRowCount(0);
        resultLabel->clear();
        allowExitBtn->setEnabled(false);
        denyExitBtn->setEnabled(false);
    });
}

void SecurityCheckWindow::searchItem()
{
    QString serial = serialEdit->text().trimmed();

    if (serial.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter serial number.");
        return;
    }

    table->setRowCount(0);
    allowExitBtn->setEnabled(false);
    denyExitBtn->setEnabled(false);
    QSqlQuery q(QSqlDatabase::database());

    q.prepare(R"(
        SELECT si.ITEM_ID,
               u.FULL_NAME,
               u.STUDENT_ID,
               si.ITEM_NAME,
               si.CATEGORY,
               si.BRAND,
               si.STATUS
        FROM STUDENT_ITEMS si
        JOIN USERS u ON si.STUDENT_ID = u.USER_ID
        WHERE LOWER(si.SERIAL_NUMBER) = LOWER(:serial)
           OR LOWER(si.ITEM_NAME) LIKE LOWER(:likeSerial)
           OR LOWER(si.BRAND) LIKE LOWER(:likeSerial)
    )");

    q.bindValue(":serial", serial);
    q.bindValue(":likeSerial", "%" + serial + "%");

    if (!q.exec()) {
        QMessageBox::critical(this, "Database Error", q.lastError().text());
        return;
    }

    int count = 0;

    while (q.next()) {
        int row = table->rowCount();
        table->insertRow(row);

        for (int col = 0; col < 7; col++) {
            QTableWidgetItem *item = new QTableWidgetItem(q.value(col).toString());
            item->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, col, item);
        }

        count++;
    }

    if (count == 0) {
        resultLabel->setText("❌ No registered item found. Deny exit until verified.");
        resultLabel->setStyleSheet("color:#f38ba8; font-size:15px; font-weight:bold;");
        denyExitBtn->setEnabled(true);
    } else {
        resultLabel->setText("✅ Registered item found. Security may allow exit after ID check.");
        resultLabel->setStyleSheet("color:#a6e3a1; font-size:15px; font-weight:bold;");
        allowExitBtn->setEnabled(true);
        denyExitBtn->setEnabled(true);
    }
}