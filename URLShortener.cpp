#include "URLShortener.h"
#include <fstream>
#include <iostream>
#include <algorithm>
using namespace std;

URLShortener::URLShortener() : nextId(1) { loadFromFile(); }

string URLShortener::encodeBase62(long long id) {
    const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    if (id == 0) return "a";
    string result;
    while (id > 0) {
        result += chars[id % 62];
        id /= 62;
    }
    reverse(result.begin(), result.end());
    return result;
}

string URLShortener::shortenURL(const string& url) {
    auto existing = originalToShort.find(url);
    if (existing != originalToShort.end()) return existing->second;

    string code = encodeBase62(nextId++);
    shortToData[code] = {url, 0};
    originalToShort[url] = code;
    return code;
}

string URLShortener::getOriginalURL(const string& code) {
    auto it = shortToData.find(code);
    if (it == shortToData.end()) return "";
    ++it->second.clicks;
    return it->second.originalURL;
}

void URLShortener::displayStatistics() const {
    long long totalClicks = 0, highest = -1;
    string mostAccessed;

    for (const auto& item : shortToData) {
        totalClicks += item.second.clicks;
        if (item.second.clicks > highest) {
            highest = item.second.clicks;
            mostAccessed = item.second.originalURL;
        }
    }

    cout << "\n===== STATISTICS =====\n"
         << "Total URLs: " << shortToData.size() << "\n"
         << "Total clicks: " << totalClicks << "\n";
    if (shortToData.empty()) cout << "Most accessed URL: None\n";
    else cout << "Most accessed URL: " << mostAccessed << " (" << highest << " clicks)\n";
}

void URLShortener::saveToFile() const {
    ofstream file("data.txt");
    if (!file) return;
    for (const auto& item : shortToData)
        file << item.first << "|" << item.second.clicks << "|" << item.second.originalURL << "\n";
    file << "NEXT_ID|" << nextId << "\n";
}

void URLShortener::loadFromFile() {
    ifstream file("data.txt");
    if (!file) return;

    string line;
    while (getline(file, line)) {
        if (line.rfind("NEXT_ID|", 0) == 0) {
            nextId = stoll(line.substr(8));
            continue;
        }

        size_t first = line.find('|');
        size_t second = line.find('|', first + 1);
        if (first == string::npos || second == string::npos) continue;

        string code = line.substr(0, first);
        long long clicks = stoll(line.substr(first + 1, second - first - 1));
        string url = line.substr(second + 1);

        shortToData[code] = {url, clicks};
        originalToShort[url] = code;
    }
}