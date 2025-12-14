#include <iostream>
#include "ConverterJSON.hpp"

int main()
{
    try
    {
        ConverterJSON converter;
        auto files = converter.getTextDocuments();

        for (const auto &file : files)
        {
            std::cout << file << std::endl;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}