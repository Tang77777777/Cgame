#include "GameController.h"

#include "views/GameScene.h"

using namespace cocos2d;

void GameController::attachView(GameScene* view)
{
    _view = view;
    if (_view == nullptr)
    {
        return;
    }

    _view->setOnStockClicked([this]() { _handleStockClicked(); });
    _view->setOnTableauClicked([this](std::size_t columnIndex) { _handleTableauClicked(columnIndex); });
    _view->setOnUndoClicked([this]() { _handleUndoClicked(); });
    _gameManager.reset();
    _refreshView();
}

void GameController::_handleStockClicked()
{
    if (_view == nullptr || _isAnimating)
    {
        return;
    }

    MoveAction action{};
    if (!_gameManager.cycleHandTop(action))
    {
        return;
    }

    _isAnimating = true;
    _view->setInteractionEnabled(false);
    _view->concealCard(action.movedCard.id);
    _refreshView();
    _animateMove(action, _view->stockTopPosition(), _view->handCardPosition());
}

void GameController::_handleTableauClicked(std::size_t columnIndex)
{
    if (_view == nullptr || _isAnimating)
    {
        return;
    }

    MoveAction action{};
    if (!_gameManager.matchTableauTop(columnIndex, action))
    {
        return;
    }

    _isAnimating = true;
    _view->setInteractionEnabled(false);
    _view->concealCard(action.movedCard.id);
    _refreshView();
    const std::size_t sourceDepth = _gameManager.snapshot().tableau[columnIndex].size();
    _animateMove(action, _view->tableauCardPosition(columnIndex, sourceDepth), _view->handCardPosition());
}

void GameController::_handleUndoClicked()
{
    if (_view == nullptr || _isAnimating || !_gameManager.canUndo())
    {
        return;
    }

    MoveAction action{};
    if (!_gameManager.peekUndoAction(action))
    {
        return;
    }

    _isAnimating = true;
    _view->setInteractionEnabled(false);
    _view->concealCard(action.movedCard.id);
    _refreshView();

    Vec2 from = _view->handCardPosition();
    Vec2 to = _view->handCardPosition();
    if (action.type == MoveType::CycleHand)
    {
        to = _view->stockUndoPosition(action.previousStockIndex);
    }
    else
    {
        to = _view->tableauUndoPosition(static_cast<std::size_t>(action.sourceColumn));
    }

    _view->playMoveAnimation(action.movedCard, from, to, [this, cardId = action.movedCard.id]() {
        _gameManager.undoLastMove();
        _view->revealCard(cardId);
        _isAnimating = false;
        _view->setInteractionEnabled(true);
        _refreshView();
    });
}

void GameController::_refreshView()
{
    if (_view == nullptr)
    {
        return;
    }

    _view->render(_gameManager.snapshot());
}

void GameController::_animateMove(const MoveAction& action, const Vec2& from, const Vec2& to)
{
    if (_view == nullptr)
    {
        return;
    }

    _view->playMoveAnimation(action.movedCard, from, to, [this, cardId = action.movedCard.id]() {
        _view->revealCard(cardId);
        _isAnimating = false;
        _view->setInteractionEnabled(true);
        _refreshView();
    });
}
