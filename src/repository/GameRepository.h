#pragma once
#include <string>
#include <vector>
#include "domain/GameModels.h"

class GameRepository {
private:
    std::string connStr_;
public:
    explicit GameRepository(std::string connStr);
    
    int createGame(const std::string& playerName, int mode, int initialStack, int oppCount);
    void finishGame(int gameId, int finalStack, const std::string& result);
    void saveHand(int gameId, const HandHistory& hand);
    
    std::vector<std::string> getAllPlayers();
    void printPlayerGames(const std::string& playerName);
    void printHandHistory(const std::string& playerName, int gameIndex);
};