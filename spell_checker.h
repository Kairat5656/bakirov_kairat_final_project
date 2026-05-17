#ifndef SPELL_CHECKER_H
#define SPELL_CHECKER_H

#include <set>
#include <string>
#include <vector>

class QString;

class SpellChecker {
public:
    bool load_words(const QString& path);
    bool is_correct(const QString& word) const;
    std::vector<std::string> suggestions(const QString& word, int limit = 5) const;
    std::string clean_word(const QString& word) const;

private:
    int distance(const std::string& a, const std::string& b) const;

    std::set<std::string> words;
};

#endif
