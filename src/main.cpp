#include "FileAnalyzer.hpp"
#include "ReportFormatter.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {
void printUsage() {
    std::cout
        << "C++ Command-Line File Analyzer\n\n"
        << "Usage:\n"
        << "  file-analyzer analyze <file> [--top N]\n"
        << "  file-analyzer search <file> <text> [--case-sensitive]\n"
        << "  file-analyzer scan <directory> [--recursive]\n"
        << "  file-analyzer --help\n";
}

std::size_t parsePositiveNumber(const std::string& value) {
    std::size_t parsedCharacters = 0;
    const auto number = std::stoul(value, &parsedCharacters);
    if (parsedCharacters != value.size() || number == 0) {
        throw std::runtime_error("Expected a positive whole number, received: " + value);
    }
    return number;
}
}

int main(int argc, char* argv[]) {
    try {
        if (argc < 2 || std::string(argv[1]) == "--help") {
            printUsage();
            return argc < 2 ? 1 : 0;
        }

        const std::string command = argv[1];
        FileAnalyzer analyzer;

        if (command == "analyze") {
            if (argc < 3) {
                throw std::runtime_error("The analyze command requires a file path.");
            }
            std::size_t topCount = 10;
            for (int index = 3; index < argc; ++index) {
                if (std::string(argv[index]) == "--top" && index + 1 < argc) {
                    topCount = parsePositiveNumber(argv[++index]);
                } else {
                    throw std::runtime_error("Unknown analyze option: " + std::string(argv[index]));
                }
            }
            std::cout << ReportFormatter::fileReport(analyzer.analyze(argv[2]), topCount);
            return 0;
        }

        if (command == "search") {
            if (argc < 4) {
                throw std::runtime_error("The search command requires a file path and search text.");
            }
            bool caseSensitive = false;
            if (argc == 5 && std::string(argv[4]) == "--case-sensitive") {
                caseSensitive = true;
            } else if (argc > 4) {
                throw std::runtime_error("Unknown search option: " + std::string(argv[4]));
            }
            std::cout << ReportFormatter::searchReport(
                argv[3], analyzer.search(argv[2], argv[3], caseSensitive));
            return 0;
        }

        if (command == "scan") {
            if (argc < 3) {
                throw std::runtime_error("The scan command requires a directory path.");
            }
            bool recursive = false;
            if (argc == 4 && std::string(argv[3]) == "--recursive") {
                recursive = true;
            } else if (argc > 3) {
                throw std::runtime_error("Unknown scan option: " + std::string(argv[3]));
            }
            std::cout << ReportFormatter::directoryReport(
                analyzer.scanDirectory(argv[2], recursive));
            return 0;
        }

        throw std::runtime_error("Unknown command: " + command);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n\n";
        printUsage();
        return 2;
    }
}
