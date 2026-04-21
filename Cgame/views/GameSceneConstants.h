#pragma once

/**
 * 视图层常量：界面布局与卡牌尺寸。
 *
 * 说明：
 * - 该文件只存放编译期常量，便于多个实现文件共享。
 * - 常量命名使用固定前缀，满足项目规范。
 */
namespace GameSceneConstants
{
constexpr float kBoardHeight = 1500.0f;
constexpr float kHandHeight = 580.0f;

constexpr float kCardWidth = 160.0f;
constexpr float kCardHeight = 220.0f;

constexpr float kUndoButtonWidth = 160.0f;
constexpr float kUndoButtonHeight = 70.0f;

constexpr int kFaceTagSmallRank = 101;
constexpr int kFaceTagSuit = 102;
constexpr int kFaceTagBigRank = 103;
} // 视图常量命名空间
