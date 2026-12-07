#pragma once
#include <string>
#include <vector>

class ConsoleUI {
public:
    static void clear();
    static void printPlayersList(const std::vector<std::string>& players);
    static int getMenuChoice();
};