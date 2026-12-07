#include <iostream>
#include <limits>
#include "repository/Database.h"
#include "repository/GameRepository.h"
#include "service/PokerService.h"
#include "cli/ConsoleUI.h"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (value >= min && value <= max) {
                clearInput();
                return value;
            } else {
                std::cout << "Ошибка: введите число от " << min << " до " << max << ".\n";
            }
        } else {
            std::cout << "Ошибка: введите корректное число.\n";
            clearInput();
        }
    }
}

int main() {
    try {
        std::string connStr = Database::getConnectionString();
        GameRepository repo(connStr);
        PokerService service(repo);

        while (true) {
            ConsoleUI::clear();
            int choice = readInt("=== POKER SIMULATOR ===\n1. Играть прифлоп\n2. Играть с флопом\n3. Играть с тёрном\n4. Статистика\n0. Выход\nВыбор: ", 0, 4);

            if (choice >= 1 && choice <= 3) {
                std::string name;
                std::cout << "Введите ваш ник: ";
                std::cin >> name;
                
                int opponents = readInt("Введите количество соперников (1-22): ", 1, 22);
                int stack = readInt("Введите стартовый стек: ", 1, 10000000);

                                service.playGame(name, choice, stack, opponents);
                
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "\nНажмите Enter для продолжения...";
                std::cin.get();
            } 
            else if (choice == 4) {
                ConsoleUI::clear();
                service.viewStats();
                
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "\nНажмите Enter для продолжения...";
                std::cin.get();
            }
            else if (choice == 0) {
                break;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Критическая ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}