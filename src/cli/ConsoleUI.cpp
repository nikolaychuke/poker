#include "ConsoleUI.h"
#include <iostream>
#include <limits>

void ConsoleUI::clear() {
    std::cout << "\033[2J\033[1;1H";
}

void ConsoleUI::printPlayersList(const std::vector<std::string>& players) {
    std::cout << "--- СПИСОК ИГРОКОВ ---\n";
    for (size_t i = 0; i < players.size(); ++i) {
        std::cout << i + 1 << ". " << players[i] << "\n";
    }
}

int ConsoleUI::getMenuChoice() {
    int choice;
    std::cout << "\n=== POKER SIMULATOR ===\n";
    std::cout << "1. Играть прифлоп\n";
    std::cout << "2. Играть с флопом\n";
    std::cout << "3. Играть с тёрном\n";
    std::cout << "4. Статистика\n";
    std::cout << "0. Выход\n";
    std::cout << "Выбор: ";
    while (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода. Введите число: ";
    }
    return choice;
}