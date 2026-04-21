#pragma once

#include "configs/CardSuitType.h"

#include <cstddef>
#include <iosfwd>
#include <stack>
#include <string>

/**
 * models 层：撤销栈模型（命令栈）。
 *
 * 职责：
 * - 记录每一次“合法位移”的动作信息
 * - 支持序列化/反序列化，保证存档恢复后可继续撤销
 */
class UndoModel
{
public:
    /** 清空撤销栈。 */
    void clear();

    /** 撤销栈是否为空。 */
    bool empty() const;

    /** 撤销栈深度。 */
    std::size_t depth() const;

    /** 入栈一条撤销动作。 */
    void push(const MoveAction& action);

    /**
     * 查看栈顶动作（不出栈）。
     *
     * @param action 输出参数
     * @return 是否成功
     */
    bool peek(MoveAction& action) const;

    /**
     * 弹出栈顶动作。
     *
     * @param action 输出参数
     * @return 是否成功
     */
    bool pop(MoveAction& action);

    /** 序列化撤销栈。 */
    std::string serialize() const;

    /**
     * 反序列化恢复撤销栈。
     *
     * @param data 序列化数据
     * @return 是否成功
     */
    bool deserialize(const std::string& data);

private:
    /** 序列化单条动作。 */
    static void _writeAction(std::ostream& out, const MoveAction& action);

    /** 反序列化单条动作。 */
    static bool _readAction(std::istream& in, MoveAction& action);

    /** 撤销动作栈。 */
    std::stack<MoveAction> _undoStack;
};

