#pragma once

#include <vector>
#include "CardData.h"

class GameState {
public:
    GameState();

    void initDeck();
    void shuffle(int seed = -1);
    void reset();

    CardData& getCard(int index);
    const CardData& getCard(int index) const;

    int getBottomCardIndex() const { return _bottomCardIndex; }
    void setBottomCardIndex(int idx) { _bottomCardIndex = idx; }

    int getSpareDeckRemaining() const { return (int)_spareDeckIndices.size(); }
    int popSpareCard();
    void pushSpareCard(int cardIndex);
    bool removeSpareCard(int cardIndex);
    bool hasSpareCards() const { return !_spareDeckIndices.empty(); }

    int getMainAreaCardCount() const { return (int)_mainAreaIndices.size(); }
    const std::vector<int>& getMainAreaIndices() const { return _mainAreaIndices; }
    const std::vector<int>& getSpareDeckIndices() const { return _spareDeckIndices; }

    int getDiscardCount() const { return (int)_discardIndices.size(); }
    void addToDiscard(int cardIndex);
    int popDiscard();

    int getStepCount() const { return _stepCount; }
    void incrementStep() { _stepCount++; }
    void decrementStep() { if (_stepCount > 0) _stepCount--; }

    int getUndoCount() const { return _undoCount; }
    void incrementUndo() { _undoCount++; }
    void decrementUndo() { if (_undoCount > 0) _undoCount--; }

    std::vector<CardData> cards;

private:
    int _bottomCardIndex;
    std::vector<int> _mainAreaIndices;
    std::vector<int> _spareDeckIndices;
    std::vector<int> _discardIndices;

    int _stepCount;
    int _undoCount;
};
