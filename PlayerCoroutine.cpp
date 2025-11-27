#include "PlayerCoroutine.h"
#include <vector>

PlayerCoroutine::PlayerCoroutine(const std::string& n, unsigned seed)
    : name(n), rng(seed) {
}

ActionType PlayerCoroutine::chooseAction(int x1, int x2)
{
    std::vector<ActionType> all = {
        ActionType::AddOne,
        ActionType::DoubleValue,
        ActionType::DivideByThree
    };

    std::vector<ActionType> allowed;

    for (auto a : all) {
        if (hasLastAction && a == lastAction)
            continue;

        if (a == ActionType::DivideByThree &&
            x1 % 3 != 0 && x2 % 3 != 0)
            continue;

        allowed.push_back(a);
    }

    if (allowed.empty())
        allowed.push_back(ActionType::AddOne);

    std::uniform_int_distribution<size_t> d(0, allowed.size() - 1);
    return allowed[d(rng)];
}

int* PlayerCoroutine::chooseTarget(int& x1, int& x2, ActionType act, int& which)
{
    if (act == ActionType::DivideByThree) {
        if (x1 % 3 == 0 && x2 % 3 != 0) {
            which = 0;
            return &x1;
        }
        if (x2 % 3 == 0 && x1 % 3 != 0) {
            which = 1;
            return &x2;
        }

        std::uniform_int_distribution<int> d(0, 1);
        which = d(rng);
        return (which == 0) ? &x1 : &x2;
    }

    std::uniform_int_distribution<int> d(0, 1);
    which = d(rng);
    return (which == 0) ? &x1 : &x2;
}

Coroutine PlayerCoroutine::start(int& x1, int& x2,
    int targetSum,
    std::ostream& log)
{
    while (true) {
        int beforeX1 = x1;
        int beforeX2 = x2;

        ActionType act = chooseAction(x1, x2);

        int which = 0;
        int* target = chooseTarget(x1, x2, act, which);

        std::string actStr;
        switch (act) {
        case ActionType::AddOne:
            *target += 1;
            actStr = "add 1";
            break;
        case ActionType::DoubleValue:
            *target *= 2;
            actStr = "multiply by 2";
            break;
        case ActionType::DivideByThree:
            *target /= 3;
            actStr = "divide by 3";
            break;
        }

        hasLastAction = true;
        lastAction = act;

        log << name << " move: "
            << actStr << " to x" << (which == 0 ? 1 : 2)
            << " (" << beforeX1 << "," << beforeX2
            << ") -> (" << x1 << "," << x2 << ")\n";

        int sum = x1 + x2;
        if (sum >= targetSum) {
            log << ">>> " << name << " WINS! Sum = " << sum
                << ", target = " << targetSum << "\n";
            co_return;
        }

        co_await std::suspend_always{};
    }
}
