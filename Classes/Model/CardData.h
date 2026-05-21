#pragma once

#include <string>
#include "cocos2d.h"

enum class CardSuit {
    CLUB = 0,
    DIAMOND = 1,
    HEART = 2,
    SPADE = 3
};

enum class CardColor {
    BLACK,
    RED
};

enum class CardZone {
    MAIN_AREA,
    BOTTOM_AREA,
    SPARE_DECK,
    DISCARD,
    NONE
};

struct CardData {
    int rank;           // 1=A, 2-10, 11=J, 12=Q, 13=K
    CardSuit suit;
    bool faceUp;
    CardZone zone;
    int mainAreaSlot;   // position slot index in main area, -1 if not in main area

    CardData()
        : rank(0), suit(CardSuit::CLUB), faceUp(false)
        , zone(CardZone::NONE), mainAreaSlot(-1) {}

    CardData(int r, CardSuit s, bool up = false)
        : rank(r), suit(s), faceUp(up)
        , zone(CardZone::NONE), mainAreaSlot(-1) {}

    CardColor getColor() const;
    std::string getRankString() const;
    std::string getSuitString() const;
    std::string getNumberImageName(bool big) const;
    std::string getSuitImageName() const;
    int getPointValue() const;

    static CardSuit suitFromIndex(int idx);
    static const int RANK_COUNT = 13;
    static const int SUIT_COUNT = 4;
    static const int TOTAL_CARDS = 52;
};
