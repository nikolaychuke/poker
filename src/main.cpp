#include <iostream>
#include "repository/Database.h"
#include "repository/GameRepository.h"
#include "service/PokerService.h"
#include "cli/ConsoleUI.h"

int main() {
    try {
        std::string connStr = Database::getConnectionString();
        GameRepository repo(connStr);
        PokerService service(repo);

        while (true) {
            ConsoleUI::clear();
            int choice = ConsoleUI::getMenuChoice();

            if (choice >= 1 && choice <= 3) {
                std::string name = ConsoleUI::getPlayerName();
                int opponents = ConsoleUI::getOpponentsCount();
                int stack = ConsoleUI::getInitialStack();

                service.playGame(name, choice, stack, opponents);
                ConsoleUI::waitForEnter();
            }
            else if (choice == 4) {
                ConsoleUI::clear();
                service.viewStats();
                ConsoleUI::waitForEnter();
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