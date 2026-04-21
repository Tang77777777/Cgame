# CMakeList.txt: 顶层 CMake 项目文件，在此处执行全局配置
# 并包含子项目。
#
cmake_minimum_required (VERSION 3.10)

# 如果支持，请为 MSVC 编译器启用热重载。
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("Cgame" C CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

# Cocos2d-x 路径配置
if(NOT DEFINED COCOS2DX_ROOT_PATH)
    set(COCOS2DX_ROOT_PATH "E:/cocos2d-x-3.17")
endif()

message(STATUS "Cocos2d-x root path: ${COCOS2DX_ROOT_PATH}")

# 验证 Cocos2d-x 目录是否存在
if(NOT EXISTS "${COCOS2DX_ROOT_PATH}")
    message(WARNING "Cocos2d-x root path does not exist: ${COCOS2DX_ROOT_PATH}")
endif()

# 包含子项目。
add_subdirectory ("Cgame")
