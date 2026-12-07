cmake_minimum_required(VERSION 3.16)
project(PokerSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PostgreSQL REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_executable(poker_simulator
    src/main.cpp
    src/cli/ConsoleUI.cpp
    src/domain/HandEvaluator.cpp
    src/repository/GameRepository.cpp
    src/service/PokerService.cpp
)

target_include_directories(poker_simulator PRIVATE src)
target_link_libraries(poker_simulator PRIVATE PkgConfig::PQXX PostgreSQL::PostgreSQL)