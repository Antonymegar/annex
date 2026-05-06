#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;


static size_t WriteCallback(void* contents, size_t size, size_t nmemb, string* output) {
    output->append((char*)contents, size * nmemb);
    return size * nmemb;
}


string fetchPage(int page) {
    CURL* curl = curl_easy_init();
    string response;
    if (curl) {
        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return response;
}

vector<string> topArticles(int limit) {
    
    struct Article {
        string name;
        int num_comments;
    };

    vector<Article> articles;

    string firstPage = fetchPage(1);
    json data = json::parse(firstPage);
    int total_pages = data["total_pages"];

 
    auto processPage = [&](json& pageData) {
        for (auto& item : pageData["data"]) {
            
            string name = "";
            if (!item["title"].is_null()) {
                name = item["title"].get<string>();
            } else if (!item["story_title"].is_null()) {
                name = item["story_title"].get<string>();
            } else {
                continue; 
            }

            int comments = 0;
            if (!item["num_comments"].is_null()) {
                comments = item["num_comments"].get<int>();
            }

            articles.push_back({name, comments});
        }
    };

    processPage(data);

    for (int page = 2; page <= total_pages; page++) {
        string raw = fetchPage(page);
        json pageData = json::parse(raw);
        processPage(pageData);
    }

    sort(articles.begin(), articles.end(), [](const Article& a, const Article& b) {
        if (a.num_comments != b.num_comments)
            return a.num_comments > b.num_comments;  
        return a.name > b.name;                        
    });

    
    vector<string> result;
    for (int i = 0; i < limit && i < (int)articles.size(); i++) {
        result.push_back(articles[i].name);
    }
    return result;
}

int main() {
    int limit = 2;
    vector<string> top = topArticles(limit);
    for (const string& title : top) {
        cout << title << "\n";
    }
    return 0;
}