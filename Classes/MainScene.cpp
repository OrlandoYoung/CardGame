#include "MainScene.h"
#include "Controller/GameController.h"

USING_NS_CC;

Scene* MainScene::createScene() {
    auto scene = Scene::create();
    auto layer = MainScene::create();
    scene->addChild(layer);
    return scene;
}

bool MainScene::init() {
    if (!Layer::init()) return false;

    auto& layout = LayoutManager::getInstance();
    layout.init(1080, 2080);

    createBackground();
    createCardStacks();
    createButtons();

    // Init game and start
    _gameController.init(&_gameState, _cardStackNode);
    _gameController.setOnStateChanged([this]() { updateUI(); });
    _gameController.resetGame();

    // Schedule update for state refresh
    schedule([this](float dt) {
        // Continuous UI updates if needed
    }, 0.5f, "ui_update");

    return true;
}

void MainScene::createBackground() {
    float mainAreaTop = 2060.0f;
    float mainAreaBottom = 580.0f;
    float mainAreaH = mainAreaTop - mainAreaBottom;

    auto mainBg = LayerColor::create(Color4B(185, 155, 40, 255), 1080, mainAreaH);
    mainBg->setPosition(Vec2(0, mainAreaBottom));
    addChild(mainBg, -10);

    auto bottomBg = LayerColor::create(Color4B(75, 30, 110, 255), 1080, 580);
    bottomBg->setPosition(Vec2(0, 0));
    addChild(bottomBg, -10);

    auto titleBg = LayerColor::create(Color4B(160, 130, 30, 220), 1080, 70);
    titleBg->setPosition(Vec2(0, 1990));
    addChild(titleBg, -7);

    auto titleLabel = Label::createWithSystemFont("Card Match", "Arial", 32);
    titleLabel->setPosition(Vec2(540, 2025));
    titleLabel->setTextColor(Color4B(60, 30, 10, 255));
    addChild(titleLabel, -6);
}

void MainScene::createCardStacks() {
    auto& layout = LayoutManager::getInstance();

    _cardStackNode = CardStackNode::create(&_gameState,
        layout.getCardWidth(), layout.getCardHeight(),
        [this](int cardIndex, int row, int col) {
            onCardClick(cardIndex, row, col);
        });
    addChild(_cardStackNode, 0);
}

void MainScene::createButtons() {
    auto& layout = LayoutManager::getInstance();

    float btnW = layout.getUndoButtonWidth();
    float btnH = layout.getUndoButtonHeight();
    float baseX = layout.getScreenWidth() - 200;
    float baseY = layout.getBottomCardPosition().y;

    // Undo button
    Vec2 undoBtnPos(baseX, baseY + 120);
    auto undoBtn = ButtonNode::create("撤销",
        btnW, btnH,
        Color4B(60, 90, 70, 255),
        Color4B(140, 170, 150, 255),
        [this]() { onUndoClick(); });
    undoBtn->setPosition(undoBtnPos);
    addChild(undoBtn, 30);

    _undoInfoLabel = Label::createWithSystemFont("撤销: 3", "Arial", 32);
    _undoInfoLabel->setAnchorPoint(Vec2(0.5f, 1.0f));
    _undoInfoLabel->setPosition(Vec2(undoBtnPos.x + btnW / 2, undoBtnPos.y - btnH / 2 - 4));
    _undoInfoLabel->setTextColor(Color4B(220, 220, 200, 255));
    addChild(_undoInfoLabel, 30);

    // Reset button
    auto resetBtn = ButtonNode::create("重置",
        btnW, btnH,
        Color4B(100, 60, 50, 255),
        Color4B(180, 100, 90, 255),
        [this]() { onResetClick(); });
    resetBtn->setPosition(Vec2(baseX, baseY - 120));
    addChild(resetBtn, 30);
}

void MainScene::onCardClick(int cardIndex, int row, int col) {
    _gameController.onCardClicked(cardIndex, row, col);
}

void MainScene::onUndoClick() {
    _gameController.onUndoClicked();
}

void MainScene::onResetClick() {
    _gameController.resetGame();
}

void MainScene::updateUI() {
    if (_cardStackNode) {
        _cardStackNode->updateInfo(
            _gameController.getStepCount(),
            _gameState.getSpareDeckRemaining()
        );
    }
    if (_undoInfoLabel) {
        _undoInfoLabel->setString("撤销: " + std::to_string(_gameController.getUndoRemaining()));
    }
}
