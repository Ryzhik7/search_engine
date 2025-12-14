#pragma once
#include <vector>
#include <string>

class ConverterJSON
{
public:
    ConverterJSON() = default;
    std::vector<std::string> getTextDocuments();
    int getResponsesLimit();
    std::vector<std::string> getRequests();
    void putAnswers(std::vector<std::vector<std::pair<int, float>>> answers);
};