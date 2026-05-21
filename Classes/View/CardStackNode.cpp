#include "CardStackNode.h"
#include "../UI/LayoutManager.h"

USING_NS_CC;

CardStackNode* CardStackNode::create(GameState* gameState,
                                      float cardWidth, float cardHeight,
                                      const CardClickCallback& callback)
{
    auto node = new (std::nothrow) CardStackNode();
    if (node && node->init(gameState, cardWidth, cardHeight, callback)) {
        node->autorelease();
        return node;
    }
    CC_SAFE_DELETE(node);
    return nullptr;
}

bool CardStackNode::init(GameState* gameState, float cardWidth, float cardHeight,
                          const CardClickCallback& callback)
{
    if (!Node::init()) return false;

    _gameState = gameState;
    _clickCallback = callback;
    _cardWidth = cardWidth;
    _cardHeight = cardHeight;

    setContentSize(Size(1080, 2080));
    setAnchorPoint(Vec2(0.5f, 0.5f));
    setPosition(Vec2(540, 1040));

    setupMainAreaPanel();
    setupBottomAreaPanel();
    setupSpareDeckArea();

    return true;
}

void CardStackNode::setupMainAreaPanel() {
    _mainPanel = Node::create();
    addChild(_mainPanel, 0);
}

void CardStackNode::setupBottomAreaPanel() {
    _bottomPanel = Node::create();
    addChild(_bottomPanel, 1);
}

void CardStackNode::setupSpareDeckArea() {
    _spareDeckNode = Node::create();
    addChild(_spareDeckNode, 2);

    _stepLabel = Label::createWithSystemFont("步数: 0", "Arial", 32);
    _stepLabel->setPosition(Vec2(540, 490));
    _stepLabel->setTextColor(Color4B(220, 220, 200, 255));
    _bottomPanel->addChild(_stepLabel, 5);

    _spareLabel = Label::createWithSystemFont("备选: 0", "Arial", 32);
    _spareLabel->setPosition(Vec2(200, 435));
    _spareLabel->setTextColor(Color4B(220, 220, 200, 255));
    _bottomPanel->addChild(_spareLabel, 5);
}

Vec2 CardStackNode::getMainCardPosition(int slotIndex) const {
    return LayoutManager::getInstance().getMainCardPosition(slotIndex);
}

Vec2 CardStackNode::getBottomCardPosition() const {
    return Vec2(540, 290);
}

Vec2 CardStackNode::getSpareDeckPosition() const {
    return Vec2(200, 290);
}

void CardStackNode::rebuildFromState() {
    rebuildMainArea();
    rebuildBottomArea();
    rebuildSpareDeck();
}

void CardStackNode::rebuildMainArea() {
    auto it = _cardNodes.begin();
    while (it != _cardNodes.end()) {
        if (it->second->getCardData().zone == CardZone::MAIN_AREA ||
            it->second->getCardData().zone == CardZone::NONE) {
            it->second->removeFromParent();
            it = _cardNodes.erase(it);
        } else {
            ++it;
        }
    }

    auto& layout = LayoutManager::getInstance();

    for (int idx : _gameState->getMainAreaIndices()) {
        auto& cd = _gameState->getCard(idx);
        if (cd.zone != CardZone::MAIN_AREA) continue;

        Vec2 pos = layout.getMainCardPosition(cd.mainAreaSlot);
        int zOrder = layout.getMainCardZOrder(cd.mainAreaSlot);
        auto cardNode = CardNode::create(cd, idx, _cardWidth, _cardHeight, _clickCallback);
        cardNode->setPosition(pos);
        cardNode->setOriginalPosition(pos);
        _mainPanel->addChild(cardNode, zOrder);
        _cardNodes[idx] = cardNode;
    }

    updateAllInteractable();
}

void CardStackNode::rebuildBottomArea() {
    auto it = _cardNodes.begin();
    while (it != _cardNodes.end()) {
        if (it->second->getCardData().zone == CardZone::BOTTOM_AREA) {
            it->second->removeFromParent();
            it = _cardNodes.erase(it);
        } else {
            ++it;
        }
    }

    int bottomIdx = _gameState->getBottomCardIndex();
    if (bottomIdx >= 0) {
        auto& cd = _gameState->getCard(bottomIdx);
        Vec2 pos = getBottomCardPosition();

        float bigW = _cardWidth * 1.15f;
        float bigH = _cardHeight * 1.15f;

        auto cardNode = CardNode::create(cd, bottomIdx, bigW, bigH,
            [this](int idx, int r, int c) {
                if (_clickCallback) _clickCallback(-1, -1, -1);
            });
        cardNode->setPosition(pos);
        cardNode->setOriginalPosition(pos);

        _bottomPanel->addChild(cardNode, 10);
        _cardNodes[bottomIdx] = cardNode;
    }
}

void CardStackNode::rebuildSpareDeck() {
    auto pos = getSpareDeckPosition();
    _spareDeckNode->removeAllChildren();
    _spareDeckNode->setPosition(pos);

    auto it = _cardNodes.begin();
    while (it != _cardNodes.end()) {
        if (it->second->getCardData().zone == CardZone::SPARE_DECK) {
            it = _cardNodes.erase(it);
        } else {
            ++it;
        }
    }

    auto& spareIndices = _gameState->getSpareDeckIndices();
    int count = (int)spareIndices.size();
    if (count == 0) return;

    int showCount = count < 3 ? count : 3;
    float previewW = _cardWidth * 0.85f;
    float previewH = _cardHeight * 0.85f;

    for (int i = 0; i < showCount; i++) {
        int cardIdx = spareIndices[count - 1 - i];
        auto& cd = _gameState->getCard(cardIdx);

        cd.faceUp = true;

        auto previewNode = CardNode::create(cd, cardIdx, previewW, previewH,
            [this](int idx, int r, int c) {
                if (_clickCallback) _clickCallback(idx, -1, -1);
            });
        previewNode->setInteractable(true);

        float xOffset = i * (previewW * 0.3f);
        previewNode->setPosition(Vec2(xOffset, 0));
        _spareDeckNode->addChild(previewNode, i);
        _cardNodes[cardIdx] = previewNode;
    }
}

CardNode* CardStackNode::getCardNode(int cardIndex) {
    auto it = _cardNodes.find(cardIndex);
    return (it != _cardNodes.end()) ? it->second : nullptr;
}

void CardStackNode::removeCardNode(int cardIndex) {
    auto it = _cardNodes.find(cardIndex);
    if (it != _cardNodes.end()) {
        it->second->removeFromParent();
        _cardNodes.erase(it);
    }
}

void CardStackNode::updateCardNode(int cardIndex) {
    auto node = getCardNode(cardIndex);
    if (node) {
        node->updateAppearance();
    }
}

void CardStackNode::updateAllInteractable() {
    struct MainInfo {
        int cardIndex;
        cocos2d::Rect rect;
        int zOrder;
    };
    std::vector<MainInfo> mainCards;

    auto& layout = LayoutManager::getInstance();

    for (auto& pair : _cardNodes) {
        auto& cd = pair.second->getCardData();
        if (cd.zone == CardZone::MAIN_AREA) {
            Vec2 pos = pair.second->getPosition();
            float hw = _cardWidth / 2.0f;
            float hh = _cardHeight / 2.0f;
            cocos2d::Rect rect(pos.x - hw, pos.y - hh, _cardWidth, _cardHeight);
            int zOrder = layout.getMainCardZOrder(cd.mainAreaSlot);
            mainCards.push_back({pair.first, rect, zOrder});
        }
    }

    for (auto& mc : mainCards) {
        bool blocked = false;
        for (auto& other : mainCards) {
            if (mc.cardIndex == other.cardIndex) continue;
            if (other.zOrder > mc.zOrder && mc.rect.intersectsRect(other.rect)) {
                blocked = true;
                break;
            }
        }
        auto node = _cardNodes[mc.cardIndex];
        node->setInteractable(!blocked);
        node->setDisabled(blocked);
    }

    for (auto& pair : _cardNodes) {
        auto& cd = pair.second->getCardData();
        if (cd.zone == CardZone::BOTTOM_AREA) {
            pair.second->setInteractable(false);
        }
    }
}

void CardStackNode::updateInfo(int stepCount, int spareCount) {
    if (_stepLabel) {
        _stepLabel->setString("步数: " + std::to_string(stepCount));
    }
    if (_spareLabel) {
        _spareLabel->setString("备选: " + std::to_string(spareCount));
    }
}
