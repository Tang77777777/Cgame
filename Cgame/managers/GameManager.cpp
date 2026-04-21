#include "GameManager.h"

#include "services/CardRulesService.h"

#include <sstream>

void GameManager::reset()
{
    _cardModel.reset();
    _undoModel.clear();
}

GameState GameManager::snapshot() const
{
    GameState state;
    state.tableau = _cardModel.tableau();
    state.stock = _cardModel.stock();
    state.handTop = _cardModel.handTop();
    state.hasHandTop = _cardModel.hasHandTop();
    state.stockIndex = _cardModel.stockIndex();
    state.undoDepth = _undoModel.depth();
    state.canUndo = !_undoModel.empty();
    return state;
}

bool GameManager::cycleHandTop(MoveAction& action)
{
    Card moved{};
    if (!_cardModel.popStockTop(moved))
    {
        return false;
    }

    action = {};
    action.type = MoveType::CycleHand;
    action.movedCard = moved;
    action.previousHandTop = _cardModel.handTop();
    action.previousStockIndex = _cardModel.stock().size() + 1;
    action.sourceColumn = -1;

    _undoModel.push(action);
    _cardModel.setHandTop(action.movedCard);
    _cardModel.setHasHandTop(true);
    return true;
}

bool GameManager::matchTableauTop(std::size_t columnIndex, MoveAction& action)
{
    const auto& tableau = _cardModel.tableau();
    if (columnIndex >= tableau.size() || tableau[columnIndex].empty() || !_cardModel.hasHandTop())
    {
        return false;
    }

    const Card& tableauTop = tableau[columnIndex].back();
    if (!CardRulesService::canMatch(tableauTop, _cardModel.handTop()))
    {
        return false;
    }

    action = {};
    action.type = MoveType::MatchTableau;
    action.movedCard = tableauTop;
    action.previousHandTop = _cardModel.handTop();
    action.previousStockIndex = _cardModel.stockIndex();
    action.sourceColumn = static_cast<int>(columnIndex);

    _undoModel.push(action);
    _cardModel.popTableauTop(columnIndex);
    _cardModel.setHandTop(tableauTop);
    _cardModel.setHasHandTop(true);
    return true;
}

bool GameManager::canUndo() const
{
    return !_undoModel.empty();
}

std::size_t GameManager::undoDepth() const
{
    return _undoModel.depth();
}

bool GameManager::peekUndoAction(MoveAction& action) const
{
    return _undoModel.peek(action);
}

bool GameManager::undoLastMove()
{
    MoveAction action{};
    if (!_undoModel.pop(action))
    {
        return false;
    }

    switch (action.type)
    {
    case MoveType::CycleHand:
        _cardModel.pushStockTop(action.movedCard);
        _cardModel.setHandTop(action.previousHandTop);
        _cardModel.setHasHandTop(true);
        break;
    case MoveType::MatchTableau:
        _cardModel.pushTableauTop(static_cast<std::size_t>(action.sourceColumn), action.movedCard);
        _cardModel.setHandTop(action.previousHandTop);
        _cardModel.setHasHandTop(true);
        break;
    }

    return true;
}

std::string GameManager::serialize() const
{
    std::ostringstream out;
    out << "[CARD]\n" << _cardModel.serialize();
    out << "[UNDO]\n" << _undoModel.serialize();
    return out.str();
}

bool GameManager::deserialize(const std::string& data)
{
    const std::string cardTag = "[CARD]\n";
    const std::string undoTag = "[UNDO]\n";

    const auto cardStart = data.find(cardTag);
    const auto undoStart = data.find(undoTag);
    if (cardStart == std::string::npos || undoStart == std::string::npos || cardStart + cardTag.size() > undoStart)
    {
        return false;
    }

    const std::string cardData = data.substr(cardStart + cardTag.size(), undoStart - (cardStart + cardTag.size()));
    const std::string undoData = data.substr(undoStart + undoTag.size());
    if (!_cardModel.deserialize(cardData))
    {
        return false;
    }

    return _undoModel.deserialize(undoData);
}

// 已移除：有限牌堆模式不再需要“当前牌堆牌”的游标访问接口。
