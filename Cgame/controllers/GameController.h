#pragma once

#include "managers/GameManager.h"

#include "cocos2d.h"

#include <cstddef>

class GameScene;

/**
 * controllers 层：游戏主控制器。
 *
 * 职责：
 * - 绑定 View 回调，接收用户输入（翻牌、匹配、回退）
 * - 调用 managers 层更新 Model，并驱动 View 播放动画
 * - 动画期间屏蔽输入，保证一次交互只产生一次状态变更
 */
class GameController
{
public:
    /**
     * 绑定到具体的视图对象，并注册各类点击回调。
     *
     * @param view 视图对象（生命周期由 Scene 管理）
     */
    void attachView(GameScene* view);

private:
    /** 处理待翻堆点击（翻到手牌顶部）。 */
    void _handleStockClicked();

    /**
     * 处理桌面牌点击（满足规则则匹配到手牌顶部）。
     *
     * @param columnIndex 左右两堆的索引（0/1）
     */
    void _handleTableauClicked(std::size_t columnIndex);

    /** 处理回退点击（撤销最近一步）。 */
    void _handleUndoClicked();

    /** 用当前快照刷新界面（不包含动画节点）。 */
    void _refreshView();

    /**
     * 播放一次位移动画（正向移动）。
     *
     * @param action 本次动作记录
     * @param from 起点
     * @param to 终点
     */
    void _animateMove(const MoveAction& action, const cocos2d::Vec2& from, const cocos2d::Vec2& to);

    /** managers 层：持有运行时数据并提供业务操作（禁止单例）。 */
    GameManager _gameManager;
    /** 当前绑定的视图对象（由 GameScene 创建并持有）。 */
    GameScene* _view = nullptr;
    /** 动画进行中标志，避免多次点击导致重入。 */
    bool _isAnimating = false;
};

