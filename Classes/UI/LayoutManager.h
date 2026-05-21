#pragma once

#include "cocos2d.h"

class LayoutManager {
public:
    static LayoutManager& getInstance();

    void init(float screenW, float screenH);

    // Screen dimensions
    float getScreenWidth() const { return _screenW; }
    float getScreenHeight() const { return _screenH; }

    // Card dimensions
    float getCardWidth() const { return _cardW; }
    float getCardHeight() const { return _cardH; }
    float getBottomCardWidth() const { return _cardW * 1.15f; }
    float getBottomCardHeight() const { return _cardH * 1.15f; }

    // Main area
    int getMainCardCount() const { return _mainCardCount; }
    cocos2d::Vec2 getMainCardPosition(int slotIndex) const;
    int getMainCardZOrder(int slotIndex) const;

    // Bottom area
    float getBottomAreaHeight() const { return _bottomH; }
    cocos2d::Vec2 getBottomCardPosition() const;
    cocos2d::Vec2 getSpareDeckPosition() const;

    // Status bar
    cocos2d::Vec2 getStatusBarPosition() const;
    float getStatusBarWidth() const { return 1040.0f; }
    float getStatusBarHeight() const { return 60.0f; }

    // Undo button
    cocos2d::Vec2 getUndoButtonPosition() const;
    float getUndoButtonWidth() const { return 160.0f; }
    float getUndoButtonHeight() const { return 56.0f; }

private:
    LayoutManager() {}
    LayoutManager(const LayoutManager&) = delete;
    LayoutManager& operator=(const LayoutManager&) = delete;

    float _screenW = 1080.0f;
    float _screenH = 2080.0f;
    float _cardW = 182.0f;
    float _cardH = 282.0f;

    int _mainCardCount = 16;
    float _bottomH = 580.0f;
};
