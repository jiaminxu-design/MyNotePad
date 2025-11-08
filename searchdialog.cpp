#include "searchdialog.h"
#include "ui_searchdialog.h"
#include <QMessageBox>  // 修正头文件包含

SearchDialog::SearchDialog(QWidget *parent, QPlainTextEdit *textEdit) :
    QDialog(parent),
    ui(new Ui::SearchDialog)
{
    ui->setupUi(this);
    pTextEdit = textEdit;
}

SearchDialog::~SearchDialog()
{
    delete ui;
}

void SearchDialog::on_btFindNext_clicked()
{
    QString target = ui->searchText->text();
    if (target.isEmpty() || pTextEdit == nullptr)
        return;

    QString text = pTextEdit->toPlainText();
    QTextCursor c = pTextEdit->textCursor();
    int index = -1;
    bool found = false;
    Qt::CaseSensitivity caseSensitive = ui->cbCaseSensetive->isChecked() ?
                                        Qt::CaseSensitive : Qt::CaseInsensitive;

    if (ui->rbDown->isChecked()) {
        // 向下搜索：从当前位置开始
        index = text.indexOf(target, c.position(), caseSensitive);

        if (index >= 0) {
            found = true;
        } else {
            // 如果到末尾没找到，从头开始搜索
            index = text.indexOf(target, 0, caseSensitive);
            if (index >= 0) {
                found = true;
            }
        }

    } else if (ui->rbUp->isChecked()) {
        // 向上搜索：从当前位置的前一个字符开始

        int from = c.selectionStart() - 1;
        if (from < 0) from = text.length() - 1;
        index = text.lastIndexOf(target, from, caseSensitive);

        if (index >= 0) {
            found = true;
        } else {
            // 如果到开头没找到，从末尾开始搜索
            index = text.lastIndexOf(target, text.length() - 1, caseSensitive);
            if (index >= 0) {
                found = true;
            }
        }
    }

    if (found) {
        c.setPosition(index);
        c.setPosition(index + target.length(), QTextCursor::KeepAnchor);
        pTextEdit->setTextCursor(c);
    } else {
        QMessageBox msg(this);
        msg.setWindowTitle("jishiben");
        msg.setText(QString("找不到\"") + target + "\"");
        msg.setWindowFlag(Qt::Drawer);
        msg.setIcon(QMessageBox::Information);
        msg.setStandardButtons(QMessageBox::Ok);
        msg.exec();
    }
}

void SearchDialog::on_btCancel_clicked()
{
    accept();
}
