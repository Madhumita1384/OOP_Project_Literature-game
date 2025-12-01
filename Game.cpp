#include "Game.h"
#include <iostream>
#include <limits>
#include <random>
#include <ctime>

Game::Game(int numPlayers_, const std::vector<PlayerType> &types_)
    : currentTurn(0), numPlayers(numPlayers_), types(types_) {

    if (numPlayers < 2) numPlayers = 2;
    if (numPlayers > 6) numPlayers = 6;

    // create players
    for (int i = 1; i <= numPlayers; ++i) {
        players.emplace_back("Player " + std::to_string(i));
    }

    // set default types if not provided
    if (types.size() != static_cast<size_t>(numPlayers)) {
        types.clear();
        // make player 1 human, rest AI by default
        for (int i = 0; i < numPlayers; ++i)
            types.push_back(i == 0 ? PlayerType::HUMAN : PlayerType::AI);
    }

    // teams: if exactly 6 players, enable teams of 3: (0,2,4) vs (1,3,5)
    teamsEnabled = (numPlayers == 6);
    teamOfPlayer.assign(numPlayers, 0);
    if (teamsEnabled) {
        for (int i = 0; i < numPlayers; ++i) teamOfPlayer[i] = i % 2; // team 0 & 1
    } else {
        for (int i = 0; i < numPlayers; ++i) teamOfPlayer[i] = i; // each alone
    }

    deck.shuffle();
    dealCards();
    currentTurn = 0;
}

void Game::dealCards() {
    const int cardsPerPlayer = (numPlayers <= 4) ? 7 : 5; // fewer cards when more players
    for (int r = 0; r < cardsPerPlayer; ++r) {
        for (auto &p : players) {
            if (!deck.empty()) p.addCard(deck.draw());
        }
    }
}

static int randomInt(int a, int b) {
    static std::default_random_engine eng(static_cast<unsigned>(time(nullptr)));
    std::uniform_int_distribution<int> dist(a, b);
    return dist(eng);
}

void Game::transferCards(int fromIdx, int toIdx, Rank rank) {
    auto cards = players[fromIdx].removeRank(rank);
    for (auto &c : cards) players[toIdx].addCard(c);
}

void Game::takeTurn(int playerIndex) {
    Player &p = players[playerIndex];
    std::cout << "\n----- " << p.getName() << "'s TURN -----\n";
    if (types[playerIndex] == PlayerType::HUMAN) {
        std::cout << "Your hand: ";
        p.showHand();
    } else {
        std::cout << p.getName() << " (AI) is thinking...\n";
    }
    std::cout << "Deck size: " << deck.size() << "\n";

    // choose target
    int target = -1;
    if (types[playerIndex] == PlayerType::HUMAN) {
        while (true) {
            std::cout << "Choose player to ask (1-" << numPlayers << ", cannot pick yourself): ";
            if (!(std::cin >> target)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Try again.\n";
                continue;
            }
            if (target < 1 || target > numPlayers || target - 1 == playerIndex) {
                std::cout << "Invalid choice. Try again.\n";
                continue;
            }
            target -= 1;
            break;
        }
    } else {
        // AI picks a random other player
        do { target = randomInt(0, numPlayers - 1); } while (target == playerIndex);
        std::cout << p.getName() << " chooses to ask " << players[target].getName() << ".\n";
    }

    // choose rank
    Rank askedRank = TWO;
    if (types[playerIndex] == PlayerType::HUMAN) {
        int rankNum = 0;
        while (true) {
            std::cout << "Ask for rank (2=2 ... 11=J 12=Q 13=K 14=A): ";
            if (!(std::cin >> rankNum)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Try again.\n";
                continue;
            }
            if (rankNum < 2 || rankNum > 14) {
                std::cout << "Rank out of range. Try again.\n";
                continue;
            }
            askedRank = static_cast<Rank>(rankNum);
            if (!p.hasRank(askedRank)) {
                std::cout << "You must hold at least one card of that rank to ask for it.\n";
                continue;
            }
            break;
        }
    } else {
        // AI picks a random rank from its hand
        std::vector<Rank> ranksInHand;
        for (int r = TWO; r <= ACE; ++r) {
            if (p.hasRank(static_cast<Rank>(r))) ranksInHand.push_back(static_cast<Rank>(r));
        }
        if (ranksInHand.empty()) {
            // AI has no cards -> draw
            if (!deck.empty()) {
                p.addCard(deck.draw());
                std::cout << p.getName() << " had no cards and drew one.\n";
            } else {
                std::cout << p.getName() << " had no cards and deck empty.\n";
            }
            return;
        } else {
            askedRank = ranksInHand[randomInt(0, static_cast<int>(ranksInHand.size()) - 1)];
            std::cout << p.getName() << " asks for rank " << static_cast<int>(askedRank) << ".\n";
        }
    }

    // Check other player
    if (players[target].hasRank(askedRank)) {
        std::cout << players[target].getName() << " has the rank. Transferring cards...\n";
        transferCards(target, playerIndex, askedRank);

        if (p.checkBook(askedRank)) {
            std::cout << p.getName() << " completed a BOOK of rank " << static_cast<int>(askedRank) << "!\n";
            p.increaseScore();
        }
        // In many Fish variants, if successful you get another turn. We'll give same-turn advantage:
        std::cout << p.getName() << " gets another turn for successful ask.\n";
        takeTurn(playerIndex); // give another turn (be cautious with recursion depth; hands/deck limit recursion)
    } else {
        std::cout << "No cards — Go Fish! Drawing...\n";
        if (!deck.empty()) {
            p.addCard(deck.draw());
        } else {
            std::cout << "Deck empty.\n";
        }
    }
}

bool Game::allBooksCompleted() const {
    if (!deck.empty()) return false;
    for (const auto &p : players) if (p.handSize() > 0) return false;
    return true;
}

int Game::getTeamScore(int team) const {
    int total = 0;
    for (int i = 0; i < numPlayers; ++i) {
        if (teamOfPlayer[i] == team) total += players[i].getScore();
    }
    return total;
}

void Game::run() {
    std::cout << "Starting Advanced Canadian Fish variant with " << numPlayers << " players.\n";
    if (teamsEnabled) {
        std::cout << "Teams enabled: Team 0 = players (1,3,5), Team 1 = players (2,4,6)\n";
    }

    while (true) {
        takeTurn(currentTurn);
        currentTurn = (currentTurn + 1) % numPlayers;

        // end condition: deck empty and no player has cards
        if (allBooksCompleted()) {
            std::cout << "\nGame over — deck empty and hands empty.\n";
            if (teamsEnabled) {
                int team0 = getTeamScore(0);
                int team1 = getTeamScore(1);
                std::cout << "Team 0 score: " << team0 << "\n";
                std::cout << "Team 1 score: " << team1 << "\n";
                if (team0 > team1) std::cout << "Team 0 wins!\n";
                else if (team1 > team0) std::cout << "Team 1 wins!\n";
                else std::cout << "It's a tie!\n";
            } else {
                for (int i = 0; i < numPlayers; ++i) {
                    std::cout << players[i].getName() << " score: " << players[i].getScore() << "\n";
                }
            }
            break;
        }
    }
}