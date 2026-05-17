#include "spell_checker.h"

#include <QFile>
#include <QString>
#include <QTextStream>

#include <algorithm>
#include <cctype>

bool SpellChecker::load_words(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed().toLower();
        if (!line.isEmpty()) {
            words.insert(line.toStdString());
        }
    }

    return !words.empty();
}

bool SpellChecker::is_correct(const QString& word) const
{
    std::string cleaned = clean_word(word);
    if (cleaned.empty()) {
        return true;
    }

    return words.find(cleaned) != words.end();
}

std::vector<std::string> SpellChecker::suggestions(const QString& word, int limit) const
{
    std::string cleaned = clean_word(word);
    std::vector<std::pair<std::string, int>> candidates;

    if (cleaned.empty()) {
        return {};
    }

    char first = cleaned[0];
    for (const std::string& dictionary_word : words) {
        if (dictionary_word.empty() || dictionary_word[0] != first) {
            continue;
        }

        int length_difference = std::abs(static_cast<int>(dictionary_word.size() - cleaned.size()));
        if (length_difference > 2) {
            continue;
        }

        int score = distance(cleaned, dictionary_word);
        if (score <= 2) {
            candidates.push_back({ dictionary_word, score });
        }
    }

    std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
        if (a.second == b.second) {
            return a.first < b.first;
        }
        return a.second < b.second;
    });

    std::vector<std::string> result;
    for (const auto& item : candidates) {
        result.push_back(item.first);
        if (static_cast<int>(result.size()) == limit) {
            break;
        }
    }

    return result;
}

std::string SpellChecker::clean_word(const QString& word) const
{
    std::string result;
    std::string raw = word.toLower().toStdString();

    for (char ch : raw) {
        unsigned char value = static_cast<unsigned char>(ch);
        if (std::isalpha(value)) {
            result.push_back(static_cast<char>(std::tolower(value)));
        }
    }

    return result;
}

int SpellChecker::distance(const std::string& a, const std::string& b) const
{
    std::vector<std::vector<int>> dp(a.size() + 1, std::vector<int>(b.size() + 1));

    for (int i = 0; i <= static_cast<int>(a.size()); ++i) {
        dp[i][0] = i;
    }
    for (int j = 0; j <= static_cast<int>(b.size()); ++j) {
        dp[0][j] = j;
    }

    for (int i = 1; i <= static_cast<int>(a.size()); ++i) {
        for (int j = 1; j <= static_cast<int>(b.size()); ++j) {
            int cost = a[i - 1] == b[j - 1] ? 0 : 1;
            dp[i][j] = std::min({ dp[i - 1][j] + 1, dp[i][j - 1] + 1, dp[i - 1][j - 1] + cost });
        }
    }

    return dp[a.size()][b.size()];
}
