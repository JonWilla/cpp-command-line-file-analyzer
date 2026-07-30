#include "FileAnalyzer.hpp"
#include "ReportFormatter.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

namespace {
int passed = 0;

void expect(bool condition, const std::string& name) {
    if (!condition) {
        throw std::runtime_error("FAILED: " + name);
    }
    ++passed;
}

void write(const fs::path& path, const std::string& content) {
    std::ofstream output(path, std::ios::binary);
    output << content;
}
}

int main() {
    const fs::path directory = fs::temp_directory_path() / "file-analyzer-tests";
    fs::remove_all(directory);
    fs::create_directories(directory / "nested");

    try {
        const fs::path sample = directory / "sample.txt";
        write(sample, "Hello world\n\nHELLO C++ world\nSearch this line\n");
        write(directory / "data.csv", "name,value\nalpha,1\n");
        write(directory / "nested" / "notes.md", "# Notes\n");

        FileAnalyzer analyzer;
        const auto stats = analyzer.analyze(sample);
        expect(stats.lines == 4, "counts lines");
        expect(stats.blankLines == 1, "counts blank lines");
        expect(stats.words == 8, "counts words");
        expect(stats.characters == 42, "counts characters excluding newlines");
        expect(stats.longestLine == 16, "finds longest line");
        expect(stats.frequencies.at("hello") == 2, "normalizes word case");
        expect(stats.frequencies.at("world") == 2, "counts word frequencies");
        expect(FileAnalyzer::topWords(stats, 1).front().first == "hello", "sorts top words");

        const auto insensitive = analyzer.search(sample, "hello");
        expect(insensitive.size() == 2, "searches case-insensitively");
        const auto sensitive = analyzer.search(sample, "HELLO", true);
        expect(sensitive.size() == 1 && sensitive.front().lineNumber == 3,
               "searches case-sensitively");
        expect(analyzer.search(sample, "missing").empty(), "handles no search matches");

        const auto shallow = analyzer.scanDirectory(directory);
        expect(shallow.files == 2, "scans directory");
        expect(shallow.extensions.at(".txt") == 1, "groups txt extension");
        expect(shallow.extensions.at(".csv") == 1, "groups csv extension");

        const auto recursive = analyzer.scanDirectory(directory, true);
        expect(recursive.files == 3, "scans recursively");
        expect(recursive.extensions.at(".md") == 1, "finds nested extensions");

        expect(ReportFormatter::fileReport(stats, 3).find("FILE ANALYZER REPORT")
                   != std::string::npos,
               "formats file report");
        expect(ReportFormatter::searchReport("hello", insensitive).find("Matching lines   : 2")
                   != std::string::npos,
               "formats search report");
        expect(ReportFormatter::directoryReport(recursive).find("DIRECTORY SCAN REPORT")
                   != std::string::npos,
               "formats directory report");

        bool missingRejected = false;
        try {
            analyzer.analyze(directory / "missing.txt");
        } catch (const std::runtime_error&) {
            missingRejected = true;
        }
        expect(missingRejected, "rejects missing files");

        const fs::path binary = directory / "binary.bin";
        write(binary, std::string("text\0binary", 11));
        bool binaryRejected = false;
        try {
            analyzer.analyze(binary);
        } catch (const std::runtime_error&) {
            binaryRejected = true;
        }
        expect(binaryRejected, "rejects binary files");

        bool emptyQueryRejected = false;
        try {
            analyzer.search(sample, "");
        } catch (const std::runtime_error&) {
            emptyQueryRejected = true;
        }
        expect(emptyQueryRejected, "rejects empty queries");

        fs::remove_all(directory);
        std::cout << "All " << passed << " file analyzer tests passed.\n";
        return 0;
    } catch (const std::exception& error) {
        fs::remove_all(directory);
        std::cerr << error.what() << '\n';
        return 1;
    }
}
