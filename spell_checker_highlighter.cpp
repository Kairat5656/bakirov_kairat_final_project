#include "spell_checker_highlighter.h"

#include <QRegularExpression>
#include <QTextCharFormat>

SpellCheckerHighlighter::SpellCheckerHighlighter(QTextDocument* parent, const SpellChecker* checker)
    : QSyntaxHighlighter(parent)
    , spell_checker(checker)
{
}

void SpellCheckerHighlighter::highlightBlock(const QString& text)
{
    if (spell_checker == nullptr) {
        return;
    }

    QTextCharFormat misspelled_format;
    misspelled_format.setUnderlineColor(Qt::red);
    misspelled_format.setUnderlineStyle(QTextCharFormat::SpellCheckUnderline);

    QRegularExpression word_expression("[A-Za-z']+");
    QRegularExpressionMatchIterator matches = word_expression.globalMatch(text);

    while (matches.hasNext()) {
        QRegularExpressionMatch match = matches.next();
        QString word = match.captured();
        if (!spell_checker->is_correct(word)) {
            setFormat(match.capturedStart(), match.capturedLength(), misspelled_format);
        }
    }
}
