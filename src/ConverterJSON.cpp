#include <iostream>
#include <nlohmann/json.hpp>
#include <fstream>
#include <string>
#include "Version.hpp"
#include "ConverterJSON.hpp"

using json = nlohmann::json;

std::vector<std::string> ConverterJSON::getTextDocuments()

{
    std::ifstream config("config.json");

    if (!config.is_open())
    {
        throw std::runtime_error("config file is missing.");
    }

    json config_json;
    config >> config_json;
    config.close();

    if (!config_json.contains("config"))
    {
        throw std::runtime_error("config file is empty.");
    }

    if (!config_json["config"].contains("name"))
    {
        throw std::runtime_error("engine name not specified.");
    }
    else
    {
        std::cout << "Starting: " << config_json["config"]["name"] << std::endl;
    }

    if (!config_json["config"].contains("version"))
    {
        throw std::runtime_error("config version not specified.");
    }
    else if (config_json["config"]["version"] != APP_VERSION)
    {
        throw std::invalid_argument("config.json has incorrect file version.");
    }

    if (!config_json.contains("files"))
    {
        throw std::runtime_error("line files is empty.");
    }
    else
    {
        std::vector<std::string> paths;
        for (auto &file : config_json["files"])
        {
            paths.push_back(file.get<std::string>());
        }
        return paths;
    }
}

int ConverterJSON::getResponsesLimit()
{
    std::ifstream config("config.json");
    json config_json;
    config >> config_json;
    config.close();

    if (!config_json["config"].contains("max_responses"))
    {
        throw std::runtime_error("config max_responses not specified.");
    }
    else
    {
        return config_json["config"]["max_responses"].get<int>();
    }
}

std::vector<std::string> ConverterJSON::getRequests()
{
    std::ifstream requests("requests.json");

    if (!requests.is_open())
        throw std::runtime_error("requests file is missing.");

    json requests_json;
    requests >> requests_json;
    requests.close();

    if (!requests_json.contains("requests"))
        throw std::runtime_error("requests file is empty.");

    std::vector<std::string> requests_str;

    for (auto request : requests_json["requests"])
        requests_str.push_back(request.get<std::string>());

    return requests_str;
}

void ConverterJSON::putAnswers(std::vector<std::vector<std::pair<int, float>>> answers)
{
    json answers_json = answers;
    std::ofstream answers_file("answers.json");
    answers_file << answers_json.dump(4);
    answers_file.close();
}