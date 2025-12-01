#ifndef CARD_H
#define CARD_H

#include <string>

enum Suit { CLUBS, DIAMONDS, HEARTS, SPADES };
enum Rank {
    TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN,
    EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE
};

class Card {
private:
    Suit suit;
    Rank rank;

public:
    // Provide a default constructor signature too (optional defaults)
    Card(Suit s = CLUBS, Rank r = TWO);
    Suit getSuit() const;
    Rank getRank() const;
    std::string toString() const;
};

#endif // CARD_H
