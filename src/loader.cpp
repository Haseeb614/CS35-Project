#include "loader.h"
#include "validator.h"

#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int loadRecords(const char* filePath, PaperList* list) {
    if (filePath == nullptr || list == nullptr) {
        return -1;
    }

    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open records file: " << filePath << std::endl;
        return -1;
    }

    auto trim = [](std::string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) { s.clear(); return; }
        size_t end = s.find_last_not_of(" \t\r\n");
        s = s.substr(start, end - start + 1);
    };

    int loaded = 0;
    std::string line;
    bool firstLine = true;

    while (std::getline(file, line)) {
        // Strip trailing whitespace / CR
        while (!line.empty() &&
               (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
            line.pop_back();
        }
        if (line.empty()) continue;

        // Skip header
        if (firstLine) {
            firstLine = false;
            if (line.find("id") != std::string::npos &&
                line.find("title") != std::string::npos) {
                continue;
            }
        }

        std::stringstream ss(line);
        std::string idStr, title, yearStr, citStr;

        std::string extra;
        if (!std::getline(ss, idStr, ',')   ||
            !std::getline(ss, title, ',')   ||
            !std::getline(ss, yearStr, ',') ||
            !std::getline(ss, citStr, ',')  ||
            std::getline(ss, extra, ',')) {
            std::cout << "Warning: malformed line skipped: " << line << std::endl;
            continue;
        }

        trim(idStr);
        trim(title);
        trim(yearStr);
        trim(citStr);

        int id = 0, year = 0, citations = 0;
        try {
            std::size_t p1 = 0, p2 = 0, p3 = 0;
            id        = std::stoi(idStr, &p1);
            year      = std::stoi(yearStr, &p2);
            citations = std::stoi(citStr, &p3);
            if (p1 != idStr.size() || p2 != yearStr.size() || p3 != citStr.size()) {
                std::cout << "Warning: non-numeric field, line skipped: " << line << std::endl;
                continue;
            }
        } catch (...) {
            std::cout << "Warning: non-numeric field, line skipped: " << line << std::endl;
            continue;
        }

        if (id <= 0 || citations < 0) {
            std::cout << "Warning: invalid id or citations, line skipped: " << line << std::endl;
            continue;
        }

        if (isDuplicate(list, id)) {
            std::cout << "Duplicate rejected: id=" << id
                      << " title=\"" << title << "\"" << std::endl;
            continue;
        }

        Paper p{};
        p.id             = id;
        p.year           = year;
        p.citation_count = citations;
        std::strncpy(p.title, title.c_str(), sizeof(p.title) - 1);
        p.title[sizeof(p.title) - 1] = '\0';

        if (!list_insert_front(list, p)) {
            std::cerr << "Error: allocation failed while inserting id=" << id << std::endl;
            file.close();
            return -1;
        }
        ++loaded;
    }

    file.close();
    return loaded;
}
