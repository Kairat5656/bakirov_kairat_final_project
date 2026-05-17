#ifndef FIND_REPLACE_DIALOG_H
#define FIND_REPLACE_DIALOG_H

#include <QDialog>
#include <QTextDocument>

class QCheckBox;
class QLineEdit;
class QTextEdit;

class FindReplaceDialog : public QDialog {
public:
    explicit FindReplaceDialog(QTextEdit* editor, QWidget* parent = nullptr);

private:
    void find_next();
    void replace_one();
    void replace_all();

    QTextDocument::FindFlags flags() const;

    QTextEdit* text_edit;
    QLineEdit* find_edit;
    QLineEdit* replace_edit;
    QCheckBox* case_checkbox;
};

#endif
