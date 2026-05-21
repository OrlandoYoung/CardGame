# CardGame - 纸牌匹配小游戏

基于 Cocos2d-x 3.17.2 引擎开发的纸牌匹配小游戏。

## 游戏玩法

- **主牌区**：16 张正面朝上的牌，按 4×4 网格排列。下层的牌被上层覆盖时不可点击。
- **底牌区**：1 张当前焦点牌，显示在屏幕底部中央。
- **备用牌堆**：剩余的 35 张牌叠放，点击可替换底牌。
- **匹配规则**：主牌区的牌与底牌点数相差 1（或 A 与 K 可互相匹配），即可消除，不限花色。
- **撤销功能**：支持最多 3 次回退操作，可撤销匹配和替换操作。

## 技术栈

| 类别 | 详情 |
|------|------|
| 语言 | C++ (C++11) |
| 引擎 | Cocos2d-x 3.17.2 |
| 构建系统 | CMake |
| 设计分辨率 | 1080 × 2080（竖屏） |
| 架构 | MVC 分层架构 |

## 项目结构

```
CardGame/
├── CMakeLists.txt              # CMake 构建配置
├── proj.win32/                 # Windows 平台入口
│   ├── main.cpp
│   └── main.h
├── Classes/                    # 游戏源码
│   ├── AppDelegate.h/.cpp      # 应用代理
│   ├── MainScene.h/.cpp        # 主场景
│   ├── Model/                  # 数据层
│   │   ├── CardData.h/.cpp     #   卡牌数据结构
│   │   ├── GameState.h/.cpp    #   游戏状态管理
│   │   └── OperationRecord.h   #   操作记录
│   ├── View/                   # 视图层
│   │   ├── CardNode.h/.cpp     #   单张卡牌节点
│   │   ├── CardStackNode.h/.cpp#   卡牌堆节点
│   │   ├── ButtonNode.h/.cpp   #   按钮组件
│   │   └── AnimationHelper.h/.cpp # 动画工具
│   ├── Controller/             # 控制层
│   │   ├── GameController.h/.cpp # 游戏主控制器
│   │   ├── UndoManager.h/.cpp  #   撤销管理器
│   │   └── MatchChecker.h      #   匹配规则检查器
│   └── UI/                     # UI 辅助
│       ├── LayoutManager.h/.cpp#   布局管理器
│       └── StatusBar.h/.cpp    #   状态栏
├── res/                        # 资源文件
│   ├── card_general.png        #   卡牌背景图
│   ├── suits/                  #   花色图标
│   └── number/                 #   数字图片
└── build/                      # 构建输出
```

## 构建与运行

### 前置条件

- Windows 操作系统
- Visual Studio (MSVC)
- CMake >= 3.10
- Cocos2d-x 3.17.2 引擎（路径：`E:/cocos2d-x-cocos2d-x-3.17.2/`）

### 构建步骤

```bash
cd build
cmake ..
cmake --build . --config Release
```

### 运行

编译完成后，运行 `build/bin/CardGame/Release/CardGame.exe`。

## 架构说明

项目采用 MVC 分层架构：

- **Model 层**：卡牌数据 (`CardData`)、游戏状态 (`GameState`)、操作记录 (`OperationRecord`)
- **View 层**：卡牌节点 (`CardNode`)、卡牌堆 (`CardStackNode`)、按钮 (`ButtonNode`)、动画 (`AnimationHelper`)
- **Controller 层**：游戏控制器 (`GameController`)、撤销管理 (`UndoManager`)、匹配检查 (`MatchChecker`)
- **UI 层**：布局管理 (`LayoutManager`)、状态栏 (`StatusBar`)
