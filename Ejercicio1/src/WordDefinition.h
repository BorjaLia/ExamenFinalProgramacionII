#pragma once

#include <string>

#include <cpprest/http_client.h>
#include <cpprest/json.h>

class WordDefinition
{
public:

    WordDefinition();
    ~WordDefinition() = default;

    void Randomize(bool& isWaiting, const std::string& langCode);

    std::string GetWord() { return word; };
    std::string GetDefinition() { return definition; };
    
private:

    void FetchDataAsync(bool& isWaiting, const utility::string_t& langCode, int retryCount = 0);
    
    std::string word = "";
    std::string definition = "";
};

