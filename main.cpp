#include <iostream>
#include <string>
#include "URLShortener.h"
using namespace std;

int main() {
    URLShortener app;
    int choice;

    while (true) {
        cout << "\n===== URL SHORTENER =====\n"
             << "1. Shorten URL\n2. Retrieve URL\n3. Statistics\n4. Exit\n"
             << "Choice: ";
        if (!(cin >> choice)) return 0;
        cin.ignore(10000, '\n');

        if (choice == 1) {
            string url;
            cout << "Long URL: ";
            getline(cin, url);
            if (url.empty()) { cout << "URL cannot be empty.\n"; continue; }
            cout << "Short URL: https://short.ly/" << app.shortenURL(url) << "\n";
        } else if (choice == 2) {
            string code;
            cout << "Short code: ";
            getline(cin, code);
            string url = app.getOriginalURL(code);
            cout << (url.empty() ? "Short code not found.\n" : "Original URL: " + url + "\n");
        } else if (choice == 3) {
            app.displayStatistics();
        } else if (choice == 4) {
            app.saveToFile();
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}