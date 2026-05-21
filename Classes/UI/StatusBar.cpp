#include "StatusBar.h"

USING_NS_CC;

StatusBar* StatusBar::create() {
    auto node = new (std::nothrow) StatusBar();
    if (node && node->init()) {
        node->autorelease();
        return node;
    }
    CC_SAFE_DELETE(node);
    return nullptr;
}

bool StatusBar::init() {
    if (!Node::init()) return false;

    setContentSize(Size(1040, 60));
    setAnchorPoint(Vec2(0.5f, 0.5f));

    setupBackground();

    float y = 30;
    float thirdW = 1040.0f / 3;

    _stepLabel = Label::createWithSystemFont("步数: 0", "Arial", 28);
    _stepLabel->setPosition(Vec2(thirdW * 0.5f, y));
    _stepLabel->setTextColor(Color4B(220, 220, 200, 255));
    addChild(_stepLabel);

    _undoLabel = Label::createWithSystemFont("回退: 0", "Arial", 28);
    _undoLabel->setPosition(Vec2(thirdW * 1.5f, y));
    _undoLabel->setTextColor(Color4B(220, 220, 200, 255));
    addChild(_undoLabel);

    _spareLabel = Label::createWithSystemFont("备用: 0", "Arial", 28);
    _spareLabel->setPosition(Vec2(thirdW * 2.5f, y));
    _spareLabel->setTextColor(Color4B(220, 220, 200, 255));
    addChild(_spareLabel);

    return true;
}

void StatusBar::setupBackground() {
    auto bg = LayerColor::create(Color4B(15, 40, 25, 180), 1040, 60);
    bg->setPosition(Vec2(0, 0));
    bg->ignoreAnchorPointForPosition(false);
    bg->setAnchorPoint(Vec2(0, 0));
    addChild(bg, -1);
}

void StatusBar::updateStepCount(int count) {
    if (_stepLabel) {
        _stepLabel->setString("步数: " + std::to_string(count));
    }
}

void StatusBar::updateUndoCount(int count) {
    if (_undoLabel) {
        _undoLabel->setString("回退: " + std::to_string(count));
    }
}

void StatusBar::updateSpareCount(int count) {
    if (_spareLabel) {
        _spareLabel->setString("备用: " + std::to_string(count));
    }
}

void StatusBar::updateAll(int stepCount, int undoCount, int spareCount) {
    updateStepCount(stepCount);
    updateUndoCount(undoCount);
    updateSpareCount(spareCount);
}
