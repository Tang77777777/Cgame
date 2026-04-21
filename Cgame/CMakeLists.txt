cmake_minimum_required(VERSION 3.10)

set(APP_NAME Cgame)

if(NOT DEFINED COCOS2DX_ROOT_PATH)
    set(COCOS2DX_ROOT_PATH "E:/cocos2d-x-3.17")
endif()

list(APPEND CMAKE_MODULE_PATH "${COCOS2DX_ROOT_PATH}/cmake/Modules")
include(CocosBuildSet)

if(NOT USE_COCOS_PREBUILT)
    add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${ENGINE_BINARY_PATH}/cocos/core)
endif()

set(CGAME_SOURCES
    Classes/AppDelegate.cpp
    controllers/GameController.cpp
    managers/GameManager.cpp
    models/CardModel.cpp
    models/UndoModel.cpp
    services/LayoutService.cpp
    services/CardRulesService.cpp
    views/GameScene.cpp
    views/GameScene.Cards.cpp
    views/GameScene.Rendering.cpp
    views/GameScene.Input.cpp
    proj.win32/main.cpp
)

set(CGAME_HEADERS
    Classes/AppDelegate.h
    configs/CardSuitType.h
    controllers/GameController.h
    managers/GameManager.h
    models/CardModel.h
    models/GameState.h
    models/UndoModel.h
    services/LayoutService.h
    services/CardRulesService.h
    views/GameScene.h
    views/GameSceneConstants.h
)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    Classes
    configs
    controllers
    managers
    models
    services
    views
)

set(APP_SRC
    ${CGAME_SOURCES}
    ${CGAME_HEADERS}
)

cocos_build_app(${APP_NAME}
    APP_SRC "${APP_SRC}"
    DEPEND_COMMON_LIBS "cocos2d"
)

if(MSVC)
    # 让源码按 UTF-8 解析，避免中文注释触发 C4819 以及潜在的编译差异。
    target_compile_options(${APP_NAME} PRIVATE /utf-8)
endif()

if(WINDOWS)
    cocos_copy_target_dll(${APP_NAME} COPY_TO ${APP_BIN_DIR})
endif()

if(LINUX OR WINDOWS)
    cocos_copy_target_res(${APP_NAME} COPY_TO ${APP_RES_DIR} FOLDERS ${CMAKE_CURRENT_SOURCE_DIR}/res)
endif()

enable_testing()

add_executable(CgameTests
    tests/GameModelTests.cpp
    managers/GameManager.cpp
    models/CardModel.cpp
    models/UndoModel.cpp
    services/CardRulesService.cpp
)

target_include_directories(CgameTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    Classes
    configs
    controllers
    managers
    models
    services
    views
)

target_compile_features(CgameTests PRIVATE cxx_std_14)

if(MSVC)
    target_compile_options(CgameTests PRIVATE /utf-8)
endif()

add_test(NAME CgameTests COMMAND CgameTests)
