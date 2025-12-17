#pragma once
#include "InvertedIndex.hpp"

struct RelativeIndex
{
    size_t doc_id;
    float rank;

    bool operator==(const RelativeIndex &other) const
    {
        return (doc_id == other.doc_id && rank == other.rank);
    }
};

struct WordInfo // создал структуру, чтобы несколько раз не вызвать getWordCount
{
    std::string word;
    size_t total_count;
    std::vector<Entry> entries;
};

class SearchServer
{
public:
    SearchServer(InvertedIndex &idx) : _index(idx) {};

    std::vector<std::vector<RelativeIndex>> search(const std::vector<std::string> &queries_input, const int &max_size);

private:
    InvertedIndex &_index;
};