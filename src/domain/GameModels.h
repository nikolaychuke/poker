#pragma once
#include <string>
#include "Card.h"

using namespace std;

struct HandHistory {
    int number;
    string playerCardsStr;
    string boardStr;
    string opponentsStr;
    string action;
    string result;
    string winningReason;
    int stackAfter;
};