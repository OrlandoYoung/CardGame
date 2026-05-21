#include "LayoutManager.h"

USING_NS_CC;

LayoutManager& LayoutManager::getInstance() {
    static LayoutManager instance;
    return instance;
}

void LayoutManager::init(float screenW, float screenH) {
    _screenW = screenW;
    _screenH = screenH;
    _bottomH = 580.0f;
}

Vec2 LayoutManager::getMainCardPosition(int slotIndex) const {
    static const float slots[][2] = {
        { 200.0f, 1140.0f },
        { 400.0f, 1150.0f },
        { 600.0f, 1130.0f },
        { 800.0f, 1140.0f },
        { 280.0f, 1260.0f },
        { 480.0f, 1270.0f },
        { 680.0f, 1250.0f },
        { 880.0f, 1260.0f },
        { 200.0f, 1380.0f },
        { 400.0f, 1390.0f },
        { 600.0f, 1370.0f },
        { 800.0f, 1380.0f },
        { 280.0f, 1500.0f },
        { 480.0f, 1510.0f },
        { 680.0f, 1490.0f },
        { 880.0f, 1500.0f },
    };
    if (slotIndex < 0 || slotIndex >= 16) return Vec2::ZERO;
    return Vec2(slots[slotIndex][0], slots[slotIndex][1]);
}

int LayoutManager::getMainCardZOrder(int slotIndex) const {
    static const int zOrders[] = {
        0, 0, 0, 0,
        100, 100, 100, 100,
        200, 200, 200, 200,
        300, 300, 300, 300,
    };
    if (slotIndex < 0 || slotIndex >= 16) return 0;
    return zOrders[slotIndex];
}

Vec2 LayoutManager::getBottomCardPosition() const {
    return Vec2(_screenW / 2, _bottomH / 2);
}

Vec2 LayoutManager::getSpareDeckPosition() const {
    return Vec2(200, _bottomH / 2);
}

Vec2 LayoutManager::getStatusBarPosition() const {
    return Vec2(_screenW / 2, _screenH - 40);
}

Vec2 LayoutManager::getUndoButtonPosition() const {
    return Vec2(_screenW - 200, _bottomH / 2 + 60);
}
