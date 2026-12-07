#pragma once
#include "repository/GameRepository.h"
#include "domain/Card.h"
#include <vector>
#include <random>

class PokerService {
private:
    GameRepository& repo_;
    std::mt19937 rng_;
    
    std::vector<Card> createDeck();
    void shuffleDeck(std::vector<Card>& deck);
    std::string getBoardString(const std::vector<Card>& board, int visibleCount);
    std::string getOpponentsString(const std::vector<std::vector<Card>>& hands);

public:
    explicit PokerService(GameRepository& repo);
    void playGame(const std::string& playerName, int mode, int initialStack, int oppCount);
    void viewStats();
};