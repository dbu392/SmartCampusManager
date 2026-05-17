#include "studentitemswindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRegularExpressionValidator>
StudentItemsWindow::StudentItemsWindow(int userId, const QString &role, QWidget *parent)
    : QWidget(parent), m_userId(userId), m_role(role)
{
    setupUI();
    loadData();
}

void StudentItemsWindow::setupUI()
{
    setStyleSheet("background-color: #1e1e2e; color: #cdd6f4;");
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    mainLayout->setSpacing(16);

    auto *title = new QLabel("Student Items");
    title->setStyleSheet("font-size: 22px; font-weight: bold; color: #cba6f7;");
    mainLayout->addWidget(title);

    auto *toolbar = new QHBoxLayout();

    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Search by item name or student...");
    searchEdit->setStyleSheet(
        "background:#313244; color:#cdd6f4; border:1px solid #45475a;"
        "border-radius:6px; padding:6px 10px;");

    registerBtn = new QPushButton("+ Register Item");
    deleteBtn   = new QPushButton("Remove");
    refreshBtn  = new QPushButton("Refresh");

    styleButton(registerBtn, "#a6e3a1");
    styleButton(deleteBtn,   "#f38ba8");
    styleButton(refreshBtn,  "#585b70");

    if (m_role == "STUDENT") deleteBtn->setVisible(false);

    toolbar->addWidget(searchEdit);
    toolbar->addStretch();
    toolbar->addWidget(registerBtn);
    toolbar->addWidget(deleteBtn);
    toolbar->addWidget(refreshBtn);
    mainLayout->addLayout(toolbar);

    table = new QTableWidget();
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels({
        "ID", "Owner", "Item Name", "Category",
        "Brand", "Status", "Location"
    });
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);
    table->setStyleSheet(R"(
        QTableWidget { background:#181825; color:#cdd6f4; border:none; gridline-color:#313244; }
        QTableWidget::item { color:#cdd6f4; padding:6px; }
        QTableWidget::item:selected { background:#45475a; }
        QHeaderView::section { background:#313244; color:#cba6f7; padding:8px; border:none; font-weight:bold; }
    )");
    mainLayout->addWidget(table);

    connect(registerBtn, &QPushButton::clicked, this, &StudentItemsWindow::registerItem);
    connect(deleteBtn,   &QPushButton::clicked, this, &StudentItemsWindow::deleteItem);
    connect(refreshBtn,  &QPushButton::clicked, this, &StudentItemsWindow::loadData);
    connect(searchEdit,  &QLineEdit::textChanged, this, [this](const QString &text) {
        for (int row = 0; row < table->rowCount(); row++) {
            bool match = table->item(row, 2)->text().toLower().contains(text.toLower())
            || table->item(row, 1)->text().toLower().contains(text.toLower());
            table->setRowHidden(row, !match);
        }
    });
}

void StudentItemsWindow::loadData()
{
    table->setRowCount(0);
   QSqlQuery q(QSqlDatabase::database());

    QString sql = R"(
        SELECT si.item_id, u.full_name, si.item_name,
               si.category, si.brand, si.status,
               NVL(l.building_name || ' - ' || l.room_number, 'N/A')
        FROM STUDENT_ITEMS si
        JOIN USERS u ON si.student_id = u.user_id
        LEFT JOIN LOCATIONS l ON si.location_id = l.location_id
    )";

    if (m_role == "STUDENT")
        sql += QString(" WHERE si.student_id = %1").arg(m_userId);

    sql += " ORDER BY si.item_id";

    if (!q.exec(sql)) {
        QMessageBox::critical(this, "DB Error", q.lastError().text());
        return;
    }

    while (q.next()) {
        int row = table->rowCount();
        table->insertRow(row);
        for (int col = 0; col < 7; col++) {
            auto *item = new QTableWidgetItem(q.value(col).toString());
            item->setTextAlignment(Qt::AlignCenter);
            if (col == 5) {
                QString s = q.value(col).toString();
                if (s == "REGISTERED")
                    item->setForeground(QColor("#a6e3a1"));
                else if (s == "LOST" || s == "STOLEN")
                    item->setForeground(QColor("#f38ba8"));
                else if (s == "FOUND" || s == "RECOVERED")
                    item->setForeground(QColor("#89dceb"));
            }
            table->setItem(row, col, item);
        }
    }
}

void StudentItemsWindow::registerItem()
{
    QDialog dlg(this);
    dlg.setWindowTitle("Register Student Item");
    dlg.setStyleSheet("background:#1e1e2e; color:#cdd6f4;");
    dlg.setMinimumWidth(400);

    auto *form = new QFormLayout(&dlg);
    form->setSpacing(12);
    form->setContentsMargins(20, 20, 20, 20);
    QString inputStyle =
        "background:#313244; color:#cdd6f4; border:1px solid #45475a;"
        "border-radius:6px; padding:6px;";

    auto *nameEdit  = new QLineEdit(); nameEdit->setStyleSheet(inputStyle);
    auto *brandEdit = new QLineEdit(); brandEdit->setStyleSheet(inputStyle);
    auto *modelEdit = new QLineEdit(); modelEdit->setStyleSheet(inputStyle);
    auto *serialEdit = new QLineEdit(); serialEdit->setStyleSheet(inputStyle);

    nameEdit->setValidator(
        new QRegularExpressionValidator(
            QRegularExpression("^[A-Za-z0-9 ._-]{2,50}$"), this
            )
        );

    brandEdit->setValidator(
        new QRegularExpressionValidator(
            QRegularExpression("^[A-Za-z0-9 ._-]{2,30}$"), this
            )
        );

    modelEdit->setValidator(
        new QRegularExpressionValidator(
            QRegularExpression("^[A-Za-z0-9 ._-]{2,30}$"), this
            )
        );

    serialEdit->setValidator(
        new QRegularExpressionValidator(
            QRegularExpression("^[A-Za-z0-9-]{4,40}$"), this
            )
        );
    auto *catCombo = new QComboBox(); catCombo->setStyleSheet(inputStyle);
    catCombo->addItems({"LAPTOP","PHONE","CLOTHING","BOOK","INSTRUMENT","SPORTS","OTHER"});

    QComboBox *studentCombo = nullptr;
    if (m_role != "STUDENT") {
        studentCombo = new QComboBox();
        studentCombo->setStyleSheet(inputStyle);
        QSqlQuery sq;
        sq.exec("SELECT user_id, full_name FROM USERS WHERE role='STUDENT' AND is_active='Y' ORDER BY full_name");
        while (sq.next())
            studentCombo->addItem(sq.value(1).toString(), sq.value(0).toInt());
        form->addRow("Student:", studentCombo);
    }

    form->addRow("Item Name:", nameEdit);
    form->addRow("Category:",  catCombo);
    form->addRow("Brand:",     brandEdit);
    form->addRow("Model:",     modelEdit);
    form->addRow("Serial No:", serialEdit);

    auto *btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    btns->setStyleSheet(
        "QPushButton{background:#313244;color:#cdd6f4;border-radius:6px;padding:6px 14px;}");
    form->addRow(btns);
    connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return;
    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Error", "Item name is required.");
        return;
    }

    int ownerId = (m_role == "STUDENT") ? m_userId
                                        : (studentCombo ? studentCombo->currentData().toInt() : m_userId);

    QSqlQuery q;
    q.prepare(R"(
        INSERT INTO STUDENT_ITEMS
            (item_id, student_id, item_name, category, brand, model, status)
        VALUES
            (SEQ_STUDENT_ITEMS.NEXTVAL, :uid, :name, :cat, :brand, :model, 'REGISTERED')
    )");
    q.bindValue(":uid",   ownerId);
    q.bindValue(":name",  nameEdit->text().trimmed());
    q.bindValue(":cat",   catCombo->currentText());
    q.bindValue(":brand", brandEdit->text().trimmed());
    q.bindValue(":model", modelEdit->text().trimmed());

    if (q.exec()) {
        QSqlQuery q2; q2.exec("COMMIT");
        QMessageBox::information(this, "Success", "Item registered successfully!");
        loadData();
    } else {
        QMessageBox::critical(this, "Error", q.lastError().text());
    }
}

void StudentItemsWindow::deleteItem()
{
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Select Row", "Please select an item to remove.");
        return;
    }

    if (!table->item(row, 0) || !table->item(row, 2)) {
        QMessageBox::warning(this, "Error", "Invalid selected row.");
        return;
    }

    int itemId = table->item(row, 0)->text().toInt();
    QString itemName = table->item(row, 2)->text();

    auto reply = QMessageBox::question(
        this,
        "Remove Item",
        "Remove item: " + itemName + "?",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply != QMessageBox::Yes) return;

    QSqlQuery q(QSqlDatabase::database());
    q.prepare("DELETE FROM STUDENT_ITEMS WHERE ITEM_ID = :id");
    q.bindValue(":id", itemId);

    if (!q.exec()) {
        QMessageBox::critical(this, "Delete Error", q.lastError().text());
        return;
    }

    QSqlQuery commit(QSqlDatabase::database());
    commit.exec("COMMIT");

    QMessageBox::information(this, "Deleted", "Item removed successfully.");
    loadData();
}

void StudentItemsWindow::styleButton(QPushButton *btn, const QString &color)
{
    btn->setStyleSheet(QString(
                           "QPushButton{background:%1;color:#1e1e2e;border-radius:6px;"
                           "padding:7px 16px;font-weight:bold;}"
                           ).arg(color));
}