#include "InvertedIndex.hpp"
#include <stdexcept>
#include <fstream>
#include <thread>
#include <iostream>

void InvertedIndex::updateDocumentBase(std::vector<std::string> input_docs)
{
    if (input_docs.empty())
        throw std::runtime_error("docs is empty");

    docs = input_docs;
    std::vector<std::map<std::string, Entry>> all_stream;
    all_stream.resize(docs.size());
    std::vector<std::thread> threads;

    for (size_t i = 0; i < docs.size(); i++)
        threads.push_back(std::thread(&InvertedIndex::processDocument, this, i, docs[i], std::ref(all_stream)));

    for (auto &t : threads)
        t.join();

    for (size_t i = 0; i < all_stream.size(); i++)
        for (auto &j : all_stream[i])
            freq_dictionary[j.first].push_back(j.second);
}

std::vector<Entry> InvertedIndex::getWordCount(const std::string &word)
{
    auto it = freq_dictionary.find(word);

    if (it != freq_dictionary.end())
        return it->second;
    else
        return {};
}

void InvertedIndex::processDocument(size_t id, const std::string &path, std::vector<std::map<std::string, Entry>> &all_stream)
{
    std::string word;
    std::ifstream file(path);

    if (!file.is_open())
    {
        std::cerr << "File not open\n";
        return;
    }

    std::map<std::string, Entry> stream_dictionary;

    while (file >> word)
    {
        auto it = stream_dictionary.find(word);

        if (it != stream_dictionary.end())
            stream_dictionary[word].count++;
        else
            stream_dictionary[word] = {id, 1};
    }

    file.close();
    all_stream[id] = stream_dictionary;
}