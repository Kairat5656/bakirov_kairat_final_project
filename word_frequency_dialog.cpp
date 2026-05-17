#include "word_frequency_dialog.h"

#include "sort.h"

#include <QHeaderView>
#include <QRegularExpression>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

#include <map>

WordFrequencyDialog::WordFrequencyDialog(const QString& text, QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Word Frequency");
    resize(420, 360);

    table = new QTableWidget(this);
    table->setColumnCount(2);
    table->setHorizontalHeaderLabels({ "Word", "Count" });
    table->horizontalHeader()->setStretchLastSection(true);

    std::map<QString, int> counts;
    QRegularExpression word_expression("[A-Za-z']+");
    QRegularExpressionMatchIterator matches = word_expression.globalMatch(text.toLower());

    while (matches.hasNext()) {
        QString word = matches.next().captured();
        ++counts[word];
    }

    std::vector<std::pair<QString, int>> items(counts.begin(), counts.end());
    sort_by_second_descending(items);

    table->setRowCount(static_cast<int>(items.size()));
    for (int row = 0; row < static_cast<int>(items.size()); ++row) {
        table->setItem(row, 0, new QTableWidgetItem(items[row].first));
        table->setItem(row, 1, new QTableWidgetItem(QString::number(items[row].second)));
    }

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(table);
}
