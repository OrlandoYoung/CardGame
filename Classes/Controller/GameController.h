#pragma once

#include "cocos2d.h"
#include "../Model/GameState.h"
#include "../Model/OperationRecord.h"
#include "../View/CardStackNode.h"
#include "UndoManager.h"
#include <functional>

class GameController {
public:
    typedef std::function<void()> StateChangeCallback;

    GameController();
    ~GameController();

    void init(GameState* state, CardStackNode* stackNode);
    void resetGame();

    void onCardClicked(int cardIndex, int row, int col);
    void onUndoClicked();

    void setOnStateChanged(StateChangeCallback cb) { _onStateChanged = cb; }

    GameState* getGameState() { return _gameState; }
    UndoManager* getUndoManager() { return &_undoManager; }

    int getStepCount() const { return _stepCount; }
    int getUndoCount() const { return _undoCount; }
    int getUndoLimit() const { return _undoLimit; }
    int getUndoRemaining() const { return _undoLimit - _undoCount; }

private:
    void handleMainCardClick(int cardIndex, int slotIndex);
    void handleSpareCardClick(int cardIndex);

    void matchCard(int cardIndex, int slotIndex);
    void replaceBottomCard(int newCardIndex);

    void onMatchUndo(const OperationRecord& record);
    void onReplaceUndo(const OperationRecord& record);

    void notifyStateChanged();

    GameState* _gameState;
    CardStackNode* _cardStackNode;
    UndoManager _undoManager;
    StateChangeCallback _onStateChanged;

    int _stepCount;
    int _undoCount;
    int _undoLimit;
};
