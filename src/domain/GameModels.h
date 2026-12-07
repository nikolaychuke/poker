#pragma once
#include <vector>
#include <string>
#include "Card.h"

struct HandHistory {
    int number;
    std::string playerCardsStr;
    std::string boardStr;
    std::string opponentsStr;
    std::string action;
    std::string result;
    std::string winningReason;
    int stackAfter;
};