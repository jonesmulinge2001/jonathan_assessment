#include <bits/stdc++.h>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// simple struct to hold what we care about
struct Article {
    string name;
    int comments;
};

// curl writes response here
size_t WriteCallback(void* contents, size_t size, size_t nmemb, string* output) {
    output->append((char*)contents, size * nmemb);
    return size * nmemb;
}

// basic GET request (no retries, keeping it simple for now)
string fetch(string url) {
    CURL* curl = curl_easy_init();
    string response;

    if (!curl) return response; // just return empty if curl fails

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_perform(curl); // ignoring errors for now (could improve)
    curl_easy_cleanup(curl);

    return response;
}

vector<string> topArticles(int limit) {
    vector<Article> articles;

    int page = 1;
    int total_pages = 1; // will update after first request

    // loop through all pages
    while (page <= total_pages) {
        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
        string res = fetch(url);

        if (res.empty()) {
            page++; // skip if request failed
            continue;
        }

        auto j = json::parse(res);

        // update total pages (important, otherwise we only read page 1)
        total_pages = j["total_pages"];

        // go through articles on this page
        for (auto& item : j["data"]) {
            string name = "";

            // pick title first, fallback to story_title
            if (!item["title"].is_null()) {
                name = item["title"];
            } else if (!item["story_title"].is_null()) {
                name = item["story_title"];
            } else {
                continue; // nothing usable, skip
            }

            // some entries have null comments, treat as 0
            int comments = 0;
            if (!item["num_comments"].is_null()) {
                comments = item["num_comments"];
            }

            articles.push_back({name, comments});
        }

        page++;
    }

    // sort:
    // 1. more comments first
    // 2. if tie, name in descending order
    sort(articles.begin(), articles.end(), [](const Article& a, const Article& b) {
        if (a.comments != b.comments)
            return a.comments > b.comments;
        return a.name > b.name;
    });

    // collect top 'limit'
    vector<string> result;
    for (int i = 0; i < limit && i < articles.size(); i++) {
        result.push_back(articles[i].name);
    }

    return result;
}