#pragma once
#include <string>
#include <vector>
#include <algorithm>

enum class Suit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum class Rank { TWO=2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

struct Card {
    Rank rank;
    Suit suit;

    std::string toString() const {
        std::string r, s;
        switch(rank) {
            case Rank::TWO: r="2"; break; case Rank::THREE: r="3"; break;
            case Rank::FOUR: r="4"; break; case Rank::FIVE: r="5"; break;
            case Rank::SIX: r="6"; break; case Rank::SEVEN: r="7"; break;
            case Rank::EIGHT: r="8"; break; case Rank::NINE: r="9"; break;
            case Rank::TEN: r="10"; break; case Rank::JACK: r="J"; break;
            case Rank::QUEEN: r="Q"; break; case Rank::KING: r="K"; break;
            case Rank::ACE: r="A"; break;
        }
        switch(suit) {
            case Suit::HEARTS: s="♥"; break; case Suit::DIAMONDS: s="♦"; break;
            case Suit::CLUBS: s="♣"; break; case Suit::SPADES: s="♠"; break;
        }
        return r + s;
    }

    bool operator==(const Card& other) const {
        return rank == other.rank && suit == other.suit;
    }
    
    bool operator<(const Card& other) const {
        return rank < other.rank;
    }
};