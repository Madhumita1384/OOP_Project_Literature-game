#include "Deck.h"
#include <algorithm>
#include <random>
#include <ctime>

Deck::Deck() {
    cards.reserve(52);
    for (int s = 0; s < 4; ++s) {
        for (int r = TWO; r <= ACE; ++r) {
            cards.emplace_back(static_cast<Suit>(s), static_cast<Rank>(r));
        }
    }
}

void Deck::shuffle() {
    std::default_random_engine eng(static_cast<unsigned>(time(nullptr)));
    std::shuffle(cards.begin(), cards.end(), eng);
}

Card Deck::draw() {
    Card c = cards.back();
    cards.pop_back();
    return c;
}

bool Deck::empty() const { return cards.empty(); }

size_t Deck::size() const { return cards.size(); }
