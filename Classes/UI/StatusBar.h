#pragma once

#include "cocos2d.h"

class StatusBar : public cocos2d::Node {
public:
    static StatusBar* create();

    void updateStepCount(int count);
    void updateUndoCount(int count);
    void updateSpareCount(int count);
    void updateAll(int stepCount, int undoCount, int spareCount);

private:
    bool init();
    void setupBackground();

    cocos2d::Label* _stepLabel;
    cocos2d::Label* _undoLabel;
    cocos2d::Label* _spareLabel;
};
