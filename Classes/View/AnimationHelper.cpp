#include "AnimationHelper.h"

USING_NS_CC;

cocos2d::FiniteTimeAction* AnimationHelper::createFlipAction(Node* cardNode,
    const std::function<void()>& onMidpoint)
{
    auto shrinkX = ScaleTo::create(0.12f, 0.0f, 1.0f);
    auto callback = CallFunc::create(onMidpoint);
    auto growX = ScaleTo::create(0.12f, 1.0f, 1.0f);
    return Sequence::create(shrinkX, callback, growX, nullptr);
}

Sequence* AnimationHelper::createMatchSuccessAction(Node* cardNode, const Vec2& targetPos)
{
    auto scaleUp = ScaleTo::create(0.1f, 1.15f);
    auto easeMove = EaseOut::create(MoveTo::create(0.35f, targetPos), 2.0f);
    auto rotate = RotateBy::create(0.15f, 8.0f);
    auto shrinkFade = Spawn::create(
        ScaleTo::create(0.25f, 0.1f),
        FadeTo::create(0.25f, 0),
        nullptr
    );
    return Sequence::create(scaleUp, easeMove, rotate, shrinkFade, nullptr);
}

MoveBy* AnimationHelper::createReplaceOutAction(Node* oldCard)
{
    return MoveBy::create(0.25f, Vec2(-80, -40));
}

MoveTo* AnimationHelper::createReplaceInAction(Node* newCard, const Vec2& targetPos)
{
    return MoveTo::create(0.3f, targetPos);
}

Sequence* AnimationHelper::createClickFeedbackAction(Node* cardNode)
{
    auto scaleUp = ScaleTo::create(0.08f, 1.08f);
    auto scaleDown = ScaleTo::create(0.08f, 1.0f);
    return Sequence::create(scaleUp, scaleDown, nullptr);
}

Sequence* AnimationHelper::createButtonPressAction(Node* button)
{
    auto scaleDown = ScaleTo::create(0.06f, 0.92f);
    auto scaleUp = ScaleTo::create(0.06f, 1.0f);
    return Sequence::create(scaleDown, scaleUp, nullptr);
}

void AnimationHelper::applyHighlight(Node* node, bool enabled)
{
    if (enabled) {
        node->setOpacity(255);
        node->setScale(1.0f);
        auto glow = node->getChildByTag(999);
        if (!glow) {
            auto bg = LayerColor::create(Color4B(255, 255, 200, 30));
            bg->setTag(999);
            bg->setContentSize(node->getContentSize());
            bg->setPosition(Vec2::ZERO);
        }
    } else {
        auto glow = node->getChildByTag(999);
        if (glow) glow->removeFromParent();
    }
}

void AnimationHelper::applyDisabledOverlay(Node* node, bool disabled)
{
    auto overlay = node->getChildByTag(998);
    if (disabled) {
        if (!overlay) {
            auto dark = LayerColor::create(Color4B(0, 0, 0, 80));
            dark->setTag(998);
            dark->setContentSize(node->getContentSize());
            dark->setPosition(Vec2::ZERO);
            node->addChild(dark);
        }
    } else {
        if (overlay) overlay->removeFromParent();
    }
}
