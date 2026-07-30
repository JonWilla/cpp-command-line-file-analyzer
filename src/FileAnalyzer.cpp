#include "FileAnalyzer.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

void FileAnalyzer::validateTextFile(const fs::path& path) {
    if (!fs::exists(path)) {
        throw std::runtime_error("Path does not exist: " + path.string());
    }
    if (!fs::is_regular_file(path)) {
        throw std::runtime_error("Path is not a regular file: " + path.string());
    }

    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("File cannot be opened: " + path.string());
    }

    char byte{};
    std::size_t inspected = 0;
    while (inspected < 4096 && input.get(byte)) {
        if (byte == '\0') {
            throw std::runtime_error("Binary files are not supported: " + path.string());
        }
        ++inspected;
    }
}

std::string FileAnalyzer::lower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return value;
}

std::vector<std::string> FileAnalyzer::tokenize(const std::string& line) {
    std::vector<std::string> words;
    std::string current;

    for (unsigned char character : line) {
        if (std::isalnum(character) || character == '\'') {
            current.push_back(static_cast<char>(std::tolower(character)));
        } else if (!current.empty()) {
            words.push_back(current);
            current.clear();
        }
    }
    if (!current.empty()) {
        words.push_back(current);
    }
    return words;
}

FileStatistics FileAnalyzer::analyze(const fs::path& path) const {
    validateTextFile(path);

    std::ifstream input(path);
    FileStatistics result;
    result.path = path;
    result.bytes = fs::file_size(path);
    std::size_t totalWordCharacters = 0;
    std::string line;

    while (std::getline(input, line)) {
        ++result.lines;
        result.characters += line.size();
        result.longestLine = std::max(result.longestLine, line.size());

        if (std::all_of(line.begin(), line.end(), [](unsigned char character) {
                return std::isspace(character);
            })) {
            ++result.blankLines;
        }

        for (const auto& word : tokenize(line)) {
            ++result.words;
            totalWordCharacters += word.size();
            ++result.frequencies[word];
        }
    }

    if (result.words > 0) {
        result.averageWordLength =
            static_cast<double>(totalWordCharacters) / static_cast<double>(result.words);
    }
    return result;
}

std::vector<SearchMatch> FileAnalyzer::search(
    const fs::path& path,
    const std::string& query,
    bool caseSensitive) const {
    validateTextFile(path);
    if (query.empty()) {
        throw std::runtime_error("Search query cannot be empty.");
    }

    std::ifstream input(path);
    std::vector<SearchMatch> matches;
    std::string line;
    std::size_t lineNumber = 0;
    const std::string needle = caseSensitive ? query : lower(query);

    while (std::getline(input, line)) {
        ++lineNumber;
        const std::string haystack = caseSensitive ? line : lower(line);
        if (haystack.find(needle) != std::string::npos) {
            matches.push_back({lineNumber, line});
        }
    }
    return matches;
}

DirectoryStatistics FileAnalyzer::scanDirectory(const fs::path& path, bool recursive) const {
    if (!fs::exists(path)) {
        throw std::runtime_error("Path does not exist: " + path.string());
    }
    if (!fs::is_directory(path)) {
        throw std::runtime_error("Path is not a directory: " + path.string());
    }

    DirectoryStatistics result;
    result.path = path;

    const auto collect = [&result](const fs::directory_entry& entry) {
        if (!entry.is_regular_file()) {
            return;
        }
        ++result.files;
        result.bytes += entry.file_size();
        std::string extension = lower(entry.path().extension().string());
        if (extension.empty()) {
            extension = "[no extension]";
        }
        ++result.extensions[extension];
    };

    if (recursive) {
        for (const auto& entry : fs::recursive_directory_iterator(
                 path, fs::directory_options::skip_permission_denied)) {
            collect(entry);
        }
    } else {
        for (const auto& entry : fs::directory_iterator(
                 path, fs::directory_options::skip_permission_denied)) {
            collect(entry);
        }
    }
    return result;
}

std::vector<std::pair<std::string, std::size_t>> FileAnalyzer::topWords(
    const FileStatistics& statistics,
    std::size_t limit) {
    std::vector<std::pair<std::string, std::size_t>> words(
        statistics.frequencies.begin(), statistics.frequencies.end());
    std::sort(words.begin(), words.end(), [](const auto& left, const auto& right) {
        return left.second != right.second
            ? left.second > right.second
            : left.first < right.first;
    });
    if (words.size() > limit) {
        words.resize(limit);
    }
    return words;
}
