cmake_minimum_required(VERSION 3.20)
project(file_analyzer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(analyzer
    src/FileAnalyzer.cpp
    src/ReportFormatter.cpp
)
target_include_directories(analyzer PUBLIC include)

add_executable(file-analyzer src/main.cpp)
target_link_libraries(file-analyzer PRIVATE analyzer)

add_executable(file-analyzer-tests tests/FileAnalyzerTests.cpp)
target_link_libraries(file-analyzer-tests PRIVATE analyzer)

enable_testing()
add_test(NAME file-analyzer-tests COMMAND file-analyzer-tests)

if(MSVC)
    target_compile_options(analyzer PRIVATE /W4 /permissive-)
    target_compile_options(file-analyzer PRIVATE /W4 /permissive-)
    target_compile_options(file-analyzer-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(analyzer PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(file-analyzer PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(file-analyzer-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
