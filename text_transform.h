#ifndef TEXT_TRANSFORM_H
#define TEXT_TRANSFORM_H

#include <QString>

namespace TextTransform {
QString to_uppercase(const QString& text);
QString to_lowercase(const QString& text);
QString capitalize_words(const QString& text);
QString sentence_case(const QString& text);
QString swap_case(const QString& text);
}

#endif
