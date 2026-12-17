#include <iostream>
#include <exception>
#include <string>
#include <vector>
#include <set>

#include "IncludeAnalyzer.h"

using namespace std;


void printResults(const vector<string>& foundHeaders, const vector<string>& forbiddenHeaders) {
    cout << "========== INCLUDE ANALYZER ==========\n";

    cout << "\nFound headers:\n";

    if (foundHeaders.empty()) {
        cout << "No headers found.\n";
    }

    for (const string& header : foundHeaders) {
        cout << header << '\n';
    }

    cout << "\nForbidden headers:\n";

    if (forbiddenHeaders.empty()) {
        cout << "None\n";
    }

    for (const string& header : forbiddenHeaders) {
        cout << header << '\n';
    }

    cout << "\nStatistics:\n";

    cout << "Total: " << foundHeaders.size() << '\n';

    cout << "Allowed: " << foundHeaders.size() - forbiddenHeaders.size() << '\n';

    cout << "Forbidden: " << forbiddenHeaders.size() << '\n';

    if (forbiddenHeaders.empty()) {
        cout << "\nAll headers are allowed!\n";
    }
    else {
        cout << "\nForbidden headers found!\n";
    }
    cout << "\n======================================\n";
}


int main(int argc, char* argv[]) {

    if (argc != 3) {
        cout << "Usage: " << argv[0] << " <source.cpp> <allowed.txt>\n";

        return 1;
    }

    try {
        string sourceFilename = argv[1];
        string allowedFilename = argv[2];

        set<string> allowedHeaders = loadAllowedHeaders(allowedFilename);

        vector<string> foundHeaders = extractHeaders(sourceFilename);

        vector<string> forbiddenHeaders = findForbiddenHeaders(foundHeaders, allowedHeaders);

        printResults(foundHeaders, forbiddenHeaders);

        if (!forbiddenHeaders.empty()) {
            return 2;
        }
    }
    catch (const exception& error) {
        cerr << error.what() << '\n';

        return 1;
    }

    return 0;
}