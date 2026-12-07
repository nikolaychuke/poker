#pragma once
#include "Card.h"
#include <vector>
#include <string>

enum class HandRank {
    HIGH_CARD = 1,
    PAIR,
    TWO_PAIR,
    THREE_OF_A_KIND,
    STRAIGHT,
    FLUSH,
    FULL_HOUSE,
    FOUR_OF_A_KIND,
    STRAIGHT_FLUSH,
    ROYAL_FLUSH
};

struct HandResult {
    HandRank rank;
    std::vector<int> kickers;
    std::string name;
    std::string details;
    std::vector<Card> bestCards;
    
    bool operator>(const HandResult& other) const;
    bool operator<(const HandResult& other) const;
    bool operator==(const HandResult& other) const;
};

class HandEvaluator {
public:
    static HandResult evaluate(const std::vector<Card>& holeCards, const std::vector<Card>& board);
    static std::string rankToString(HandRank rank);
private:
    static HandResult evaluate5(const std::vector<Card>& cards);
};