#pragma once

#include "configs/CardSuitType.h"

#include <string>

/**
 * 服务层：无状态规则与资源路径服务。
 *
 * 职责：
 * - 提供匹配规则（点数相邻：差值绝对值为 1）。
 * - 提供点数/花色相关的资源路径拼装，隔离视图层对资源命名的依赖。
 */
class CardRulesService
{
public:
    /**
     * 判断两张牌点数是否相邻（差值绝对值为 1）。
     *
     * 参数：
     * - 点数一
     * - 点数二
     *
     * 返回：
     * - 是否相邻
     */
    static bool areAdjacentFaces(int lhs, int rhs);

    /**
     * 返回资源使用的点数字符串。
     *
     * 参数：
     * - 点数
     *
     * 返回：
     * - 标签
     */
    static std::string faceLabel(int face);

    /**
     * 返回花色对应的颜色前缀（红/黑）。
     *
     * 参数：
     * - 花色
     *
     * 返回：
     * - 颜色前缀
     */
    static std::string suitColor(CardSuit suit);

    /**
     * 返回花色图标资源路径。
     *
     * 参数：
     * - 花色
     *
     * 返回：
     * - 路径
     */
    static std::string suitAssetPath(CardSuit suit);

    /**
     * 返回点数资源路径（大/小）。
     *
     * 参数：
     * - 卡牌数据
     * - 是否大号点数
     *
     * 返回：
     * - 路径
     */
    static std::string rankAssetPath(const Card& card, bool big);

    /**
     * 是否允许桌面可交互牌匹配到手牌顶部。
     *
     * 参数：
     * - 桌面牌（可交互牌）
     * - 手牌顶部牌
     *
     * 返回：
     * - 是否可匹配
     */
    static bool canMatch(const Card& tableauTop, const Card& handTop);
};
