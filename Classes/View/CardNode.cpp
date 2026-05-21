#include "CardNode.h"
#include "AnimationHelper.h"

USING_NS_CC;

CardNode* CardNode::create(const CardData& data, int cardIndex,
                            float cardWidth, float cardHeight,
                            const CardClickCallback& callback)
{
    auto node = new (std::nothrow) CardNode();
    if (node && node->init(data, cardIndex, cardWidth, cardHeight, callback)) {
        node->autorelease();
        return node;
    }
    CC_SAFE_DELETE(node);
    return nullptr;
}

bool CardNode::init(const CardData& data, int cardIndex,
                    float cardWidth, float cardHeight,
                    const CardClickCallback& callback)
{
    if (!Node::init()) return false;

    _cardData = data;
    _cardIndex = cardIndex;
    _clickCallback = callback;
    _interactable = true;
    _cardWidth = cardWidth;
    _cardHeight = cardHeight;
    _originalPos = Vec2::ZERO;

    setContentSize(Size(cardWidth + 12, cardHeight + 14));
    setAnchorPoint(Vec2(0.5f, 0.5f));

    float w = cardWidth;
    float h = cardHeight;
    float cornerR = 12.0f;
    float shadowOffX = 4.0f;
    float shadowOffY = -6.0f;

    // Shadow
    _shadowDraw = DrawNode::create();
    _shadowDraw->setContentSize(Size(w + 12, h + 14));
    _shadowDraw->drawSolidRect(Vec2(shadowOffX + cornerR, shadowOffY),
                               Vec2(shadowOffX + w - cornerR, shadowOffY + h),
                               Color4F(0, 0, 0, 0.25f));
    _shadowDraw->drawSolidRect(Vec2(shadowOffX, shadowOffY + cornerR),
                               Vec2(shadowOffX + w, shadowOffY + h - cornerR),
                               Color4F(0, 0, 0, 0.25f));
    _shadowDraw->drawSolidCircle(Vec2(shadowOffX + cornerR, shadowOffY + cornerR),
                                 cornerR, 0, 16, 1.0f, 1.0f, Color4F(0, 0, 0, 0.25f));
    _shadowDraw->drawSolidCircle(Vec2(shadowOffX + w - cornerR, shadowOffY + cornerR),
                                 cornerR, 0, 16, 1.0f, 1.0f, Color4F(0, 0, 0, 0.25f));
    _shadowDraw->drawSolidCircle(Vec2(shadowOffX + cornerR, shadowOffY + h - cornerR),
                                 cornerR, 0, 16, 1.0f, 1.0f, Color4F(0, 0, 0, 0.25f));
    _shadowDraw->drawSolidCircle(Vec2(shadowOffX + w - cornerR, shadowOffY + h - cornerR),
                                 cornerR, 0, 16, 1.0f, 1.0f, Color4F(0, 0, 0, 0.25f));
    addChild(_shadowDraw, -10);

    // Background: card_general.png as card face background
    _bgSprite = Sprite::create("card_general.png");
    if (_bgSprite) {
        float bgScaleX = w / _bgSprite->getContentSize().width;
        float bgScaleY = h / _bgSprite->getContentSize().height;
        _bgSprite->setScale(bgScaleX, bgScaleY);
        _bgSprite->setPosition(Vec2(w / 2, h / 2));
        addChild(_bgSprite, 0);
    }

    // Face content container (numbers + suit on top of background)
    _faceContainer = Node::create();
    _faceContainer->setContentSize(Size(w, h));
    addChild(_faceContainer, 1);

    // Disabled overlay
    _disabledOverlay = LayerColor::create(Color4B(0, 0, 0, 90), w, h);
    _disabledOverlay->setVisible(false);
    addChild(_disabledOverlay, 2);

    updateAppearance();

    // Touch listener
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* touch, Event* event) -> bool {
        if (!_interactable) return false;
        Vec2 localPos = convertTouchToNodeSpace(touch);
        Rect bounds(0, 0, _cardWidth, _cardHeight);
        return bounds.containsPoint(localPos);
    };
    listener->onTouchEnded = [this](Touch* touch, Event* event) {
        if (!_interactable) return;
        Vec2 localPos = convertTouchToNodeSpace(touch);
        Rect bounds(0, 0, _cardWidth, _cardHeight);
        if (bounds.containsPoint(localPos)) {
            onCardTouched();
        }
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}

void CardNode::setCardData(const CardData& data) {
    _cardData = data;
    updateAppearance();
}

void CardNode::setInteractable(bool interactable) {
    _interactable = interactable;
}

void CardNode::setDisabled(bool disabled) {
    _disabledOverlay->setVisible(disabled);
    if (disabled) {
        _interactable = false;
    }
}

void CardNode::updateAppearance() {
    _faceContainer->removeAllChildren();

    float w = _cardWidth;
    float h = _cardHeight;
    std::string colorStr = (_cardData.getColor() == CardColor::RED) ? "red" : "black";
    std::string rankStr = _cardData.getRankString();

    // Center: large rank number — scale to fit within card
    std::string bigNumPath = "number/big_" + colorStr + "_" + rankStr + ".png";
    auto centerNum = Sprite::create(bigNumPath);
    if (centerNum) {
        centerNum->setPosition(Vec2(w / 2, h / 2));
        Size numSize = centerNum->getContentSize();
        float scaleX = (w * 0.65f) / numSize.width;
        float scaleY = (h * 0.55f) / numSize.height;
        centerNum->setScale(std::min(scaleX, scaleY));
        _faceContainer->addChild(centerNum);
    }

    // Top-left: small rank number
    std::string smallNumPath = "number/small_" + colorStr + "_" + rankStr + ".png";
    auto tlNum = Sprite::create(smallNumPath);
    if (tlNum) {
        tlNum->setAnchorPoint(Vec2(0, 1));
        tlNum->setPosition(Vec2(12, h - 8));
        tlNum->setScale(0.85f);
        _faceContainer->addChild(tlNum);
    }

    // Top-right: suit icon
    std::string suitPath = "suits/" + _cardData.getSuitString() + ".png";
    auto trSuit = Sprite::create(suitPath);
    if (trSuit) {
        trSuit->setAnchorPoint(Vec2(1, 1));
        trSuit->setPosition(Vec2(w - 12, h - 12));
        trSuit->setScale(0.85f);
        _faceContainer->addChild(trSuit);
    }
}

void CardNode::onCardTouched() {
    runAction(AnimationHelper::createClickFeedbackAction(this));
    if (_clickCallback) {
        _clickCallback(_cardIndex, _cardData.mainAreaSlot, 0);
    }
}
