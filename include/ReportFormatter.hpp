#pragma once

#include "FileAnalyzer.hpp"

#include <cstddef>
#include <string>
#include <vector>

class ReportFormatter {
public:
    static std::string fileReport(const FileStatistics& statistics, std::size_t topCount);
    static std::string searchReport(
        const std::string& query,
        const std::vector<SearchMatch>& matches);
    static std::string directoryReport(const DirectoryStatistics& statistics);
};
