#ifndef URL_SHORTENER_H
#define URL_SHORTENER_H
#include <string>
#include <unordered_map>

struct URLData {
    std::string originalURL;
    long long clicks;
};

class URLShortener {
private:
    std::unordered_map<std::string, URLData> shortToData;
    std::unordered_map<std::string, std::string> originalToShort;
    long long nextId;
    std::string encodeBase62(long long id);

public:
    URLShortener();
    std::string shortenURL(const std::string& url);
    std::string getOriginalURL(const std::string& code);
    void displayStatistics() const;
    void saveToFile() const;
    void loadFromFile();
};
#endif