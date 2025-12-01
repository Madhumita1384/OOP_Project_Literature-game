#include "Player.h"
#include <iostream>

Player::Player(std::string n) : name(std::move(n)), score(0) {}

void Player::addCard(const Card &c) {
    hand.push_back(c);
}

bool Player::hasRank(Rank r) const {
    for (const auto &c : hand)
        if (c.getRank() == r)
            return true;
    return false;
}

std::vector<Card> Player::removeRank(Rank r) {
    std::vector<Card> taken;
    std::vector<Card> remaining;
    taken.reserve(4);
    remaining.reserve(hand.size());

    for (const auto &c : hand) {
        if (c.getRank() == r) taken.push_back(c);
        else remaining.push_back(c);
    }
    hand = std::move(remaining);
    return taken;
}

bool Player::checkBook(Rank r) {
    int count = 0;
    for (const auto &c : hand)
        if (c.getRank() == r) ++count;
    return count == 4;
}

void Player::increaseScore() { ++score; }

int Player::getScore() const { return score; }

const std::string& Player::getName() const { return name; }

void Player::showHand() const {
    if (hand.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    for (const auto &c : hand) {
        std::cout << "[" << c.toString() << "] ";
    }
    std::cout << "\n";
}

size_t Player::handSize() const { return hand.size(); }
