#pragma once
#include "Card.h"
#include <vector>
#include <string>

using namespace std;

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
    vector<int> kickers;
    string name;
    vector<Card> bestCards;
    
    bool operator>(const HandResult& other) const;
    bool operator<(const HandResult& other) const;
    bool operator==(const HandResult& other) const;
};

class HandEvaluator {
public:
    static HandResult evaluate(const vector<Card>& holeCards, const vector<Card>& board);
    static string rankToString(HandRank rank);
private:
    static HandResult evaluate5(const vector<Card>& cards);
};