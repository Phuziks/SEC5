#pragma once

#include <string>
#include <vector>
#include <set>

std::string trim(const std::string& text);

std::set<std::string> loadAllowedHeaders(
    const std::string& filename
);

std::string extractHeader(
    const std::string& line
);

std::string removeComments(
    const std::string& line,
    bool& inBlockComment
);

std::vector<std::string> extractHeaders(
    const std::string& filename
);

std::vector<std::string> findForbiddenHeaders(
    const std::vector<std::string>& foundHeaders,
    const std::set<std::string>& allowedHeaders
);