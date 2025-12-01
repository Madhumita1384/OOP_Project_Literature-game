#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <string>
#include "Card.h"

class Player {
private:
    std::string name;
    std::vector<Card> hand;
    int score;

public:
    Player(std::string n = "Player");

    void addCard(const Card &c);
    bool hasRank(Rank r) const;
    std::vector<Card> removeRank(Rank r);
    bool checkBook(Rank r);

    void increaseScore();
    int getScore() const;

    const std::string &getName() const;
    void showHand() const;
    size_t handSize() const;
};

#endif
