#pragma once

#include "cocos2d.h"
#include "CardNode.h"
#include "../Model/GameState.h"
#include <vector>
#include <map>

class CardStackNode : public cocos2d::Node {
public:
    typedef CardNode::CardClickCallback CardClickCallback;

    static CardStackNode* create(GameState* gameState,
                                  float cardWidth, float cardHeight,
                                  const CardClickCallback& callback);

    void rebuildFromState();
    void rebuildMainArea();
    void rebuildBottomArea();
    void rebuildSpareDeck();

    CardNode* getCardNode(int cardIndex);
    void removeCardNode(int cardIndex);
    void updateCardNode(int cardIndex);
    void updateAllInteractable();

    void updateInfo(int stepCount, int spareCount);

    cocos2d::Vec2 getMainCardPosition(int slotIndex) const;
    cocos2d::Vec2 getBottomCardPosition() const;
    cocos2d::Vec2 getSpareDeckPosition() const;

    cocos2d::Node* getMainAreaPanel() const { return _mainPanel; }
    cocos2d::Node* getBottomAreaPanel() const { return _bottomPanel; }
    cocos2d::Node* getSpareDeckNode() const { return _spareDeckNode; }

private:
    bool init(GameState* gameState, float cardWidth, float cardHeight,
              const CardClickCallback& callback);

    void setupMainAreaPanel();
    void setupBottomAreaPanel();
    void setupSpareDeckArea();

    GameState* _gameState;
    CardClickCallback _clickCallback;
    float _cardWidth;
    float _cardHeight;
    std::map<int, CardNode*> _cardNodes;

    cocos2d::Node* _mainPanel;
    cocos2d::Node* _bottomPanel;
    cocos2d::Node* _spareDeckNode;

    cocos2d::Label* _stepLabel;
    cocos2d::Label* _spareLabel;
};
