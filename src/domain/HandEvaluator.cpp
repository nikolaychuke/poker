#include "HandEvaluator.h"
#include <map>
#include <set>
#include <sstream>
#include <algorithm>

std::string HandEvaluator::rankToString(HandRank rank) {
    switch(rank) {
        case HandRank::HIGH_CARD: return "Старшая карта";
        case HandRank::PAIR: return "Пара";
        case HandRank::TWO_PAIR: return "Две пары";
        case HandRank::THREE_OF_A_KIND: return "Сет (Тройка)";
        case HandRank::STRAIGHT: return "Стрит";
        case HandRank::FLUSH: return "Флеш";
        case HandRank::FULL_HOUSE: return "Фулл-хаус";
        case HandRank::FOUR_OF_A_KIND: return "Каре";
        case HandRank::STRAIGHT_FLUSH: return "Стрит-флеш";
        case HandRank::ROYAL_FLUSH: return "Флеш-рояль";
    }
    return "Неизвестно";
}

bool HandResult::operator>(const HandResult& other) const {
    if (rank != other.rank) return rank > other.rank;
    return kickers > other.kickers;
}

bool HandResult::operator<(const HandResult& other) const {
    return other > *this;
}

bool HandResult::operator==(const HandResult& other) const {
    return rank == other.rank && kickers == other.kickers;
}

HandResult HandEvaluator::evaluate(const std::vector<Card>& holeCards, const std::vector<Card>& board) {
    std::vector<Card> all = holeCards;
    all.insert(all.end(), board.begin(), board.end());
    
    std::vector<std::vector<Card>> combinations;
    int n = all.size();
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            for (int k = j + 1; k < n; ++k) {
                for (int l = k + 1; l < n; ++l) {
                    for (int m = l + 1; m < n; ++m) {
                        combinations.push_back({all[i], all[j], all[k], all[l], all[m]});
                    }
                }
            }
        }
    }

    HandResult best = {HandRank::HIGH_CARD, {}, "", "", {}};
    for (const auto& comb : combinations) {
        HandResult res = evaluate5(comb);
        if (res > best) {
            best = res;
        }
    }
    return best;
}

HandResult HandEvaluator::evaluate5(const std::vector<Card>& cards) {
    std::map<Rank, int> rankCounts;
    std::map<Suit, int> suitCounts;
    for (const auto& c : cards) {
        rankCounts[c.rank]++;
        suitCounts[c.suit]++;
    }

    bool isFlush = false;
    for (auto const& [suit, count] : suitCounts) {
        if (count == 5) isFlush = true;
    }

    std::vector<int> ranks;
    for (auto const& [rank, count] : rankCounts) {
        ranks.push_back(static_cast<int>(rank));
    }
    std::sort(ranks.rbegin(), ranks.rend());

    bool isStraight = false;
    int straightHigh = 0;
    if (ranks.size() == 5) {
        if (ranks[0] - ranks[4] == 4) {
            isStraight = true;
            straightHigh = ranks[0];
        } else if (ranks[0] == 14 && ranks[1] == 5 && ranks[2] == 4 && ranks[3] == 3 && ranks[4] == 2) {
            isStraight = true;
            straightHigh = 5;
        }
    }

    std::vector<std::pair<int, int>> freq;
    for (auto const& [rank, count] : rankCounts) {
        freq.push_back({count, static_cast<int>(rank)});
    }
    std::sort(freq.rbegin(), freq.rend());

    auto getCardsByRank = [&](int r) {
        std::vector<Card> res;
        for (const auto& c : cards) if (static_cast<int>(c.rank) == r) res.push_back(c);
        return res;
    };

    if (isStraight && isFlush) {
        if (straightHigh == 14) {
            return {HandRank::ROYAL_FLUSH, {straightHigh}, "Флеш-рояль", "", cards};
        }
        return {HandRank::STRAIGHT_FLUSH, {straightHigh}, "Стрит-флеш", "", cards};
    }

    if (freq[0].first == 4) {
        return {HandRank::FOUR_OF_A_KIND, {freq[0].second, freq[1].second}, "Каре", "", getCardsByRank(freq[0].second)};
    }
    if (freq[0].first == 3 && freq[1].first == 2) {
        auto fullHouseCards = getCardsByRank(freq[0].second);
        auto pair = getCardsByRank(freq[1].second);
        fullHouseCards.insert(fullHouseCards.end(), pair.begin(), pair.end());
        return {HandRank::FULL_HOUSE, {freq[0].second, freq[1].second}, "Фулл-хаус", "", fullHouseCards};
    }
    if (isFlush) {
        return {HandRank::FLUSH, ranks, "Флеш", "", cards};
    }
    if (isStraight) {
        return {HandRank::STRAIGHT, {straightHigh}, "Стрит", "", cards};
    }
    if (freq[0].first == 3) {
        auto trips = getCardsByRank(freq[0].second);
        std::vector<Card> kickers;
        for (const auto& c : cards) if (static_cast<int>(c.rank) != freq[0].second) kickers.push_back(c);
        std::sort(kickers.begin(), kickers.end(), [](const Card& a, const Card& b) { return a.rank > b.rank; });
        trips.push_back(kickers[0]); trips.push_back(kickers[1]);
        return {HandRank::THREE_OF_A_KIND, {freq[0].second, freq[1].second, freq[2].second}, "Сет (Тройка)", "", trips};
    }
    if (freq[0].first == 2 && freq[1].first == 2) {
        auto pair1 = getCardsByRank(freq[0].second);
        auto pair2 = getCardsByRank(freq[1].second);
        std::vector<Card> kickers;
        for (const auto& c : cards) if (static_cast<int>(c.rank) != freq[0].second && static_cast<int>(c.rank) != freq[1].second) kickers.push_back(c);
        pair1.insert(pair1.end(), pair2.begin(), pair2.end());
        pair1.push_back(kickers[0]);
        return {HandRank::TWO_PAIR, {freq[0].second, freq[1].second, freq[2].second}, "Две пары", "", pair1};
    }
    if (freq[0].first == 2) {
        auto pair = getCardsByRank(freq[0].second);
        std::vector<Card> kickers;
        for (const auto& c : cards) if (static_cast<int>(c.rank) != freq[0].second) kickers.push_back(c);
        std::sort(kickers.begin(), kickers.end(), [](const Card& a, const Card& b) { return a.rank > b.rank; });
        pair.push_back(kickers[0]); pair.push_back(kickers[1]); pair.push_back(kickers[2]);
        return {HandRank::PAIR, {freq[0].second, freq[1].second, freq[2].second, freq[3].second}, "Пара", "", pair};
    }

    return {HandRank::HIGH_CARD, ranks, "Старшая карта", "", cards};
}