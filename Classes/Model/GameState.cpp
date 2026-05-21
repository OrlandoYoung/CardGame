#include "GameState.h"
#include <algorithm>
#include <random>
#include <ctime>

GameState::GameState()
    : _bottomCardIndex(-1)
    , _stepCount(0)
    , _undoCount(0)
{
}

void GameState::initDeck() {
    cards.clear();
    cards.reserve(CardData::TOTAL_CARDS);
    for (int s = 0; s < CardData::SUIT_COUNT; s++) {
        for (int r = 1; r <= CardData::RANK_COUNT; r++) {
            cards.emplace_back(r, static_cast<CardSuit>(s), false);
        }
    }
}

void GameState::shuffle(int seed) {
    if (seed < 0) seed = (int)std::time(nullptr);
    std::mt19937 rng(seed);
    std::shuffle(cards.begin(), cards.end(), rng);
}

void GameState::reset() {
    initDeck();
    shuffle();

    _bottomCardIndex = -1;
    _mainAreaIndices.clear();
    _spareDeckIndices.clear();
    _discardIndices.clear();
    _stepCount = 0;
    _undoCount = 0;

    for (auto& card : cards) {
        card.faceUp = false;
        card.zone = CardZone::NONE;
        card.mainAreaSlot = -1;
    }

    // Distribute cards: 11 to main area, 1 bottom, rest to spare
    int idx = 0;
    int totalCards = (int)cards.size();
    int mainCardCount = 16;

    // Main area: 16 cards
    for (int i = 0; i < mainCardCount && idx < totalCards; i++) {
        cards[idx].zone = CardZone::MAIN_AREA;
        cards[idx].faceUp = true;
        cards[idx].mainAreaSlot = i;
        _mainAreaIndices.push_back(idx);
        idx++;
    }

    // Bottom card: 1 card
    if (idx < totalCards) {
        cards[idx].zone = CardZone::BOTTOM_AREA;
        cards[idx].faceUp = true;
        _bottomCardIndex = idx;
        idx++;
    }

    // Remaining cards go to spare deck
    for (; idx < totalCards; idx++) {
        cards[idx].zone = CardZone::SPARE_DECK;
        _spareDeckIndices.push_back(idx);
    }
}

CardData& GameState::getCard(int index) {
    return cards[index];
}

const CardData& GameState::getCard(int index) const {
    return cards[index];
}

int GameState::popSpareCard() {
    if (_spareDeckIndices.empty()) return -1;
    int idx = _spareDeckIndices.back();
    _spareDeckIndices.pop_back();
    return idx;
}

void GameState::pushSpareCard(int cardIndex) {
    _spareDeckIndices.push_back(cardIndex);
}

bool GameState::removeSpareCard(int cardIndex) {
    auto it = std::find(_spareDeckIndices.begin(), _spareDeckIndices.end(), cardIndex);
    if (it != _spareDeckIndices.end()) {
        _spareDeckIndices.erase(it);
        return true;
    }
    return false;
}

void GameState::addToDiscard(int cardIndex) {
    _discardIndices.push_back(cardIndex);
    cards[cardIndex].zone = CardZone::DISCARD;
}

int GameState::popDiscard() {
    if (_discardIndices.empty()) return -1;
    int idx = _discardIndices.back();
    _discardIndices.pop_back();
    return idx;
}
