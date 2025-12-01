#include "Card.h"
#include <string>

// Constructor definition must match declaration in Card.h
Card::Card(Suit s, Rank r) : suit(s), rank(r) { }

Suit Card::getSuit() const { return suit; }
Rank Card::getRank() const { return rank; }

std::string Card::toString() const {
    std::string suitStr;
    if (suit == CLUBS) suitStr = "C";
    else if (suit == DIAMONDS) suitStr = "D";
    else if (suit == HEARTS) suitStr = "H";
    else suitStr = "S";

    std::string rankStr;
    switch (rank) {
        case TWO:   rankStr = "2";  break;
        case THREE: rankStr = "3";  break;
        case FOUR:  rankStr = "4";  break;
        case FIVE:  rankStr = "5";  break;
        case SIX:   rankStr = "6";  break;
        case SEVEN: rankStr = "7";  break;
        case EIGHT: rankStr = "8";  break;
        case NINE:  rankStr = "9";  break;
        case TEN:   rankStr = "10"; break;
        case JACK:  rankStr = "J";  break;
        case QUEEN: rankStr = "Q";  break;
        case KING:  rankStr = "K";  break;
        case ACE:   rankStr = "A";  break;
        default:    rankStr = "?";  break;
    }

    return rankStr + suitStr;
}
