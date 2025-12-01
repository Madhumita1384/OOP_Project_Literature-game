#include <iostream>
#include <vector>
#include "Game.h"

int main() {
    int n;
    std::cout << "Enter number of players (2-6, recommend 6 for team play): ";
    while (!(std::cin >> n) || n < 2 || n > 6) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid. Enter number of players (2-6): ";
    }

    std::vector<PlayerType> types;
    types.resize(n, PlayerType::AI);

    if (n >= 1) {
        // ask which players are human
        std::cout << "How many human players? (0-" << n << "): ";
        int humans = 0;
        while (!(std::cin >> humans) || humans < 0 || humans > n) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid. Enter number of human players (0-" << n << "): ";
        }
        for (int i = 0; i < humans; ++i) {
            std::cout << "Enter index of human player " << (i+1) << " (1-" << n << "): ";
            int idx;
            while (!(std::cin >> idx) || idx < 1 || idx > n) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid. Enter index (1-" << n << "): ";
            }
            types[idx - 1] = PlayerType::HUMAN;
        }
    }

    Game g(n, types);
    g.run();

    return 0;
}