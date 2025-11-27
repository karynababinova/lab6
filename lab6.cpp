#include <iostream>
#include <vector>
#include <random>
#include "PlayerCoroutine.h"

int main()
{
    int x1, x2;
    std::cout << "Enter two positive integers:\n";
    std::cout << "x1 = ";
    std::cin >> x1;
    std::cout << "x2 = ";
    std::cin >> x2;

    if (x1 <= 0 || x2 <= 0) {
        std::cerr << "Numbers must be positive. Exiting.\n";
        return 1;
    }

    int initialSum = x1 + x2;
    int targetSum = initialSum * 10;

    std::cout << "\nGame starts.\n";
    std::cout << "Initial numbers: (" << x1 << ", " << x2 << ")\n";
    std::cout << "Initial sum = " << initialSum
        << ", target sum = " << targetSum << "\n\n";

    std::random_device rd;

    PlayerCoroutine p1("Coroutine 1", rd());
    PlayerCoroutine p2("Coroutine 2", rd());
    PlayerCoroutine p3("Coroutine 3", rd());

    Coroutine c1 = p1.start(x1, x2, targetSum, std::cout);
    Coroutine c2 = p2.start(x1, x2, targetSum, std::cout);
    Coroutine c3 = p3.start(x1, x2, targetSum, std::cout);

    std::vector<PlayerCoroutine*> players = { &p1, &p2, &p3 };
    std::vector<Coroutine*> coros = { &c1, &c2, &c3 };

    bool finished = false;
    int turn = 0;
    const int MAX_TURNS = 1000;
    std::string winnerName;

    while (!finished && turn < MAX_TURNS) {
        std::cout << "---------------------------\n";
        std::cout << "Turn #" << (turn + 1) << "\n";

        int idx = turn % 3;
        Coroutine* cur = coros[idx];

        cur->resume();

        if (x1 + x2 >= targetSum) {
            finished = true;
            winnerName = players[idx]->Name();
            std::cout << "Game finished in " << (turn + 1)
                << " turns.\n";
            break;
        }

        ++turn;
    }

    if (!finished) {
        std::cout << "Turn limit (" << MAX_TURNS
            << ") reached. No winner.\n";
    }
    else {
        std::cout << "Winner: " << winnerName << "\n";
    }

    return 0;
}
