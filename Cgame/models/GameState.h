#pragma once

#include "configs/CardSuitType.h"

#include <cstddef>
#include <vector>

/**
 * 视图快照：界面渲染与命中检测只依赖该结构体，不直接访问数据层对象。
 *
 * 说明：
 * - 由管理器层生成，由控制器层下发到视图层。
 * - 避免视图层直接持有可变数据对象，降低耦合并提升可测试性。
 */
struct GameState
{
    /** 桌面牌区两列数据。 */
    std::vector<std::vector<Card>> tableau;
    /** 牌堆区数据（末尾元素为顶部）。 */
    std::vector<Card> stock;
    /** 手牌顶部牌。 */
    Card handTop{};
    /** 是否存在手牌顶部牌。 */
    bool hasHandTop = false;
    /** 兼容旧字段：有限牌堆下固定为 0。 */
    std::size_t stockIndex = 0;
    /** 撤销深度。 */
    std::size_t undoDepth = 0;
    /** 是否可以撤销。 */
    bool canUndo = false;
};
