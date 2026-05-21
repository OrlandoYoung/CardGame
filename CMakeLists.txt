cmake_minimum_required(VERSION 3.10)

set(APP_NAME CardGame)

project(${APP_NAME})

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================
# Cocos2d-x 3.17 Engine Setup
# ============================================================
set(COCOS2DX_ROOT_PATH "E:/cocos2d-x-cocos2d-x-3.17.2")
set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules/)

include(CocosBuildSet)
add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${ENGINE_BINARY_PATH}/cocos/core)

# ============================================================
# Project Sources
# ============================================================
set(GAME_SOURCE)
set(GAME_HEADER)

set(GAME_RES_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}/res")

list(APPEND GAME_HEADER
    Classes/AppDelegate.h
    Classes/MainScene.h
    Classes/Model/CardData.h
    Classes/Model/GameState.h
    Classes/Model/OperationRecord.h
    Classes/View/CardNode.h
    Classes/View/CardStackNode.h
    Classes/View/ButtonNode.h
    Classes/View/AnimationHelper.h
    Classes/Controller/GameController.h
    Classes/Controller/UndoManager.h
    Classes/Controller/MatchChecker.h
    Classes/UI/LayoutManager.h
    Classes/UI/StatusBar.h
)

list(APPEND GAME_SOURCE
    Classes/AppDelegate.cpp
    Classes/MainScene.cpp
    Classes/Model/CardData.cpp
    Classes/Model/GameState.cpp
    Classes/View/CardNode.cpp
    Classes/View/CardStackNode.cpp
    Classes/View/ButtonNode.cpp
    Classes/View/AnimationHelper.cpp
    Classes/Controller/GameController.cpp
    Classes/Controller/UndoManager.cpp
    Classes/UI/LayoutManager.cpp
    Classes/UI/StatusBar.cpp
)

if(WINDOWS)
    list(APPEND GAME_HEADER proj.win32/main.h)
    list(APPEND GAME_SOURCE proj.win32/main.cpp)
endif()

set(all_code_files
    ${GAME_HEADER}
    ${GAME_SOURCE}
)

if(NOT ANDROID)
    add_executable(${APP_NAME} WIN32 ${all_code_files})
else()
    add_library(${APP_NAME} SHARED ${all_code_files})
endif()

# ============================================================
# Link & Include
# ============================================================
target_link_libraries(${APP_NAME} cocos2d)

if(WINDOWS)
    target_link_libraries(${APP_NAME} "${COCOS2DX_ROOT_PATH}/external/win32-specific/gles/prebuilt/glew32.lib")
endif()

if(MSVC)
    target_compile_options(${APP_NAME} PRIVATE /utf-8)
endif()

target_include_directories(${APP_NAME} PRIVATE
    Classes
    Classes/Model
    Classes/View
    Classes/Controller
    Classes/UI
    proj.win32
)

# ============================================================
# App Config & Resources
# ============================================================
setup_cocos_app_config(${APP_NAME})

if(WINDOWS)
    cocos_copy_target_dll(${APP_NAME})
endif()

if(LINUX OR WINDOWS)
    set(APP_RES_DIR "$<TARGET_FILE_DIR:${APP_NAME}>/Resources")
    cocos_copy_target_res(${APP_NAME} COPY_TO ${APP_RES_DIR} FOLDERS ${GAME_RES_FOLDER})
endif()
