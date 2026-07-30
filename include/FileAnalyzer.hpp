#pragma once

#include <cstddef>
#include <filesystem>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct FileStatistics {
    std::filesystem::path path;
    std::uintmax_t bytes{};
    std::size_t lines{};
    std::size_t blankLines{};
    std::size_t words{};
    std::size_t characters{};
    std::size_t longestLine{};
    double averageWordLength{};
    std::map<std::string, std::size_t> frequencies;
};

struct SearchMatch {
    std::size_t lineNumber{};
    std::string line;
};

struct DirectoryStatistics {
    std::filesystem::path path;
    std::size_t files{};
    std::uintmax_t bytes{};
    std::map<std::string, std::size_t> extensions;
};

class FileAnalyzer {
public:
    FileStatistics analyze(const std::filesystem::path& path) const;
    std::vector<SearchMatch> search(
        const std::filesystem::path& path,
        const std::string& query,
        bool caseSensitive = false) const;
    DirectoryStatistics scanDirectory(
        const std::filesystem::path& path,
        bool recursive = false) const;

    static std::vector<std::pair<std::string, std::size_t>> topWords(
        const FileStatistics& statistics,
        std::size_t limit);

private:
    static void validateTextFile(const std::filesystem::path& path);
    static std::vector<std::string> tokenize(const std::string& line);
    static std::string lower(std::string value);
};
