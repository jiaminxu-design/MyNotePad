#include "replacedialog.h"
#include "ui_replacedialog.h"
#include<QMessageBox>

ReplaceDialog::ReplaceDialog(QWidget *parent, QPlainTextEdit *textEdit) :
    QDialog(parent),
    ui(new Ui::ReplaceDialog)
{
    ui->setupUi(this);
    pTextEdit = textEdit;
}

ReplaceDialog::~ReplaceDialog()
{
    delete ui;
}

void ReplaceDialog::on_btFindNext_clicked()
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
        index = text.lastIndexOf(target, c.position() - 1, caseSensitive);

        if (index >= 0) {
            found = true;
        } else {
            // 如果到开头没找到，从末尾开始搜索
            index = text.lastIndexOf(target, text.length(), caseSensitive);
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
void ReplaceDialog::on_btReplace_clicked()
{
    QString target = ui->searchText->text();
    QString to = ui->targetText->text();

    if ((pTextEdit != nullptr) && !target.isEmpty() && !to.isEmpty()) {
        QTextCursor c = pTextEdit->textCursor();
        QString selText = c.selectedText();

        // 根据大小写敏感设置进行比较
        Qt::CaseSensitivity caseSensitive = ui->cbCaseSensetive->isChecked() ?
                                            Qt::CaseSensitive : Qt::CaseInsensitive;

        if (QString::compare(selText, target, caseSensitive) == 0) {
            c.insertText(to);
        }
    }

    on_btFindNext_clicked();
}

void ReplaceDialog::on_btRepalceAll_clicked()
{
    QString target = ui->searchText->text();
    QString to = ui->targetText->text();

    if (pTextEdit == nullptr || target.isEmpty() || to.isEmpty())
        return;

    QString text = pTextEdit->toPlainText();
    Qt::CaseSensitivity caseSensitive = ui->cbCaseSensetive->isChecked() ?
                                        Qt::CaseSensitive : Qt::CaseInsensitive;

    // 替换所有匹配项
    text.replace(target, to, caseSensitive);
    pTextEdit->setPlainText(text);
}

void ReplaceDialog::on_btCancel_clicked()
{
    accept();
}
