cmake_minimum_required(VERSION 3.20)
project(Kanban)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(ftxui URL https://github.com/ArthurSonzogni/FTXUI/archive/refs/tags/v5.0.0.zip)
FetchContent_Declare(googletest URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
FetchContent_MakeAvailable(ftxui googletest)

add_executable(kanban main.cpp)
target_link_libraries(kanban ftxui::dom ftxui::screen)

add_executable(kanban_tests tests.cpp)
target_link_libraries(kanban_tests GTest::gtest_main)
enable_testing()
add_test(NAME KanbanTests COMMAND kanban_tests)
