#include <thread>
#include <sstream>
#include <algorithm>
#include "InvertedIndex.hpp"

void InvertedIndex::updateDocumentBase(std::vector<std::string> input_docs)
{
    docs = input_docs;                                    // текст всех файлов
    std::vector<std::map<std::string, Entry>> all_stream; // индекс мапы это номер документа, из которого бралась информация, а сама мапа(слово+структура)
    all_stream.resize(docs.size());
    std::vector<std::thread> threads; // разные потоки

    for (size_t i = 0; i < docs.size(); i++)
        threads.push_back(std::thread(&InvertedIndex::processDocument, this, i, docs[i], std::ref(all_stream)));

    for (auto &t : threads)
        t.join();

    for (auto &doc_map : all_stream)
        for (auto &j : doc_map)
            freq_dictionary[j.first].push_back(j.second); // соединяю все вхождения слова в различных документах

    for (auto &pair : freq_dictionary) // провожу сортировку по айди, чтобы в структуре всё было по порядку, так как потоки приходят к финишу неравномерно
    {
        std::sort(pair.second.begin(), pair.second.end(), [](const Entry &a, const Entry &b)
                  { return a.doc_id < b.doc_id; });
    }
}

std::vector<Entry> InvertedIndex::getWordCount(const std::string &word)
{
    auto it = freq_dictionary.find(word);

    if (it != freq_dictionary.end())
        return it->second;
    else
        return {};
}

void InvertedIndex::processDocument(size_t id, std::string file_text, std::vector<std::map<std::string, Entry>> &all_stream)
{
    std::string word;
    std::stringstream stream(file_text);
    std::map<std::string, Entry> stream_dictionary;

    while (stream >> word)
    {
        auto it = stream_dictionary.find(word);

        if (it != stream_dictionary.end())
            stream_dictionary[word].count++;
        else
            stream_dictionary[word] = {id, 1};
    }

    all_stream[id] = stream_dictionary;
}