#pragma once

#include "cocos2d.h"
#include "../Model/CardData.h"

class CardNode : public cocos2d::Node {
public:
    typedef std::function<void(int cardIndex, int row, int col)> CardClickCallback;

    static CardNode* create(const CardData& data, int cardIndex,
                            float cardWidth, float cardHeight,
                            const CardClickCallback& callback);

    void setCardData(const CardData& data);
    const CardData& getCardData() const { return _cardData; }
    int getCardIndex() const { return _cardIndex; }

    void setInteractable(bool interactable);
    bool isInteractable() const { return _interactable; }

    void setDisabled(bool disabled);

    void setOriginalPosition(const cocos2d::Vec2& pos) { _originalPos = pos; }
    cocos2d::Vec2 getOriginalPosition() const { return _originalPos; }

    void updateAppearance();

private:
    bool init(const CardData& data, int cardIndex,
              float cardWidth, float cardHeight,
              const CardClickCallback& callback);

    void onCardTouched();

    CardData _cardData;
    int _cardIndex;
    CardClickCallback _clickCallback;
    bool _interactable;
    cocos2d::Vec2 _originalPos;
    float _cardWidth;
    float _cardHeight;

    cocos2d::Sprite* _bgSprite;
    cocos2d::Node* _faceContainer;
    cocos2d::DrawNode* _shadowDraw;
    cocos2d::LayerColor* _disabledOverlay;
};
