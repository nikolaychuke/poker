#pragma once
#include <string>
#include <vector>
#include "domain/GameModels.h"

using namespace std;

class GameRepository {
private:
    string connStr_;
public:
    explicit GameRepository(string connStr);
    
    int createGame(const string& playerName, int mode, int initialStack, int oppCount);
    void finishGame(int gameId, int finalStack, const string& result);
    void saveHand(int gameId, const HandHistory& hand);
    
    vector<string> getAllPlayers();
    void printPlayerGames(const string& playerName);
    void printHandHistory(const string& playerName, int gameIndex);
};