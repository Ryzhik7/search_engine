#include <iostream>
#include "ConverterJSON.hpp"
#include "InvertedIndex.hpp"
#include "SearchServer.hpp"

int main()
{
    std::vector<std::string> files;
    ConverterJSON converter;
    InvertedIndex inverted;
    try
    {
        files = converter.getTextDocuments();
        inverted.updateDocumentBase(files);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    SearchServer server(inverted);
    converter.putAnswers(server.search(converter.getRequests(), converter.getResponsesLimit()));
}