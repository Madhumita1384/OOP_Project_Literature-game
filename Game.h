#ifndef GAME_H
#define GAME_H

#include <vector>
#include "Deck.h"
#include "Player.h"

enum class PlayerType { HUMAN, AI };

class Game {
private:
    Deck deck;
    std::vector<Player> players;
    std::vector<PlayerType> types;
    int currentTurn;
    int numPlayers;
    bool teamsEnabled;            // if true, teams of 3 when numPlayers==6
    std::vector<int> teamOfPlayer; // team index for each player

    void dealCards();
    void takeTurn(int playerIndex);
    void transferCards(int fromIdx, int toIdx, Rank rank);
    bool allBooksCompleted() const;
    int getTeamScore(int team) const;

public:
    Game(int numPlayers, const std::vector<PlayerType> &types);
    void run();
};

#endif
