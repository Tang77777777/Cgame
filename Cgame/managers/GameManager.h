#pragma once

#include "models/CardModel.h"
#include "models/GameState.h"
#include "models/UndoModel.h"

#include <cstddef>
#include <string>

/**
 * 管理器层：游戏数据与撤销栈协调器。
 *
 * 职责：
 * - 持有数据层对象（卡牌模型、撤销栈模型）。
 * - 对外提供“翻牌 / 匹配 / 撤销”等业务操作，返回动作记录供控制器驱动动画。
 *
 * 约束：
 * - 不持有任何界面状态。
 * - 不依赖控制器（便于测试）。
 * - 禁止单例：由控制器以成员变量形式持有。
 */
class GameManager
{
public:
    /**
     * 重置游戏状态（包含撤销栈）。
     */
    void reset();

    /**
     * 获取当前快照供视图层渲染。
     *
     * 返回：
     * - 快照数据
     */
    GameState snapshot() const;

    /**
     * 翻牌：从牌堆区弹出一张牌覆盖到手牌顶部，并记录撤销动作。
     *
     * 参数：
     * - 输出参数：记录本次可撤销动作
     *
     * 返回：
     * - 是否成功（牌堆为空则失败）
     */
    bool cycleHandTop(MoveAction& action);

    /**
     * 匹配：若桌面列的可交互牌与手牌顶部满足“点数差值绝对值为 1”，则移动到手牌顶部，并记录撤销动作。
     *
     * 参数：
     * - 列索引
     * - 输出参数：记录本次可撤销动作
     *
     * 返回：
     * - 是否成功匹配
     */
    bool matchTableauTop(std::size_t columnIndex, MoveAction& action);

    /**
     * 当前是否可以撤销。
     *
     * 返回：
     * - 是否可撤销
     */
    bool canUndo() const;

    /**
     * 获取撤销深度。
     *
     * 返回：
     * - 栈深度
     */
    std::size_t undoDepth() const;

    /**
     * 读取最近一条撤销动作（不出栈）。
     *
     * 参数：
     * - 输出参数
     *
     * 返回：
     * - 是否成功
     */
    bool peekUndoAction(MoveAction& action) const;

    /**
     * 撤销最近一步（出栈并恢复数据）。
     *
     * 返回：
     * - 是否成功
     */
    bool undoLastMove();

    /**
     * 序列化全部数据（卡牌数据 + 撤销栈）。
     *
     * 返回：
     * - 序列化结果
     */
    std::string serialize() const;

    /**
     * 反序列化恢复全部数据（卡牌数据 + 撤销栈）。
     *
     * 参数：
     * - 序列化数据
     *
     * 返回：
     * - 是否成功
     */
    bool deserialize(const std::string& data);

private:
    /** 运行时卡牌数据。 */
    CardModel _cardModel;
    /** 撤销动作栈。 */
    UndoModel _undoModel;
};
