#pragma once

#include "cocos2d.h"
#include "../Model/CardData.h"

class AnimationHelper {
public:
    // Flip card animation: scaleX to 0, swap face, scaleX back
    static cocos2d::FiniteTimeAction* createFlipAction(cocos2d::Node* cardNode,
        const std::function<void()>& onMidpoint);

    // Match success: scale up -> move to target -> fade out + shrink
    static cocos2d::Sequence* createMatchSuccessAction(cocos2d::Node* cardNode,
        const cocos2d::Vec2& targetPos);

    // Replace bottom: old card slides out, new card slides in
    static cocos2d::MoveBy* createReplaceOutAction(cocos2d::Node* oldCard);
    static cocos2d::MoveTo* createReplaceInAction(cocos2d::Node* newCard,
        const cocos2d::Vec2& targetPos);

    // Click feedback: quick scale bounce
    static cocos2d::Sequence* createClickFeedbackAction(cocos2d::Node* cardNode);

    // Button press feedback
    static cocos2d::Sequence* createButtonPressAction(cocos2d::Node* button);

    // Highlight enable/disable
    static void applyHighlight(cocos2d::Node* node, bool enabled);
    static void applyDisabledOverlay(cocos2d::Node* node, bool disabled);
};
