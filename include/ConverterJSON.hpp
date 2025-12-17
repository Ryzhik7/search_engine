#pragma once
#include <vector>
#include <string>
#include "SearchServer.hpp"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class ConverterJSON
{
public:
    ConverterJSON() = default;
    std::vector<std::string> getTextDocuments();
    int getResponsesLimit();
    std::vector<std::string> getRequests();
    void putAnswers(std::vector<std::vector<RelativeIndex>> answers);

private:
    void checkJsonKey(const json &json_file, const std::string &key, const std::string &error_msg); // доп.функция для проверки документа на наличие поля
};