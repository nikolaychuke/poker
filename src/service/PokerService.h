#pragma once
#include "repository/GameRepository.h"
#include "domain/Card.h"
#include <vector>
#include <random>

using namespace std;

class PokerService {
private:
    GameRepository& repo_;
    mt19937 rng_;
    
    vector<Card> createDeck();
    void shuffleDeck(vector<Card>& deck);
    string getBoardString(const vector<Card>& board, int visibleCount);
    string getOpponentsString(const vector<vector<Card>>& hands);

public:
    explicit PokerService(GameRepository& repo);
    void playGame(const string& playerName, int mode, int initialStack, int oppCount);
    void viewStats();
};