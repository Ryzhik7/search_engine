#include <iostream>
#include "ConverterJSON.hpp"
#include "InvertedIndex.hpp"
#include "SearchServer.hpp"
#include <sstream>

int main()
{
    std::vector<std::string> files;
    ConverterJSON converter;
    try
    {
        files = converter.getTextDocuments();

        for (const auto &file : files)
        {
            std::cout << file << std::endl;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    InvertedIndex inverted;
    inverted.updateDocumentBase(files);

    std::cout << "Request.json: " << std::endl;
    for (auto &a : converter.getRequests())
    {
        std::cout << a << std::endl;
    }
    std::cout << "Request meeting: " << std::endl;
    for (auto &a : converter.getRequests())
    {
        std::stringstream request_str(a);
        std::string word;

        while (request_str >> word)
        {
            std::cout << "Word: " << word << ", ";
            for (auto &b : inverted.getWordCount(word))
                std::cout << "Meet: " << b.doc_id << " : " << b.count << " ";
            std::cout << std::endl;
        }
    }

    SearchServer server(inverted);
    converter.putAnswers(server.search(converter.getRequests(), converter.getResponsesLimit()));
}