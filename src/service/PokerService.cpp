#include "PokerService.h"
#include "domain/HandEvaluator.h"
#include "cli/ConsoleUI.h"
#include <iostream>
#include <algorithm>
#include <set>
#include <limits>

using namespace std;

PokerService::PokerService(GameRepository& repo) : repo_(repo), rng_(random_device{}()) {}

vector<Card> PokerService::createDeck() {
    vector<Card> deck;
    deck.reserve(52);
    for (int s = 0; s <= 3; ++s) {
        for (int r = 2; r <= 14; ++r) {
            Card c;
            c.rank = static_cast<Rank>(r);
            c.suit = static_cast<Suit>(s);
            deck.push_back(c);
        }
    }
    return deck;
}

void PokerService::shuffleDeck(vector<Card>& deck) {
    shuffle(deck.begin(), deck.end(), rng_);
}

string PokerService::getBoardString(const vector<Card>& board, int visibleCount) {
    string res = "";
    for (int i = 0; i < visibleCount && i < (int)board.size(); ++i) {
        res += board[i].toString() + " ";
    }
    return res;
}

string PokerService::getOpponentsString(const vector<vector<Card>>& hands) {
    string res = "";
    for (size_t i = 0; i < hands.size(); ++i) {
        res += to_string(i + 1) + ". " + hands[i][0].toString() + " " + hands[i][1].toString();
        if (i < hands.size() - 1) res += " | ";
    }
    return res;
}

static string formatHandResult(const HandResult& res) {
    string resultStr = res.name + ": ";
    for (const auto& c : res.bestCards) {
        resultStr += c.toString() + " ";
    }
    return resultStr;
}

void PokerService::playGame(const string& playerName, int mode, int initialStack, int oppCount) {
    int gameId = repo_.createGame(playerName, mode, initialStack, oppCount);
    int currentStack = initialStack;
    int multiplier = (mode == 1) ? 3 : (mode == 2) ? 4 : 5;
    int targetWinStack = initialStack * multiplier;
    int handNum = 1;

    cout << "\nИгра началась! Ваш стек: " << currentStack << ". Цель: " << targetWinStack << "\n";

    while (currentStack > 0 && currentStack < targetWinStack) {
        cout << "\n--- РАЗДАЧА " << handNum << " ---\n";
        
        auto deck = createDeck();
        shuffleDeck(deck);

        vector<Card> playerHand;
        playerHand.push_back(deck.back()); deck.pop_back();
        playerHand.push_back(deck.back()); deck.pop_back();

        vector<vector<Card>> oppHands(oppCount);
        for (int i = 0; i < oppCount; ++i) {
            oppHands[i].push_back(deck.back()); deck.pop_back();
            oppHands[i].push_back(deck.back()); deck.pop_back();
        }

        vector<Card> board;
        for (int i = 0; i < 5; ++i) {
            board.push_back(deck.back()); deck.pop_back();
        }

        int visibleBoard = (mode == 1) ? 0 : (mode == 2) ? 3 : 4;
        
        cout << "Ваши карты: " << playerHand[0].toString() << " " << playerHand[1].toString() << "\n";
        if (visibleBoard > 0) {
            cout << "На столе: ";
            for (int i = 0; i < visibleBoard; ++i) cout << board[i].toString() << " ";
            cout << "\n";
        }

        int choice = -1;
        while (choice != 0 && choice != 1 && choice != 2) {
            cout << "\n1. Поставить фишки\n2. Сбросить карты\n0. Выход\nВыбор: ";
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода. Введите 0, 1 или 2.\n";
                continue;
            }
            if (choice == 0) {
                cout << "Вы вышли из игры.\n";
                repo_.finishGame(gameId, currentStack, "QUIT");
                return;
            }
            if (choice != 1 && choice != 2) {
                cout << "Ошибка: выберите 0, 1 или 2.\n";
            }
        }

        HandHistory hh;
        hh.number = handNum;
        hh.playerCardsStr = playerHand[0].toString() + " " + playerHand[1].toString();
        hh.opponentsStr = getOpponentsString(oppHands);
        hh.boardStr = getBoardString(board, 5);

        if (choice == 1) {
            int bet = 0;
            while (true) {
                cout << "Введите сумму ставки (до " << currentStack << " фишек): ";
                if (!(cin >> bet)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Ошибка ввода. Введите число.\n";
                    continue;
                }
                if (bet > currentStack) {
                    cout << "Ошибка: у вас только " << currentStack << " фишек. Введите меньшую сумму.\n";
                    continue;
                }
                if (bet <= 0) {
                    cout << "Ошибка: ставка должна быть больше 0.\n";
                    continue;
                }
                break;
            }
            currentStack -= bet;
            
            cout << "\nПолная доска: ";
            for (const auto& c : board) cout << c.toString() << " ";
            cout << "\n";
            
            HandResult playerRes = HandEvaluator::evaluate(playerHand, board);
            HandResult bestOpponent = {HandRank::HIGH_CARD, {}, "", "", {}};
            vector<HandResult> oppResults;
            
            for (int i = 0; i < oppCount; ++i) {
                HandResult oppRes = HandEvaluator::evaluate(oppHands[i], board);
                oppResults.push_back(oppRes);
                if (oppRes > bestOpponent) bestOpponent = oppRes;
                cout << "Соперник " << i+1 << ": " << oppHands[i][0].toString() << " " << oppHands[i][1].toString() 
                          << " - " << formatHandResult(oppRes) << "\n";
            }
            
            cout << playerName << ": " << playerHand[0].toString() << " " << playerHand[1].toString() 
                      << " - " << formatHandResult(playerRes) << "\n";

            if (playerRes > bestOpponent) {
                currentStack += bet * 2;
                hh.result = "WIN";
                hh.winningReason = playerName + " - " + formatHandResult(playerRes);
                cout << "ВЫ ВЫИГРАЛИ! Текущий стек: " << currentStack << "\n";
            } else {
                hh.result = "LOSE";
                int winnerIdx = 0;
                for(int i=0; i<oppCount; ++i) if (oppResults[i] > oppResults[winnerIdx]) winnerIdx = i;
                hh.winningReason = "Соперник " + to_string(winnerIdx+1) + " - " + formatHandResult(oppResults[winnerIdx]);
                cout << "ВЫ ПРОИГРАЛИ. Победил Соперник " << winnerIdx + 1 
                          << " с комбинацией: " << formatHandResult(oppResults[winnerIdx]) 
                          << ". Текущий стек: " << currentStack << "\n";
            }
            hh.action = "Поставил " + to_string(bet);
        } else {
            cout << "\nВы сбросили карты. Полная доска: ";
            for (const auto& c : board) cout << c.toString() << " ";
            cout << "\n";

            HandResult playerRes = HandEvaluator::evaluate(playerHand, board);
            HandResult bestOpponent = {HandRank::HIGH_CARD, {}, "", "", {}};
            vector<HandResult> oppResults;
            
            for (int i = 0; i < oppCount; ++i) {
                HandResult oppRes = HandEvaluator::evaluate(oppHands[i], board);
                oppResults.push_back(oppRes);
                if (oppRes > bestOpponent) bestOpponent = oppRes;
                cout << "Соперник " << i+1 << ": " << oppHands[i][0].toString() << " " << oppHands[i][1].toString() 
                          << " - " << formatHandResult(oppRes) << "\n";
            }
            cout << playerName << ": " << playerHand[0].toString() << " " << playerHand[1].toString() 
                      << " - " << formatHandResult(playerRes) << "\n";

            if (playerRes > bestOpponent) {
                hh.result = "WIN";
                hh.winningReason = playerName + " - " + formatHandResult(playerRes) + " (Сброс, но вы бы выиграли)";
                cout << "ВЫ БЫ ВЫИГРАЛИ. Текущий стек: " << currentStack << "\n";
            } else {
                hh.result = "LOSE";
                int winnerIdx = 0;
                for(int i=0; i<oppCount; ++i) if (oppResults[i] > oppResults[winnerIdx]) winnerIdx = i;
                hh.winningReason = "Соперник " + to_string(winnerIdx+1) + " - " + formatHandResult(oppResults[winnerIdx]) + " (Сброс)";
                cout << "ВЫ БЫ ПРОИГРАЛИ. Победил бы Соперник " << winnerIdx + 1 
                          << " с комбинацией: " << formatHandResult(oppResults[winnerIdx]) 
                          << ". Текущий стек: " << currentStack << "\n";
            }
            hh.action = "Сбросил";
        }

        hh.stackAfter = currentStack;
        repo_.saveHand(gameId, hh);
        handNum++;

        if (currentStack <= 0) {
            cout << "Вы проиграли все фишки. Игра окончена.\n";
            repo_.finishGame(gameId, 0, "LOSE");
            return;
        }
        if (currentStack >= targetWinStack) {
            cout << "Вы утроили стек и выиграли игру!\n";
            repo_.finishGame(gameId, currentStack, "WIN");
            return;
        }
    }
}

void PokerService::viewStats() {
    auto players = repo_.getAllPlayers();
    if (players.empty()) {
        cout << "Нет зарегистрированных игроков.\n";
        return;
    }

    ConsoleUI::printPlayersList(players);
    int pChoice = -1;
    while (pChoice < 1 || pChoice > (int)players.size()) {
        cout << "Выберите игрока (1-" << players.size() << "): ";
        if (!(cin >> pChoice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода.\n";
            continue;
        }
        if (pChoice < 1 || pChoice > (int)players.size()) {
            cout << "Ошибка: неверный номер игрока.\n";
        }
    }

    string selectedPlayer = players[pChoice - 1];
    repo_.printPlayerGames(selectedPlayer);

    int gChoice = -1;
    while (true) {
        cout << "\nВыберите игру для просмотра истории раздач (1-N или 0 для выхода): ";
        if (!(cin >> gChoice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода.\n";
            continue;
        }
        if (gChoice == 0) return;
        if (gChoice > 0) {
            repo_.printHandHistory(selectedPlayer, gChoice);
            break;
        }
    }
}