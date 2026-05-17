#ifndef SORT_H
#define SORT_H

#include <algorithm>
#include <utility>
#include <vector>

template <typename T>
void sort_by_second_descending(std::vector<T>& items)
{
    std::sort(items.begin(), items.end(), [](const T& a, const T& b) {
        if (a.second == b.second) {
            return a.first < b.first;
        }
        return a.second > b.second;
    });
}

#endif
