#include "ConsoleUI.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;

void ConsoleUI::clear() {
    cout << "\033[2J\033[1;1H";
}

void ConsoleUI::printPlayersList(const vector<string>& players) {
    cout << "--- СПИСОК ИГРОКОВ ---\n";
    for (size_t i = 0; i < players.size(); ++i) {
        cout << i + 1 << ". " << players[i] << "\n";
    }
}

int ConsoleUI::getMenuChoice() {
    int choice;
    while (true) {
        cout << "\n=== POKER SIMULATOR ===\n";
        cout << "1. Играть прифлоп\n";
        cout << "2. Играть с флопом\n";
        cout << "3. Играть с тёрном\n";
        cout << "4. Статистика\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода. Введите число.\n";
            continue;
        }

        if (choice < 0 || choice > 4) {
            cout << "Ошибка: выберите 0, 1, 2, 3 или 4.\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return choice;
    }
}

string ConsoleUI::getPlayerName() {
    string name;
    while (true) {
        cout << "Введите ваш ник: ";
        if (cin >> name) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return name;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка ввода. Попробуйте снова.\n";
    }
}

int ConsoleUI::getOpponentsCount() {
    int count;
    while (true) {
        cout << "Введите количество соперников (1-22): ";
        if (!(cin >> count)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода. Введите число.\n";
            continue;
        }
        if (count < 1 || count > 22) {
            cout << "Ошибка: количество соперников должно быть от 1 до 22.\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return count;
    }
}

int ConsoleUI::getInitialStack() {
    int stack;
    while (true) {
        cout << "Введите стартовый стек: ";
        if (!(cin >> stack)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода. Введите число.\n";
            continue;
        }
        if (stack <= 0) {
            cout << "Ошибка: стек должен быть больше 0.\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return stack;
    }
}

void ConsoleUI::waitForEnter() {
    cout << "\nНажмите Enter для продолжения...";
    if (cin.peek() == '\n') {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.get();
}