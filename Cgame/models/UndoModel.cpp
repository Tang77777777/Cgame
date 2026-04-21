#include "UndoModel.h"

#include <sstream>
#include <vector>

namespace
{
std::vector<MoveAction> toVector(const std::stack<MoveAction>& stack)
{
    std::stack<MoveAction> copy = stack;
    std::vector<MoveAction> actions;
    while (!copy.empty())
    {
        actions.push_back(copy.top());
        copy.pop();
    }
    return actions;
}
} // 匿名命名空间

void UndoModel::clear()
{
    while (!_undoStack.empty())
    {
        _undoStack.pop();
    }
}

bool UndoModel::empty() const
{
    return _undoStack.empty();
}

std::size_t UndoModel::depth() const
{
    return _undoStack.size();
}

void UndoModel::push(const MoveAction& action)
{
    _undoStack.push(action);
}

bool UndoModel::peek(MoveAction& action) const
{
    if (_undoStack.empty())
    {
        return false;
    }

    action = _undoStack.top();
    return true;
}

bool UndoModel::pop(MoveAction& action)
{
    if (_undoStack.empty())
    {
        return false;
    }

    action = _undoStack.top();
    _undoStack.pop();
    return true;
}

std::string UndoModel::serialize() const
{
    std::ostringstream out;
    const auto actions = toVector(_undoStack);
    out << actions.size() << '\n';
    for (auto it = actions.rbegin(); it != actions.rend(); ++it)
    {
        _writeAction(out, *it);
        out << '\n';
    }
    return out.str();
}

bool UndoModel::deserialize(const std::string& data)
{
    std::istringstream input(data);
    std::size_t actionCount = 0;
    if (!(input >> actionCount))
    {
        return false;
    }

    clear();
    std::vector<MoveAction> actions;
    actions.reserve(actionCount);
    for (std::size_t index = 0; index < actionCount; ++index)
    {
        MoveAction action{};
        if (!_readAction(input, action))
        {
            return false;
        }
        actions.push_back(action);
    }

    for (auto it = actions.rbegin(); it != actions.rend(); ++it)
    {
        _undoStack.push(*it);
    }

    return true;
}

void UndoModel::_writeAction(std::ostream& out, const MoveAction& action)
{
    out << static_cast<int>(action.type) << ' ';
    out << action.movedCard.id << ' ' << action.movedCard.face << ' ' << static_cast<int>(action.movedCard.suit) << ' ';
    out << action.previousHandTop.id << ' ' << action.previousHandTop.face << ' ' << static_cast<int>(action.previousHandTop.suit) << ' ';
    out << action.previousStockIndex << ' ' << action.sourceColumn;
}

bool UndoModel::_readAction(std::istream& in, MoveAction& action)
{
    int typeValue = 0;
    int movedSuitValue = 0;
    int handSuitValue = 0;

    if (!(in >> typeValue >> action.movedCard.id >> action.movedCard.face >> movedSuitValue >> action.previousHandTop.id >> action.previousHandTop.face >> handSuitValue >> action.previousStockIndex >> action.sourceColumn))
    {
        return false;
    }

    action.type = static_cast<MoveType>(typeValue);
    action.movedCard.suit = static_cast<CardSuit>(movedSuitValue);
    action.previousHandTop.suit = static_cast<CardSuit>(handSuitValue);
    return true;
}
