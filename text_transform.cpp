#include "text_transform.h"

namespace TextTransform {

QString to_uppercase(const QString& text)
{
    return text.toUpper();
}

QString to_lowercase(const QString& text)
{
    return text.toLower();
}

QString capitalize_words(const QString& text)
{
    QString result = text.toLower();
    bool new_word = true;

    for (int i = 0; i < result.size(); ++i) {
        if (result[i].isLetter()) {
            if (new_word) {
                result[i] = result[i].toUpper();
                new_word = false;
            }
        } else {
            new_word = true;
        }
    }

    return result;
}

QString sentence_case(const QString& text)
{
    QString result = text.toLower();
    bool new_sentence = true;

    for (int i = 0; i < result.size(); ++i) {
        if (result[i].isLetter()) {
            if (new_sentence) {
                result[i] = result[i].toUpper();
                new_sentence = false;
            }
        } else if (result[i] == '.' || result[i] == '!' || result[i] == '?') {
            new_sentence = true;
        }
    }

    return result;
}

QString swap_case(const QString& text)
{
    QString result = text;

    for (int i = 0; i < result.size(); ++i) {
        if (result[i].isUpper()) {
            result[i] = result[i].toLower();
        } else if (result[i].isLower()) {
            result[i] = result[i].toUpper();
        }
    }

    return result;
}

}
