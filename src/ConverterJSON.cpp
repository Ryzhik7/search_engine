#include <iostream>
#include <fstream>
#include <string>
#include "Version.hpp"
#include "ConverterJSON.hpp"

std::vector<std::string> ConverterJSON::getTextDocuments()
{
    std::ifstream config("config.json");

    if (!config.is_open())
        throw std::runtime_error("config file is missing.");

    json config_json;
    config >> config_json;
    config.close();

    checkJsonKey(config_json, "config", "config file is empty.");
    checkJsonKey(config_json["config"], "name", "engine name not specified.");

    std::cout << "Starting: " << config_json["config"]["name"] << std::endl;

    checkJsonKey(config_json["config"], "version", "config version not specified.");

    if (config_json["config"]["version"] != APP_VERSION)
        throw std::invalid_argument("config.json has incorrect file version.");

    checkJsonKey(config_json, "files", "line files is empty.");

    std::vector<std::string> paths;
    for (auto &file : config_json["files"])
        paths.push_back(file.get<std::string>());
    return paths;
}

int ConverterJSON::getResponsesLimit()
{
    std::ifstream config("config.json");
    json config_json;
    config >> config_json;
    config.close();

    checkJsonKey(config_json["config"], "max_responses", "config max_responses not specified.");

    return config_json["config"]["max_responses"].get<int>();
}

std::vector<std::string> ConverterJSON::getRequests()
{
    std::ifstream requests("requests.json");

    if (!requests.is_open())
        throw std::runtime_error("requests file is missing.");

    json requests_json;
    requests >> requests_json;
    requests.close();

    checkJsonKey(requests_json, "requests", "requests file is empty.");

    std::vector<std::string> requests_str;

    for (auto request : requests_json["requests"])
        requests_str.push_back(request.get<std::string>());

    return requests_str;
}

void ConverterJSON::putAnswers(std::vector<std::vector<RelativeIndex>> answers)
{
    json answers_json;
    json requests_array;
    for (size_t i = 0; i < answers.size(); i++)
    {
        json inner_array;

        if (answers[i].empty())
            inner_array["result"] = "false";
        else
        {
            inner_array["result"] = "true";
            json values_array = json::array();
            for (auto &a : answers[i])
            {
                values_array.push_back({{{"docid", a.doc_id}, {"rank", a.rank}}});
            }
            inner_array["relevance"] = values_array;
        }

        requests_array["request00" + std::to_string(i + 1)] = inner_array;
    }
    answers_json["answers"] = requests_array;

    std::ofstream answers_file("answers.json");
    answers_file << answers_json.dump(4);
    answers_file.close();
}

void ConverterJSON::checkJsonKey(const json &json_file, const std::string &key, const std::string &error_msg)
{
    if (!json_file.contains(key))
        throw std::runtime_error(error_msg);
}