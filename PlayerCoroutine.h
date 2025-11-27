#pragma once
#include <string>
#include <random>
#include <ostream>
#include "CoroutineTypes.h"

enum class ActionType {
    AddOne,
    DoubleValue,
    DivideByThree
};

class PlayerCoroutine {
public:
    PlayerCoroutine(const std::string& name, unsigned seed);

    Coroutine start(int& x1, int& x2, int targetSum, std::ostream& log);

    std::string Name() const { return name; }

private:
    std::string name;
    std::mt19937 rng;
    bool hasLastAction = false;
    ActionType lastAction{};

    ActionType chooseAction(int x1, int x2);
    int* chooseTarget(int& x1, int& x2, ActionType act, int& which);
};
