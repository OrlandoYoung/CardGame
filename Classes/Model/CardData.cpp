#include "CardData.h"

CardColor CardData::getColor() const {
    if (suit == CardSuit::DIAMOND || suit == CardSuit::HEART)
        return CardColor::RED;
    return CardColor::BLACK;
}

std::string CardData::getRankString() const {
    switch (rank) {
        case 1:  return "A";
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        default: return std::to_string(rank);
    }
}

std::string CardData::getSuitString() const {
    switch (suit) {
        case CardSuit::CLUB:    return "club";
        case CardSuit::DIAMOND: return "diamond";
        case CardSuit::HEART:   return "heart";
        case CardSuit::SPADE:   return "spade";
    }
    return "club";
}

std::string CardData::getNumberImageName(bool big) const {
    std::string prefix;
    if (big)
        prefix = "number/big_";
    else
        prefix = "number/small_";

    std::string colorStr = (getColor() == CardColor::RED) ? "red" : "black";
    return prefix + colorStr + "_" + getRankString() + ".png";
}

std::string CardData::getSuitImageName() const {
    return "suits/" + getSuitString() + ".png";
}

int CardData::getPointValue() const {
    return rank;
}

CardSuit CardData::suitFromIndex(int idx) {
    return static_cast<CardSuit>(idx % 4);
}
