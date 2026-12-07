#include "GameRepository.h"
#include <pqxx/pqxx>
#include <iostream>
#include <iomanip>

GameRepository::GameRepository(std::string connStr) : connStr_(std::move(connStr)) {}

int GameRepository::createGame(const std::string& playerName, int mode, int initialStack, int oppCount) {
    pqxx::connection c(connStr_);
    pqxx::work w(c);
    
    w.exec_params("INSERT INTO players (name) VALUES ($1) ON CONFLICT (name) DO NOTHING;", playerName);
    pqxx::result r = w.exec_params("SELECT id FROM players WHERE name = $1;", playerName);
    int playerId = r[0][0].as<int>();

    pqxx::result g = w.exec_params(
        "INSERT INTO games (player_id, mode, initial_stack, opponents_count, final_stack, result) "
        "VALUES ($1, $2, $3, $4, $5, 'PLAYING') RETURNING id;",
        playerId, mode, initialStack, oppCount, initialStack
    );
    w.commit();
    return g[0][0].as<int>();
}

void GameRepository::finishGame(int gameId, int finalStack, const std::string& result) {
    pqxx::connection c(connStr_);
    pqxx::work w(c);
    w.exec_params("UPDATE games SET final_stack = $1, result = $2 WHERE id = $3;", finalStack, result, gameId);
    w.commit();
}

void GameRepository::saveHand(int gameId, const HandHistory& hand) {
    pqxx::connection c(connStr_);
    pqxx::work w(c);
    w.exec_params(
        "INSERT INTO hands (game_id, hand_number, player_cards, board_cards, opponents_cards, action, result, winning_reason, stack_after) "
        "VALUES ($1, $2, $3, $4, $5, $6, $7, $8, $9);",
        gameId, hand.number, hand.playerCardsStr, hand.boardStr, hand.opponentsStr, 
        hand.action, hand.result, hand.winningReason, hand.stackAfter
    );
    w.commit();
}

std::vector<std::string> GameRepository::getAllPlayers() {
    pqxx::connection c(connStr_);
    pqxx::work w(c);
    pqxx::result r = w.exec("SELECT name FROM players ORDER BY name;");
    std::vector<std::string> res;
    for (auto row : r) res.push_back(row[0].as<std::string>());
    return res;
}

void GameRepository::printPlayerGames(const std::string& playerName) {
    pqxx::connection c(connStr_);
    pqxx::work w(c);
    
    pqxx::result r = w.exec_params(
        "SELECT g.id, g.mode, g.initial_stack, g.opponents_count, g.final_stack, g.result, g.played_at::text "
        "FROM games g JOIN players p ON g.player_id = p.id "
        "WHERE p.name = $1 ORDER BY g.played_at DESC;", playerName);
    
    if (r.empty()) {
        std::cout << "Нет истории игр для игрока " << playerName << ".\n";
        return;
    }

    std::cout << "--- ИГРЫ ИГРОКА: " << playerName << " ---\n";
    int idx = 1;
    for (auto row : r) {
        std::string modeStr = (row[1].as<int>() == 1) ? "Прифлоп" : (row[1].as<int>() == 2) ? "С флопом" : "С тёрном";
        std::string resStr = row[5].as<std::string>();
        std::string rusRes = (resStr == "WIN") ? "ВЫИГРАЛ" : (resStr == "LOSE") ? "ПРОИГРАЛ" : "ВЫХОД";
        
        std::cout << idx++ << ". Режим: " << modeStr 
                  << " | Стек: " << row[2].as<int>() 
                  << " | Соперников: " << row[3].as<int>() 
                  << " | Итог: " << row[4].as<int>() 
                  << " | Результат: " << rusRes << "\n";
    }
}

void GameRepository::printHandHistory(const std::string& playerName, int gameIndex) {
    pqxx::connection c(connStr_);
    pqxx::work w(c);

    pqxx::result r = w.exec_params(
        "SELECT g.id FROM games g JOIN players p ON g.player_id = p.id "
        "WHERE p.name = $1 ORDER BY g.played_at DESC;", playerName);

    if (gameIndex < 1 || gameIndex > (int)r.size()) {
        std::cout << "Неверный номер игры.\n";
        return;
    }

    int gameId = r[gameIndex - 1][0].as<int>();

    pqxx::result hands = w.exec_params(
        "SELECT hand_number, player_cards, board_cards, opponents_cards, action, result, winning_reason, stack_after "
        "FROM hands WHERE game_id = $1 ORDER BY hand_number;", gameId);

    std::cout << "\n--- ИСТОРИЯ РАЗДАЧ ---\n";
    for (auto row : hands) {
        std::cout << "Раздача: " << row[0].as<int>() << "\n";
        std::cout << "На руках: " << row[1].as<std::string>() << " | Действие: " << row[4].as<std::string>() << "\n";
        std::cout << "Стол: " << row[2].as<std::string>() << "\n";
        std::cout << "Соперники: " << row[3].as<std::string>() << "\n";
        std::cout << row[6].as<std::string>() << "\n";
        std::string resStr = row[5].as<std::string>();
        std::string rusRes = (resStr == "WIN") ? "ВЫИГРАЛ" : (resStr == "LOSE") ? "ПРОИГРАЛ" : "СБРОС";
        std::cout << "Результат: " << rusRes << " | Итого: " << row[7].as<int>() << " фишек\n\n";
    }
}