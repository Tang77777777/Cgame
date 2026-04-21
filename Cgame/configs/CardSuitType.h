#pragma once

#include <cstddef>

/**
 * 花色枚举。
 *
 * 说明：本示例的匹配规则不要求花色，但渲染资源需要花色图标。
 */
enum class CardSuit : int
{
    Clubs = 0,
    Diamonds = 1,
    Hearts = 2,
    Spades = 3,
};

/**
 * 一张逻辑卡牌（运行时实例）。
 */
struct Card
{
    /** 运行时唯一编号（用于对象池和撤销记录定位）。 */
    int id = 0;
    /** 点数：1..13（资源中 1/11/12/13 会用字母牌展示）。 */
    int face = 0;
    /** 花色。 */
    CardSuit suit = CardSuit::Clubs;
};

/**
 * 撤销栈中的命令类型。
 */
enum class MoveType
{
    /** 翻牌：从牌堆区移动到手牌顶部。 */
    CycleHand,
    /** 匹配：从桌面堆移动到手牌顶部。 */
    MatchTableau,
};

/**
 * 一次可回退的移动记录。
 *
 * 说明：撤销时需要知道移动的牌、来源/目标信息，以及被覆盖的上一张手牌顶部牌。
 */
struct MoveAction
{
    /** 移动类型。 */
    MoveType type = MoveType::CycleHand;
    /** 本次移动的牌。 */
    Card movedCard{};
    /** 移动发生前的手牌顶部牌（用于撤销恢复）。 */
    Card previousHandTop{};
    /** 兼容旧“循环牌堆”实现的字段；有限牌堆模式下可忽略。 */
    std::size_t previousStockIndex = 0;
    /** 桌面来源列（桌面匹配动作时有效）。 */
    int sourceColumn = -1;
};
