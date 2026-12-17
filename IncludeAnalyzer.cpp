#include "IncludeAnalyzer.h"

#include <fstream>
#include <cstddef>
#include <stdexcept>
#include <regex>

using namespace std;


string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}


set<string> loadAllowedHeaders(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Error opening file: " + filename);
    }

    set<string> allowedHeaders;
    string line;

    while (getline(file, line)) {
        line = trim(line);

        if (!line.empty()) {
            allowedHeaders.insert(line);
        }
    }

    if (file.bad() || !file.eof()) {
        throw runtime_error("Error reading file: " + filename);
    }

    return allowedHeaders;
}


string extractHeader(const string& line) {
    static const regex pattern(R"regex(^\s*#\s*include\s*(<([^>]+)>|"([^"]+)")\s*$)regex");

    smatch matches;

    if (regex_match(line, matches, pattern)) {
        if (matches[2].matched) {
            return matches[2].str();
        }

        return matches[3].str();
    }

    return "";
}


string removeComments(const string& line, bool& inBlockComment) {
    string result;

    bool inString = false;
    bool inChar = false;

    for (size_t i = 0; i < line.size(); i++) {

        // Processing block comments
        if (inBlockComment) {

            if (line[i] == '*' && i + 1 < line.size() &&line[i + 1] == '/') {

                inBlockComment = false;
                i++;
            }

            continue;
        }

        if (inString || inChar) {

            result += line[i];

            if (line[i] == '\\' && i + 1 < line.size()) {

                result += line[i + 1];
                i++;
            }
            else if (inString && line[i] == '"') {
                inString = false;
            }
            else if (inChar && line[i] == '\'') {
                inChar = false;
            }

            continue;
        }

        if (line[i] == '"') {
            inString = true;
        }

        else if (line[i] == '\'') {
            inChar = true;
        }

        else if (line[i] == '/' && i + 1 < line.size()) {
            if (line[i + 1] == '/') {
                break;
            }

            if (line[i + 1] == '*') {
                inBlockComment = true;
                result += ' ';
                i++;
                continue;
            }
        }

        result += line[i];
    }

    return result;
}


vector<string> extractHeaders(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Error opening file: " + filename);
    }

    vector<string> foundHeaders;
    string line;

    bool inBlockComment = false;

    while (getline(file, line)) {

        string cleanLine = removeComments(line, inBlockComment);

        string header = extractHeader(cleanLine);

        if (!header.empty()) {
            foundHeaders.push_back(header);
        }
    }

    if (file.bad() || !file.eof()) {
        throw runtime_error("Error reading file: " + filename);
    }

    if (inBlockComment) {
        throw runtime_error("Unterminated block comment in file: " + filename);
    }

    return foundHeaders;
}


vector<string> findForbiddenHeaders(const vector<string>& foundHeaders, const set<string>& allowedHeaders) {
    vector<string> forbiddenHeaders;

    for (const string& header : foundHeaders) {

        if (allowedHeaders.find(header) == allowedHeaders.end()) {

            forbiddenHeaders.push_back(header);
        }
    }

    return forbiddenHeaders;
}