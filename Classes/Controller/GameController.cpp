#include "GameController.h"
#include "MatchChecker.h"
#include "../View/AnimationHelper.h"

USING_NS_CC;

GameController::GameController()
    : _gameState(nullptr)
    , _cardStackNode(nullptr)
    , _stepCount(0)
    , _undoCount(0)
    , _undoLimit(3)
{
}

GameController::~GameController() {}

void GameController::init(GameState* state, CardStackNode* stackNode) {
    _gameState = state;
    _cardStackNode = stackNode;
    _stepCount = 0;
    _undoCount = 0;
    _undoLimit = 3;
    _undoManager.clear();

    _undoManager.setCallbacks(
        [this](const OperationRecord& r) { onMatchUndo(r); },
        [this](const OperationRecord& r) { onReplaceUndo(r); }
    );
}

void GameController::resetGame() {
    _gameState->reset();
    _stepCount = 0;
    _undoCount = 0;
    _undoLimit = 3;
    _undoManager.clear();
    _cardStackNode->rebuildFromState();
    notifyStateChanged();
}

void GameController::onCardClicked(int cardIndex, int row, int col) {
    if (cardIndex < 0) return;

    auto& card = _gameState->getCard(cardIndex);
    if (card.zone == CardZone::MAIN_AREA) {
        handleMainCardClick(cardIndex, card.mainAreaSlot);
    } else if (card.zone == CardZone::SPARE_DECK) {
        handleSpareCardClick(cardIndex);
    }
}

void GameController::handleMainCardClick(int cardIndex, int slotIndex) {
    auto& card = _gameState->getCard(cardIndex);
    if (card.zone != CardZone::MAIN_AREA) return;

    int bottomIdx = _gameState->getBottomCardIndex();
    if (bottomIdx < 0) return;

    auto& bottomCard = _gameState->getCard(bottomIdx);
    if (MatchChecker::canMatch(card, bottomCard)) {
        matchCard(cardIndex, slotIndex);
    }
}

void GameController::handleSpareCardClick(int cardIndex) {
    if (!_gameState->hasSpareCards()) return;
    replaceBottomCard(cardIndex);
}

void GameController::matchCard(int cardIndex, int slotIndex) {
    auto& card = _gameState->getCard(cardIndex);
    int bottomIdx = _gameState->getBottomCardIndex();
    auto& bottomCard = _gameState->getCard(bottomIdx);

    CardZone bottomOldZone = bottomCard.zone;

    auto oldBottomNode = _cardStackNode->getCardNode(bottomIdx);
    if (oldBottomNode) {
        auto outAction = AnimationHelper::createReplaceOutAction(oldBottomNode);
        auto removeOld = CallFunc::create([this, bottomIdx]() {
            auto node = _cardStackNode->getCardNode(bottomIdx);
            if (node) {
                node->setVisible(false);
                _cardStackNode->removeCardNode(bottomIdx);
            }
        });
        oldBottomNode->runAction(Sequence::create(outAction, removeOld, nullptr));
    }

    auto cardNode = _cardStackNode->getCardNode(cardIndex);
    if (cardNode) {
        Vec2 targetPos = _cardStackNode->getBottomCardPosition();
        auto moveAction = EaseOut::create(MoveTo::create(0.35f, targetPos), 2.0f);

        auto finishCallback = CallFunc::create([this, cardIndex, bottomIdx]() {
            auto cn = _cardStackNode->getCardNode(cardIndex);
            if (cn) {
                cn->setVisible(false);
                _cardStackNode->removeCardNode(cardIndex);
            }

            auto& oldBt = _gameState->getCard(bottomIdx);
            oldBt.zone = CardZone::DISCARD;
            _gameState->addToDiscard(bottomIdx);

            auto& matched = _gameState->getCard(cardIndex);
            matched.zone = CardZone::BOTTOM_AREA;
            matched.faceUp = true;
            _gameState->setBottomCardIndex(cardIndex);

            _cardStackNode->rebuildBottomArea();
            _cardStackNode->rebuildSpareDeck();
            _cardStackNode->updateAllInteractable();

            _stepCount++;
            notifyStateChanged();
        });

        cardNode->runAction(Sequence::create(moveAction, finishCallback, nullptr));
    }

    auto record = OperationRecord::createMatchRecord(cardIndex, slotIndex,
                                                      bottomIdx, bottomOldZone);
    _undoManager.pushOperation(record);
}

void GameController::replaceBottomCard(int newCardIndex) {
    if (!_gameState->hasSpareCards()) return;

    int oldBottomIdx = _gameState->getBottomCardIndex();

    auto oldNode = _cardStackNode->getCardNode(oldBottomIdx);
    if (oldNode) {
        auto outAction = AnimationHelper::createReplaceOutAction(oldNode);
        auto removeOld = CallFunc::create([this, oldBottomIdx]() {
            auto node = _cardStackNode->getCardNode(oldBottomIdx);
            if (node) {
                node->setVisible(false);
                _cardStackNode->removeCardNode(oldBottomIdx);
            }
        });
        oldNode->runAction(Sequence::create(outAction, removeOld, nullptr));
    }

    _gameState->removeSpareCard(newCardIndex);

    auto& oldCard = _gameState->getCard(oldBottomIdx);
    oldCard.zone = CardZone::DISCARD;
    _gameState->addToDiscard(oldBottomIdx);

    auto& newCard = _gameState->getCard(newCardIndex);
    newCard.zone = CardZone::BOTTOM_AREA;
    newCard.faceUp = true;
    _gameState->setBottomCardIndex(newCardIndex);

    _cardStackNode->rebuildBottomArea();
    _cardStackNode->rebuildSpareDeck();
    _cardStackNode->updateAllInteractable();

    auto newNode = _cardStackNode->getCardNode(newCardIndex);
    if (newNode) {
        auto inAction = AnimationHelper::createReplaceInAction(newNode,
            _cardStackNode->getBottomCardPosition());
        newNode->runAction(inAction);
    }

    auto record = OperationRecord::createReplaceRecord(oldBottomIdx, newCardIndex);
    _undoManager.pushOperation(record);

    _stepCount++;
    notifyStateChanged();
}

void GameController::onMatchUndo(const OperationRecord& record) {
    int cardIndex = record.matchCardIndex;
    int slot = record.matchCardSlot;
    int oldBottomIdx = record.matchBottomCardIndex;

    Vec2 fromPos = _cardStackNode->getBottomCardPosition();
    Vec2 toPos = _cardStackNode->getMainCardPosition(slot);

    _gameState->popDiscard();

    auto& oldBottomCard = _gameState->getCard(oldBottomIdx);
    oldBottomCard.zone = CardZone::BOTTOM_AREA;
    oldBottomCard.faceUp = true;
    _gameState->setBottomCardIndex(oldBottomIdx);

    auto& card = _gameState->getCard(cardIndex);
    card.zone = CardZone::MAIN_AREA;
    card.faceUp = true;
    card.mainAreaSlot = slot;

    _cardStackNode->rebuildMainArea();
    _cardStackNode->rebuildBottomArea();
    _cardStackNode->rebuildSpareDeck();

    auto mainNode = _cardStackNode->getCardNode(cardIndex);
    if (mainNode) {
        mainNode->setPosition(fromPos);
        auto action = MoveTo::create(0.35f, toPos);
        mainNode->runAction(action);
    }

    _undoCount++;
    notifyStateChanged();
}

void GameController::onReplaceUndo(const OperationRecord& record) {
    int oldBottomIdx = record.replaceOldBottomIndex;
    int newBottomIdx = record.replaceNewBottomIndex;

    _cardStackNode->removeCardNode(newBottomIdx);
    auto& newCard = _gameState->getCard(newBottomIdx);
    newCard.zone = CardZone::SPARE_DECK;
    _gameState->pushSpareCard(newBottomIdx);

    _gameState->popDiscard();
    auto& oldCard = _gameState->getCard(oldBottomIdx);
    oldCard.zone = CardZone::BOTTOM_AREA;
    oldCard.faceUp = true;
    _gameState->setBottomCardIndex(oldBottomIdx);

    _cardStackNode->rebuildBottomArea();
    _cardStackNode->rebuildSpareDeck();

    Vec2 targetPos = _cardStackNode->getBottomCardPosition();

    auto restoredNode = _cardStackNode->getCardNode(oldBottomIdx);
    if (restoredNode) {
        restoredNode->setPosition(targetPos + Vec2(80, 40));
        auto action = MoveTo::create(0.3f, targetPos);
        restoredNode->runAction(action);
    }

    _undoCount++;
    notifyStateChanged();
}

void GameController::onUndoClicked() {
    if (_undoManager.canUndo() && getUndoRemaining() > 0) {
        _undoManager.undo();
    }
}

void GameController::notifyStateChanged() {
    if (_onStateChanged) {
        _onStateChanged();
    }
}
