#include "ReportFormatter.hpp"

#include <iomanip>
#include <sstream>

namespace {
std::string formatBytes(std::uintmax_t bytes) {
    constexpr double kilobyte = 1024.0;
    constexpr double megabyte = kilobyte * 1024.0;
    std::ostringstream output;
    output << bytes << " bytes";
    if (bytes >= static_cast<std::uintmax_t>(megabyte)) {
        output << " (" << std::fixed << std::setprecision(2)
               << static_cast<double>(bytes) / megabyte << " MB)";
    } else if (bytes >= static_cast<std::uintmax_t>(kilobyte)) {
        output << " (" << std::fixed << std::setprecision(2)
               << static_cast<double>(bytes) / kilobyte << " KB)";
    }
    return output.str();
}
}

std::string ReportFormatter::fileReport(
    const FileStatistics& statistics,
    std::size_t topCount) {
    std::ostringstream output;
    output << "\nFILE ANALYZER REPORT\n"
           << "============================================================\n"
           << "File             : " << statistics.path.string() << '\n'
           << "Size             : " << formatBytes(statistics.bytes) << '\n'
           << "Lines            : " << statistics.lines << '\n'
           << "Blank lines      : " << statistics.blankLines << '\n'
           << "Words            : " << statistics.words << '\n'
           << "Characters       : " << statistics.characters << '\n'
           << "Longest line     : " << statistics.longestLine << " characters\n"
           << "Average word     : " << std::fixed << std::setprecision(2)
           << statistics.averageWordLength << " characters\n"
           << "Unique words     : " << statistics.frequencies.size() << "\n\n"
           << "TOP " << topCount << " WORDS\n"
           << "------------------------------------------------------------\n";

    const auto words = FileAnalyzer::topWords(statistics, topCount);
    if (words.empty()) {
        output << "(no words found)\n";
    } else {
        std::size_t rank = 1;
        for (const auto& [word, count] : words) {
            output << std::setw(2) << rank++ << ". "
                   << std::left << std::setw(22) << word
                   << std::right << count << '\n';
        }
    }
    return output.str();
}

std::string ReportFormatter::searchReport(
    const std::string& query,
    const std::vector<SearchMatch>& matches) {
    std::ostringstream output;
    output << "\nSEARCH RESULTS\n"
           << "============================================================\n"
           << "Query            : \"" << query << "\"\n"
           << "Matching lines   : " << matches.size() << "\n\n";
    for (const auto& match : matches) {
        output << std::setw(5) << match.lineNumber << " | " << match.line << '\n';
    }
    if (matches.empty()) {
        output << "No matches found.\n";
    }
    return output.str();
}

std::string ReportFormatter::directoryReport(const DirectoryStatistics& statistics) {
    std::ostringstream output;
    output << "\nDIRECTORY SCAN REPORT\n"
           << "============================================================\n"
           << "Directory        : " << statistics.path.string() << '\n'
           << "Files            : " << statistics.files << '\n'
           << "Combined size    : " << formatBytes(statistics.bytes) << "\n\n"
           << "FILES BY EXTENSION\n"
           << "------------------------------------------------------------\n";
    for (const auto& [extension, count] : statistics.extensions) {
        output << std::left << std::setw(24) << extension << std::right << count << '\n';
    }
    if (statistics.extensions.empty()) {
        output << "(directory contains no files)\n";
    }
    return output.str();
}
