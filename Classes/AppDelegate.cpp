#include "AppDelegate.h"
#include "MainScene.h"

USING_NS_CC;

static cocos2d::Size designResolutionSize = cocos2d::Size(1080, 2080);
static cocos2d::Size smallResolutionSize = cocos2d::Size(540, 1040);
static cocos2d::Size mediumResolutionSize = cocos2d::Size(1080, 2080);
static cocos2d::Size largeResolutionSize = cocos2d::Size(1620, 3120);

AppDelegate::AppDelegate() {}

AppDelegate::~AppDelegate() {}

void AppDelegate::initGLContextAttrs() {
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8, 0};
    GLView::setGLContextAttrs(glContextAttrs);
}

bool AppDelegate::applicationDidFinishLaunching() {
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();
    if (!glview) {
        glview = GLViewImpl::createWithRect("Card Match",
            Rect(0, 0, (int)designResolutionSize.width, (int)designResolutionSize.height),
            0.5f);
        director->setOpenGLView(glview);
    }

    director->setDisplayStats(true);
    director->setAnimationInterval(1.0f / 60.0f);

    glview->setDesignResolutionSize(designResolutionSize.width,
                                     designResolutionSize.height,
                                     ResolutionPolicy::FIXED_WIDTH);

    // Register resource search paths
    std::vector<std::string> searchPaths;
    searchPaths.push_back("Resources");
    FileUtils::getInstance()->setSearchPaths(searchPaths);

    auto scene = MainScene::createScene();
    director->runWithScene(scene);

    return true;
}

void AppDelegate::applicationDidEnterBackground() {
    Director::getInstance()->stopAnimation();
}

void AppDelegate::applicationWillEnterForeground() {
    Director::getInstance()->startAnimation();
}
