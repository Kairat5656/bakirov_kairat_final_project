#ifndef WORD_FREQUENCY_DIALOG_H
#define WORD_FREQUENCY_DIALOG_H

#include <QDialog>

class QTableWidget;

class WordFrequencyDialog : public QDialog {
    Q_OBJECT

public:
    explicit WordFrequencyDialog(const QString& text, QWidget* parent = nullptr);

private:
    QTableWidget* table;
};

#endif
