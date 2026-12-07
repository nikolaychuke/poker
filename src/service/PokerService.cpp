#include "PokerService.h"
#include "domain/HandEvaluator.h"
#include "cli/ConsoleUI.h"
#include <iostream>
#include <algorithm>
#include <set>
#include <limits>

PokerService::PokerService(GameRepository& repo) : repo_(repo), rng_(std::random_device{}()) {}

std::vector<Card> PokerService::createDeck() {
    std::vector<Card> deck;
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

void PokerService::shuffleDeck(std::vector<Card>& deck) {
    std::shuffle(deck.begin(), deck.end(), rng_);
}

std::string PokerService::getBoardString(const std::vector<Card>& board, int visibleCount) {
    std::string res = "";
    for (int i = 0; i < visibleCount && i < (int)board.size(); ++i) {
        res += board[i].toString() + " ";
    }
    return res;
}

std::string PokerService::getOpponentsString(const std::vector<std::vector<Card>>& hands) {
    std::string res = "";
    for (size_t i = 0; i < hands.size(); ++i) {
        res += std::to_string(i + 1) + ". " + hands[i][0].toString() + " " + hands[i][1].toString();
        if (i < hands.size() - 1) res += " | ";
    }
    return res;
}

static std::string formatHandResult(const HandResult& res) {
    std::string resultStr = res.name + ": ";
    for (const auto& c : res.bestCards) {
        resultStr += c.toString() + " ";
    }
    return resultStr;
}

void PokerService::playGame(const std::string& playerName, int mode, int initialStack, int oppCount) {
    int gameId = repo_.createGame(playerName, mode, initialStack, oppCount);
    int currentStack = initialStack;
    int targetWinStack = initialStack * 3;
    int handNum = 1;

    std::cout << "\nИгра началась! Ваш стек: " << currentStack << ". Цель: " << targetWinStack << "\n";

    while (currentStack > 0 && currentStack < targetWinStack) {
        std::cout << "\n--- РАЗДАЧА " << handNum << " ---\n";
        
        auto deck = createDeck();
        shuffleDeck(deck);

        std::set<std::string> uniqueCards;
        for (const auto& c : deck) {
            std::string cardStr = c.toString();
            if (uniqueCards.count(cardStr)) {
                std::cerr << "ОШИБКА: Дубликат карты в колоде: " << cardStr << "\n";
                return;
            }
            uniqueCards.insert(cardStr);
        }

        std::vector<Card> playerHand;
        playerHand.push_back(deck.back()); deck.pop_back();
        playerHand.push_back(deck.back()); deck.pop_back();

        std::vector<std::vector<Card>> oppHands(oppCount);
        for (int i = 0; i < oppCount; ++i) {
            oppHands[i].push_back(deck.back()); deck.pop_back();
            oppHands[i].push_back(deck.back()); deck.pop_back();
        }

        std::vector<Card> board;
        for (int i = 0; i < 5; ++i) {
            board.push_back(deck.back()); deck.pop_back();
        }

        int visibleBoard = (mode == 1) ? 0 : (mode == 2) ? 3 : 4;
        
        std::cout << "Ваши карты: " << playerHand[0].toString() << " " << playerHand[1].toString() << "\n";
        if (visibleBoard > 0) {
            std::cout << "На столе: ";
            for (int i = 0; i < visibleBoard; ++i) std::cout << board[i].toString() << " ";
            std::cout << "\n";
        }

        int choice = -1;
        while (choice != 0 && choice != 1 && choice != 2) {
            std::cout << "\n1. Поставить фишки\n2. Сбросить карты\n0. Выход\nВыбор: ";
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка ввода. Введите 0, 1 или 2.\n";
                continue;
            }
            if (choice == 0) {
                std::cout << "Вы вышли из игры.\n";
                repo_.finishGame(gameId, currentStack, "QUIT");
                return;
            }
            if (choice != 1 && choice != 2) {
                std::cout << "Ошибка: выберите 0, 1 или 2.\n";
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
                std::cout << "Введите сумму ставки (до " << currentStack << "): ";
                if (!(std::cin >> bet)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Ошибка ввода. Введите число.\n";
                    continue;
                }
                if (bet > currentStack) {
                    std::cout << "Ошибка: у вас только " << currentStack << " фишек. Введите меньшую сумму.\n";
                    continue;
                }
                if (bet <= 0) {
                    std::cout << "Ошибка: ставка должна быть больше 0.\n";
                    continue;
                }
                break;
            }
            currentStack -= bet;
            
            std::cout << "\nПолная доска: ";
            for (const auto& c : board) std::cout << c.toString() << " ";
            std::cout << "\n";
            
            HandResult playerRes = HandEvaluator::evaluate(playerHand, board);
            HandResult bestOpponent = {HandRank::HIGH_CARD, {}, "", "", {}};
            std::vector<HandResult> oppResults;
            
            for (int i = 0; i < oppCount; ++i) {
                HandResult oppRes = HandEvaluator::evaluate(oppHands[i], board);
                oppResults.push_back(oppRes);
                if (oppRes > bestOpponent) bestOpponent = oppRes;
                std::cout << "Соперник " << i+1 << ": " << oppHands[i][0].toString() << " " << oppHands[i][1].toString() 
                          << " - " << formatHandResult(oppRes) << "\n";
            }
            
            std::cout << playerName << ": " << playerHand[0].toString() << " " << playerHand[1].toString() 
                      << " - " << formatHandResult(playerRes) << "\n";

            if (playerRes > bestOpponent) {
                currentStack += bet * 2;
                hh.result = "WIN";
                hh.winningReason = playerName + " - " + formatHandResult(playerRes);
                std::cout << "ВЫ ВЫИГРАЛИ! Текущий стек: " << currentStack << "\n";
            } else {
                hh.result = "LOSE";
                int winnerIdx = 0;
                for(int i=0; i<oppCount; ++i) if (oppResults[i] > oppResults[winnerIdx]) winnerIdx = i;
                hh.winningReason = "Соперник " + std::to_string(winnerIdx+1) + " - " + formatHandResult(oppResults[winnerIdx]);
                std::cout << "ВЫ ПРОИГРАЛИ. Победил Соперник " << winnerIdx + 1 
                          << " с комбинацией: " << formatHandResult(oppResults[winnerIdx]) 
                          << ". Текущий стек: " << currentStack << "\n";
            }
            hh.action = "Поставил " + std::to_string(bet);
        } else {
            std::cout << "\nВы сбросили карты. Полная доска: ";
            for (const auto& c : board) std::cout << c.toString() << " ";
            std::cout << "\n";

            HandResult playerRes = HandEvaluator::evaluate(playerHand, board);
            HandResult bestOpponent = {HandRank::HIGH_CARD, {}, "", "", {}};
            std::vector<HandResult> oppResults;
            
            for (int i = 0; i < oppCount; ++i) {
                HandResult oppRes = HandEvaluator::evaluate(oppHands[i], board);
                oppResults.push_back(oppRes);
                if (oppRes > bestOpponent) bestOpponent = oppRes;
                std::cout << "Соперник " << i+1 << ": " << oppHands[i][0].toString() << " " << oppHands[i][1].toString() 
                          << " - " << formatHandResult(oppRes) << "\n";
            }
            std::cout << playerName << ": " << playerHand[0].toString() << " " << playerHand[1].toString() 
                      << " - " << formatHandResult(playerRes) << "\n";

            if (playerRes > bestOpponent) {
                hh.result = "WIN";
                hh.winningReason = playerName + " - " + formatHandResult(playerRes) + " (Сброс, но вы бы выиграли)";
                std::cout << "ВЫ БЫ ВЫИГРАЛИ. Текущий стек: " << currentStack << "\n";
            } else {
                hh.result = "LOSE";
                int winnerIdx = 0;
                for(int i=0; i<oppCount; ++i) if (oppResults[i] > oppResults[winnerIdx]) winnerIdx = i;
                hh.winningReason = "Соперник " + std::to_string(winnerIdx+1) + " - " + formatHandResult(oppResults[winnerIdx]) + " (Сброс)";
                std::cout << "ВЫ БЫ ПРОИГРАЛИ. Победил бы Соперник " << winnerIdx + 1 
                          << " с комбинацией: " << formatHandResult(oppResults[winnerIdx]) 
                          << ". Текущий стек: " << currentStack << "\n";
            }
            hh.action = "Сбросил";
        }

        hh.stackAfter = currentStack;
        repo_.saveHand(gameId, hh);
        handNum++;

        if (currentStack <= 0) {
            std::cout << "Вы проиграли все фишки. Игра окончена.\n";
            repo_.finishGame(gameId, 0, "LOSE");
            return;
        }
        if (currentStack >= targetWinStack) {
            std::cout << "Вы утроили стек и выиграли игру!\n";
            repo_.finishGame(gameId, currentStack, "WIN");
            return;
        }
    }
}

void PokerService::viewStats() {
    auto players = repo_.getAllPlayers();
    if (players.empty()) {
        std::cout << "Нет зарегистрированных игроков.\n";
        return;
    }

    ConsoleUI::printPlayersList(players);
    int pChoice = -1;
    while (pChoice < 1 || pChoice > (int)players.size()) {
        std::cout << "Выберите игрока (1-" << players.size() << "): ";
        if (!(std::cin >> pChoice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка ввода.\n";
            continue;
        }
        if (pChoice < 1 || pChoice > (int)players.size()) {
            std::cout << "Ошибка: неверный номер игрока.\n";
        }
    }

    std::string selectedPlayer = players[pChoice - 1];
    repo_.printPlayerGames(selectedPlayer);

    int gChoice = -1;
    while (true) {
        std::cout << "\nВыберите игру для просмотра истории раздач (1-N или 0 для выхода): ";
        if (!(std::cin >> gChoice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка ввода.\n";
            continue;
        }
        if (gChoice == 0) return;
        if (gChoice > 0) {
            repo_.printHandHistory(selectedPlayer, gChoice);
            break;
        }
    }
}