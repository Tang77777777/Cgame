#include "views/GameScene.h"

#include "services/LayoutService.h"
#include "views/GameSceneConstants.h"

USING_NS_CC;

using namespace GameSceneConstants;

void GameScene::_handleTap(const Vec2& worldPoint)
{
    if (_hitUndoButton(worldPoint))
    {
        // 撤销栈为空时，视图层直接不派发回调，达到“禁用按钮”的效果。
        if (_lastState.canUndo && _onUndoClicked)
        {
            _onUndoClicked();
        }
        return;
    }

    if (_hitStockArea(worldPoint))
    {
        // 待翻堆为空时不响应点击，避免“点了没反应”的误解。
        if (!_lastState.stock.empty() && _onStockClicked)
        {
            _onStockClicked();
        }
        return;
    }

    const int columnIndex = _hitTableauColumn(worldPoint);
    if (columnIndex >= 0 && _onTableauClicked)
    {
        _onTableauClicked(static_cast<std::size_t>(columnIndex));
    }
}

bool GameScene::_hitUndoButton(const Vec2& point) const
{
    if (_undoBackground == nullptr)
    {
        return false;
    }

    // 注意：getBoundingBox() 返回的是“父节点坐标系”下的矩形；触摸点是世界坐标。
    // 必须先把触摸点换到同一坐标系，否则会出现“偶发点不到/需要多次点击”的体验问题。
    const auto parent = _undoBackground->getParent();
    const Vec2 localPoint = parent ? parent->convertToNodeSpace(point) : point;

    Rect rect = _undoBackground->getBoundingBox();
    constexpr float kHitPadding = 10.0f;
    rect.origin.x -= kHitPadding;
    rect.origin.y -= kHitPadding;
    rect.size.width += kHitPadding * 2.0f;
    rect.size.height += kHitPadding * 2.0f;
    return rect.containsPoint(localPoint);
}

bool GameScene::_hitStockArea(const Vec2& point) const
{
    return LayoutService::stockHitRect().containsPoint(point);
}

int GameScene::_hitTableauColumn(const Vec2& point) const
{
    std::size_t column = 0;
    for (; column < _lastState.tableau.size(); ++column)
    {
        if (_lastState.tableau[column].empty())
        {
            continue;
        }

        const Vec2 topPosition = tableauCardPosition(column, _lastState.tableau[column].size() - 1);
        // 命中检测必须与“摆放坐标系”一致：当前卡牌节点用左下角作为坐标基准。
        const Rect rect(topPosition.x, topPosition.y, kCardWidth, kCardHeight);
        if (rect.containsPoint(point))
        {
            return static_cast<int>(column);
        }
    }

    return -1;
}
