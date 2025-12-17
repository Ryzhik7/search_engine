#pragma once
#include <vector>
#include <string>
#include <map>

struct Entry
{
    size_t doc_id, count;

    bool operator==(const Entry &other) const
    {
        return (doc_id == other.doc_id &&
                count == other.count);
    }
};

class InvertedIndex
{
public:
    InvertedIndex() = default;
    void updateDocumentBase(std::vector<std::string> input_docs);
    std::vector<Entry> getWordCount(const std::string &word);

private:
    std::vector<std::string> docs;
    std::map<std::string, std::vector<Entry>> freq_dictionary;
    void processDocument(size_t id, std::string file_text, std::vector<std::map<std::string, Entry>> &all_stream); // доп функция для проверки разных файлов в разных потоках
};
