#include "views/GameScene.h"

#include "views/GameSceneConstants.h"

#include <algorithm>

USING_NS_CC;

using namespace GameSceneConstants;

void GameScene::_refreshBoard()
{
    // 先全隐藏，再按快照开启需要显示的节点，可以避免频繁销毁/创建造成卡顿。
    _hidePooledNodes();
    _renderTableau();
    _renderStock();
    _renderHandTop();
    _refreshHud(_lastState);
}

void GameScene::_hidePooledNodes()
{
    for (auto& kv : _pooledFaceNodes)
    {
        if (kv.second)
        {
            kv.second->setVisible(false);
        }
    }

    for (auto* node : _pooledBackNodes)
    {
        if (node)
        {
            node->setVisible(false);
        }
    }
}

void GameScene::_renderTableau()
{
    // 桌面牌区：按“从上到下”的索引渲染；层级也按索引递增，底部牌显示在最前面（可交互）。
    std::size_t column = 0;
    for (; column < _lastState.tableau.size(); ++column)
    {
        const std::size_t cardCount = _lastState.tableau[column].size();
        std::size_t i = 0;
        for (; i < cardCount; ++i)
        {
            const Card& card = _lastState.tableau[column][i];
            if (_hiddenCardIds.count(card.id) != 0)
            {
                continue;
            }

            auto node = _getOrCreatePooledFaceNode(card.id);
            _updatePooledFaceNode(node, card);
            node->setPosition(tableauCardPosition(column, i));
            node->setLocalZOrder(static_cast<int>(i));
            node->setVisible(true);
        }
    }
}

void GameScene::_renderStock()
{
    // 待翻堆：按原型图直接显示正面叠放即可（不需要背面遮挡表现）。
    if (_lastState.stock.empty())
    {
        return;
    }

    const std::size_t visibleCount = std::min<std::size_t>(2, _lastState.stock.size());
    for (std::size_t depthFromTop = 0; depthFromTop < visibleCount; ++depthFromTop)
    {
        const std::size_t index = _lastState.stock.size() - 1 - depthFromTop;
        const Card& card = _lastState.stock[index];
        if (_hiddenCardIds.count(card.id) != 0)
        {
            continue;
        }

        auto node = _getOrCreatePooledFaceNode(card.id);
        _updatePooledFaceNode(node, card);
        node->setPosition(stockCardPosition(depthFromTop));
        node->setLocalZOrder(static_cast<int>(200 - depthFromTop));
        node->setVisible(true);
    }
}

void GameScene::_renderHandTop()
{
    // 手牌顶部：始终在最上层。
    if (!_lastState.hasHandTop)
    {
        return;
    }
    if (_hiddenCardIds.count(_lastState.handTop.id) != 0)
    {
        return;
    }

    auto node = _getOrCreatePooledFaceNode(_lastState.handTop.id);
    _updatePooledFaceNode(node, _lastState.handTop);
    node->setPosition(handCardPosition());
    node->setLocalZOrder(2000);
    node->setVisible(true);
}

void GameScene::_refreshHud(const GameState& state)
{
    // 按需求：按钮文案固定为“回退”，仅通过变灰表达是否可用。
    if (_undoLabel)
    {
        _undoLabel->setString("回退");
    }
    _undoBackground->setColor(state.canUndo ? Color3B(66, 66, 66) : Color3B(110, 110, 110));
    _undoBackground->setOpacity(state.canUndo ? 220 : 130);
    if (_hudLabel)
    {
        _hudLabel->setVisible(false);
        _hudLabel->setString("");
    }
}
