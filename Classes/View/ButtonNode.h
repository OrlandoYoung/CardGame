#pragma once

#include "cocos2d.h"
#include "ui/CocosGUI.h"

class ButtonNode : public cocos2d::Node {
public:
    typedef std::function<void()> ButtonCallback;

    static ButtonNode* create(const std::string& text, float width, float height,
                              const cocos2d::Color4B& bgColor,
                              const cocos2d::Color4B& borderColor,
                              const ButtonCallback& callback);

    void setEnabled(bool enabled);

private:
    bool init(const std::string& text, float width, float height,
              const cocos2d::Color4B& bgColor, const cocos2d::Color4B& borderColor,
              const ButtonCallback& callback);

    bool _enabled;
    ButtonCallback _callback;
    cocos2d::DrawNode* _bgNode;
    cocos2d::Label* _label;
    float _width;
    float _height;
};
