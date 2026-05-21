#pragma once

#include "../Model/CardData.h"

class MatchChecker {
public:
    static bool canMatch(const CardData& cardA, const CardData& cardB) {
        int vA = cardA.getPointValue();
        int vB = cardB.getPointValue();
        int diff = std::abs(vA - vB);
        return diff == 1 || (vA == 1 && vB == 13) || (vA == 13 && vB == 1);
    }

    static bool canMatch(int valueA, int valueB) {
        int diff = std::abs(valueA - valueB);
        return diff == 1 || (valueA == 1 && valueB == 13) || (valueA == 13 && valueB == 1);
    }

    static int getPointDiff(const CardData& cardA, const CardData& cardB) {
        int vA = cardA.getPointValue();
        int vB = cardB.getPointValue();
        int diff = std::abs(vA - vB);
        if (vA == 1 && vB == 13) return 1;
        if (vA == 13 && vB == 1) return 1;
        return diff;
    }
};
