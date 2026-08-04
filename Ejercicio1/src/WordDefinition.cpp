#include "WordDefinition.h"

#include <cpprest/uri.h>

using namespace web;
using namespace web::http;
using namespace web::http::client;
using namespace utility;

namespace
{
    const string_t RANDOM_WORD_API_BASE = U("https://random-word-api.herokuapp.com/");
    const string_t DICTIONARY_API_BASE = U("https://api.dictionaryapi.dev/");
}

WordDefinition::WordDefinition()
{
}

void WordDefinition::Randomize(bool& isWaiting, const std::string& langCode)
{
	isWaiting = true;
	FetchDataAsync(isWaiting, conversions::to_string_t(langCode),0);
}

void WordDefinition::FetchDataAsync(bool& isWaiting, const utility::string_t& langCode, int retryCount)
{
    if (retryCount > 10) {
        this->word = "error";
        this->definition = (langCode == U("es")) ? "Demasiados intentos fallidos (API sobrecargada)." : "Too many failed attempts (API rate limited).";
        isWaiting = false;
        return;
    }

    auto wordClient = std::make_shared<http_client>(RANDOM_WORD_API_BASE);
    
    string_t randomWordEndpoint = U("word?lang=") + langCode;
    
    wordClient->request(methods::GET, randomWordEndpoint)
    .then([=](http_response response) {
        if (response.status_code() == status_codes::OK) {
            return response.extract_json();
        }
        return pplx::task_from_result(json::value());
    })

    .then([=, &isWaiting](json::value jsonWord) {
        
        if (jsonWord.is_null() || jsonWord.size() == 0) {
            FetchDataAsync(isWaiting, langCode,retryCount + 1);
            return;
        }

        string_t currentWord = jsonWord[0].as_string();
        
        string_t encodedWord = web::uri::encode_data_string(currentWord);
        
        auto dictClient = std::make_shared<http_client>(DICTIONARY_API_BASE);
        string_t endpoint = U("api/v2/entries/") + langCode + U("/") + encodedWord;
        
        dictClient->request(methods::GET, endpoint)
        .then([=, &isWaiting](http_response dictResponse) {
            
            if (dictResponse.status_code() != status_codes::OK) {
                FetchDataAsync(isWaiting, langCode, retryCount + 1);
                return;
            }
                
            dictResponse.extract_json().then([=, &isWaiting](json::value dictJson) {
                try {
                    string_t def = dictJson[0].at(U("meanings"))[0].at(U("definitions"))[0].at(U("definition")).as_string();
                    
                    this->word = conversions::to_utf8string(currentWord);
                    this->definition = conversions::to_utf8string(def);
                    
                    isWaiting = false; 
                } 
                catch (...) {
                    FetchDataAsync(isWaiting, langCode, retryCount + 1);
                }
            });
        });
    });
}