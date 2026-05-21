#pragma once

#include "cocos2d.h"
#include "Model/GameState.h"
#include "View/CardStackNode.h"
#include "Controller/GameController.h"
#include "UI/LayoutManager.h"
#include "View/ButtonNode.h"

class MainScene : public cocos2d::Layer {
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;

    CREATE_FUNC(MainScene);

private:
    void createBackground();
    void createCardStacks();
    void createButtons();
    void onCardClick(int cardIndex, int row, int col);
    void onUndoClick();
    void onResetClick();
    void updateUI();

    GameState _gameState;
    GameController _gameController;
    CardStackNode* _cardStackNode;
    cocos2d::Label* _undoInfoLabel;
};
