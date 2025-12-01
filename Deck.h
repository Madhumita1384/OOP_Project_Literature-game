#ifndef DECK_H
#define DECK_H

#include <vector>
#include "Card.h"

class Deck {
private:
    std::vector<Card> cards;

public:
    Deck();
    void shuffle();
    Card draw();        // caller must check empty() before draw()
    bool empty() const;
    size_t size() const;
};

#endif
