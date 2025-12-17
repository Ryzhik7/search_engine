#include <sstream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include "SearchServer.hpp"

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string> &queries_input, const int &max_size)
{
    std::vector<std::vector<RelativeIndex>> result;

    for (auto &e : queries_input)
    {
        std::stringstream request(e);
        std::string word;
        std::unordered_set<std::string> words; // контейнер для уникальных слов

        // 1. Разбивает запрос на уникальные слова
        while (request >> word)
            words.insert(word);

        std::vector<WordInfo> words_info;
        // 2. Сортирует слова по общей частоте (оптимизация)
        for (auto &n : words)
        {
            auto wordCount = _index.getWordCount(n);
            if (wordCount.empty())
                words_info.push_back({n, 0, wordCount});
            else
            {
                size_t all_count = 0;
                for (auto &b : wordCount)
                    all_count += b.count;
                words_info.push_back({n, all_count, wordCount});
            }
        }

        std::sort(words_info.begin(), words_info.end(), [](const WordInfo &a, const WordInfo &b)
                  { return a.total_count < b.total_count; });

        if (words_info.empty() || words_info[0].total_count == 0) // если ни одного из документов с редким словом не найдено, то запрос ложный
        {
            result.push_back({});
            continue;
        }

        // 3. Выполняет пересечение документов и считаем релевантность
        std::unordered_map<size_t, size_t> abs_rel; // храним абсолютную релевантность
        for (auto &doc : words_info[0].entries)
            abs_rel[doc.doc_id] += doc.count;

        for (size_t i = 1; i < words_info.size(); i++)
        {
            auto &docs = words_info[i].entries;
            std::unordered_map<size_t, size_t> match; // совпадения до документам

            for (auto &doc : docs)
            {
                if (abs_rel.count(doc.doc_id))
                    match[doc.doc_id] = abs_rel[doc.doc_id] + doc.count;
            }
            abs_rel = match;

            if (abs_rel.empty())
            {
                result.push_back({});
                break;
            }
        }

        if (abs_rel.empty())
            continue;

        // 4. Считает относительную релевантность
        size_t max_rel = 0;
        for (auto &d : abs_rel)
            if (d.second > max_rel)
                max_rel = d.second;

        std::vector<RelativeIndex> query_result;
        for (auto &r : abs_rel)
        {
            RelativeIndex relat;
            relat.doc_id = r.first;
            relat.rank = static_cast<float>(r.second) / max_rel;
            query_result.push_back(relat);
        }

        // 5. Сортирует и ограничивает результат
        std::sort(query_result.begin(), query_result.end(), [](const RelativeIndex &a, const RelativeIndex &b)
                  { return a.rank > b.rank; });

        if (query_result.size() > max_size)
            query_result.resize(max_size);

        result.push_back(query_result);
    }
    return result;
}