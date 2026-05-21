#include "ButtonNode.h"
#include "AnimationHelper.h"

USING_NS_CC;

ButtonNode* ButtonNode::create(const std::string& text, float width, float height,
                                const Color4B& bgColor, const Color4B& borderColor,
                                const ButtonCallback& callback)
{
    auto node = new (std::nothrow) ButtonNode();
    if (node && node->init(text, width, height, bgColor, borderColor, callback)) {
        node->autorelease();
        return node;
    }
    CC_SAFE_DELETE(node);
    return nullptr;
}

bool ButtonNode::init(const std::string& text, float width, float height,
                      const Color4B& bgColor, const Color4B& borderColor,
                      const ButtonCallback& callback)
{
    if (!Node::init()) return false;

    _width = width;
    _height = height;
    _enabled = true;
    _callback = callback;
    setContentSize(Size(width, height));

    // Background with rounded corners (approximated)
    _bgNode = DrawNode::create();
    _bgNode->setContentSize(Size(width, height));

    float r = 16.0f; // corner radius
    Vec2 origin(0, 0);
    Vec2 verts[4] = {
        Vec2(r, 0), Vec2(width - r, 0),
        Vec2(width - r, height), Vec2(r, height)
    };

    // Draw filled rounded rect using solid rect + circles approximation
    _bgNode->drawSolidRect(Vec2(r, 0), Vec2(width - r, height), Color4F(bgColor));
    _bgNode->drawSolidRect(Vec2(0, r), Vec2(width, height - r), Color4F(bgColor));
    _bgNode->drawSolidCircle(Vec2(r, r), r, 0, 16, 1.0f, 1.0f, Color4F(bgColor));
    _bgNode->drawSolidCircle(Vec2(width - r, r), r, 0, 16, 1.0f, 1.0f, Color4F(bgColor));
    _bgNode->drawSolidCircle(Vec2(r, height - r), r, 0, 16, 1.0f, 1.0f, Color4F(bgColor));
    _bgNode->drawSolidCircle(Vec2(width - r, height - r), r, 0, 16, 1.0f, 1.0f, Color4F(bgColor));

    // Border
    _bgNode->drawCircle(Vec2(r, r), r, 0, 16, false, Color4F(borderColor));
    _bgNode->drawCircle(Vec2(width - r, r), r, 0, 16, false, Color4F(borderColor));
    _bgNode->drawCircle(Vec2(r, height - r), r, 0, 16, false, Color4F(borderColor));
    _bgNode->drawCircle(Vec2(width - r, height - r), r, 0, 16, false, Color4F(borderColor));
    _bgNode->drawLine(Vec2(r, 0), Vec2(width - r, 0), Color4F(borderColor));
    _bgNode->drawLine(Vec2(r, height), Vec2(width - r, height), Color4F(borderColor));
    _bgNode->drawLine(Vec2(0, r), Vec2(0, height - r), Color4F(borderColor));
    _bgNode->drawLine(Vec2(width, r), Vec2(width, height - r), Color4F(borderColor));

    addChild(_bgNode);

    // Label
    _label = Label::createWithSystemFont(text, "Arial", 32);
    _label->setPosition(Vec2(width / 2, height / 2));
    _label->setTextColor(Color4B::WHITE);
    addChild(_label, 1);

    // Touch listener
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* touch, Event* event) -> bool {
        if (!_enabled) return false;
        Vec2 localPos = convertTouchToNodeSpace(touch);
        Rect bounds(0, 0, _width, _height);
        return bounds.containsPoint(localPos);
    };
    listener->onTouchEnded = [this](Touch* touch, Event* event) {
        if (!_enabled) return;
        Vec2 localPos = convertTouchToNodeSpace(touch);
        Rect bounds(0, 0, _width, _height);
        if (bounds.containsPoint(localPos)) {
            runAction(AnimationHelper::createButtonPressAction(this));
            if (_callback) _callback();
        }
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}

void ButtonNode::setEnabled(bool enabled) {
    _enabled = enabled;
    setOpacity(enabled ? 255 : 150);
}
