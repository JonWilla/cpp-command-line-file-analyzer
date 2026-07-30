# C++ Command-Line File Analyzer

A modern C++17 command-line application that analyzes text files, searches their
contents, and summarizes directories. It demonstrates filesystem programming,
text processing, STL containers and algorithms, defensive error handling,
automated testing, and professional CLI design.

## Features

- Counts bytes, lines, blank lines, words, characters, and unique words
- Calculates longest-line length and average word length
- Ranks words by case-insensitive frequency
- Searches for words or phrases and reports matching line numbers
- Supports optional case-sensitive search
- Scans directories and groups files by extension
- Supports recursive directory traversal
- Rejects missing paths, invalid arguments, and binary files with clear errors

## Technology

- C++17
- CMake 3.20+
- C++ Standard Library: `filesystem`, maps, vectors, streams, and algorithms
- CTest
- GitHub Actions
- CLion-friendly project structure

## Build and Test

### Windows PowerShell

```powershell
.\run-tests.ps1
```

### Any CMake environment

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Usage

```text
file-analyzer analyze <file> [--top N]
file-analyzer search <file> <text> [--case-sensitive]
file-analyzer scan <directory> [--recursive]
file-analyzer --help
```

Run all three demonstrations on Windows:

```powershell
.\run-demo.ps1
```

## Project Structure

```text
cpp-command-line-file-analyzer/
├── .github/workflows/ci.yml
├── include/
├── sample-data/
├── src/
├── tests/
├── CMakeLists.txt
├── LICENSE
├── README.md
├── run-demo.ps1
└── run-tests.ps1
```

## Skills Demonstrated

- Separating domain logic from presentation and command parsing
- Designing immutable result models for file and directory statistics
- Parsing and normalizing text without external dependencies
- Applying deterministic sorting with explicit tie-breaking
- Testing expected behavior and failure paths
- Producing portable builds with CMake

## License

Copyright (c) 2026 Jonny Williams.

This project is licensed under the [MIT License](LICENSE).
