#include "find_replace_dialog.h"

#include <QCheckBox>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextEdit>

FindReplaceDialog::FindReplaceDialog(QTextEdit* editor, QWidget* parent)
    : QDialog(parent)
    , text_edit(editor)
{
    setWindowTitle("Find / Replace");

    find_edit = new QLineEdit(this);
    replace_edit = new QLineEdit(this);
    case_checkbox = new QCheckBox("Match case", this);

    QPushButton* find_button = new QPushButton("Find Next", this);
    QPushButton* replace_button = new QPushButton("Replace", this);
    QPushButton* replace_all_button = new QPushButton("Replace All", this);
    QPushButton* close_button = new QPushButton("Close", this);

    QGridLayout* layout = new QGridLayout(this);
    layout->addWidget(new QLabel("Find:", this), 0, 0);
    layout->addWidget(find_edit, 0, 1, 1, 3);
    layout->addWidget(new QLabel("Replace:", this), 1, 0);
    layout->addWidget(replace_edit, 1, 1, 1, 3);
    layout->addWidget(case_checkbox, 2, 1, 1, 3);
    layout->addWidget(find_button, 3, 0);
    layout->addWidget(replace_button, 3, 1);
    layout->addWidget(replace_all_button, 3, 2);
    layout->addWidget(close_button, 3, 3);

    connect(find_button, &QPushButton::clicked, this, &FindReplaceDialog::find_next);
    connect(replace_button, &QPushButton::clicked, this, &FindReplaceDialog::replace_one);
    connect(replace_all_button, &QPushButton::clicked, this, &FindReplaceDialog::replace_all);
    connect(close_button, &QPushButton::clicked, this, &FindReplaceDialog::close);
}

void FindReplaceDialog::find_next()
{
    if (find_edit->text().isEmpty()) {
        return;
    }

    bool found = text_edit->find(find_edit->text(), flags());
    if (!found) {
        QTextCursor cursor = text_edit->textCursor();
        cursor.movePosition(QTextCursor::Start);
        text_edit->setTextCursor(cursor);
        found = text_edit->find(find_edit->text(), flags());
    }

    if (!found) {
        QMessageBox::information(this, "Find / Replace", "Text was not found.");
    }
}

void FindReplaceDialog::replace_one()
{
    QTextCursor cursor = text_edit->textCursor();
    if (cursor.hasSelection() && cursor.selectedText().compare(find_edit->text(),
                                     case_checkbox->isChecked() ? Qt::CaseSensitive : Qt::CaseInsensitive)
            == 0) {
        cursor.insertText(replace_edit->text());
    }

    find_next();
}

void FindReplaceDialog::replace_all()
{
    if (find_edit->text().isEmpty()) {
        return;
    }

    QTextCursor cursor = text_edit->textCursor();
    cursor.movePosition(QTextCursor::Start);
    text_edit->setTextCursor(cursor);

    int count = 0;
    while (text_edit->find(find_edit->text(), flags())) {
        text_edit->textCursor().insertText(replace_edit->text());
        ++count;
    }

    QMessageBox::information(this, "Find / Replace", QString("Replaced %1 occurrence(s).").arg(count));
}

QTextDocument::FindFlags FindReplaceDialog::flags() const
{
    QTextDocument::FindFlags result;
    if (case_checkbox->isChecked()) {
        result |= QTextDocument::FindCaseSensitively;
    }
    return result;
}
