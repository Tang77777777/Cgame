#pragma once

#include "models/GameState.h"

#include "cocos2d.h"

#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class GameController;

/**
 * views 层：纯 UI 场景（不直接修改业务数据）。
 *
 * 职责：
 * - 根据 GameState 快照渲染桌面区、手牌区、回退按钮
 * - 通过回调把点击事件上报给 Controller
 * - 播放位移动画，并在动画期间屏蔽输入，避免状态竞争
 */
class GameScene : public cocos2d::Scene
{
public:
    /** 创建场景对象。 */
    static cocos2d::Scene* createScene();

    /** 初始化界面。 */
    bool init() override;

    /** 释放场景持有的控制器对象。 */
    ~GameScene() override;

    CREATE_FUNC(GameScene);

    /** 注册待翻堆点击回调。 */
    void setOnStockClicked(std::function<void()> callback);

    /** 注册桌面牌堆点击回调（参数为 pileIndex：0=左堆，1=右堆）。 */
    void setOnTableauClicked(std::function<void(std::size_t)> callback);

    /** 注册回退按钮点击回调。 */
    void setOnUndoClicked(std::function<void()> callback);

    /**
     * 启用/禁用交互输入（通常在动画期间禁用）。
     *
     * @param enabled 是否启用
     */
    void setInteractionEnabled(bool enabled);

    /**
     * 根据快照渲染整个界面（不包含动画节点）。
     *
     * @param state 游戏快照
     */
    void render(const GameState& state);

    /**
     * 播放卡牌位移动画（使用临时节点，不污染静态牌面层）。
     *
     * @param card 卡牌数据
     * @param from 起点
     * @param to 终点
     * @param onComplete 动画完成回调
     */
    void playMoveAnimation(const Card& card,
                           const cocos2d::Vec2& from,
                           const cocos2d::Vec2& to,
                           const std::function<void()>& onComplete);

    /**
     * 标记某张牌在动画期间“逻辑隐藏”，避免同一张牌同时被静态渲染和动画渲染两次。
     *
     * @param cardId 运行时卡牌编号
     */
    void concealCard(int cardId);

    /** 取消隐藏标记，使该牌重新参与静态渲染。 */
    void revealCard(int cardId);

    /** 获取待翻堆中某一层（从顶部开始）的坐标。 */
    cocos2d::Vec2 stockCardPosition(std::size_t depth) const;

    /** 获取待翻堆顶部牌的坐标。 */
    cocos2d::Vec2 stockTopPosition() const;

    /** 获取手牌区顶部牌的坐标。 */
    cocos2d::Vec2 handCardPosition() const;

    /** 获取桌面牌区某堆某层（从堆顶开始）的坐标。 */
    cocos2d::Vec2 tableauCardPosition(std::size_t columnIndex, std::size_t depth) const;

    /** 获取撤销翻牌时回到待翻堆的目标位置（兼容旧接口，当前不使用 stockIndex）。 */
    cocos2d::Vec2 stockUndoPosition(std::size_t stockIndex) const;

    /** 获取撤销匹配时回到桌面堆的目标位置。 */
    cocos2d::Vec2 tableauUndoPosition(std::size_t columnIndex) const;

private:
    /** 根据当前快照刷新静态牌面（不包含动画节点）。 */
    void _refreshBoard();

    /** 隐藏所有对象池节点（避免频繁销毁/创建导致卡顿）。 */
    void _hidePooledNodes();

    /** 渲染桌面牌区。 */
    void _renderTableau();

    /** 渲染待翻堆（背面堆叠提示）。 */
    void _renderStock();

    /** 渲染手牌区顶部牌（匹配终点）。 */
    void _renderHandTop();

    /**
     * 初始化背景层（上方桌面区/下方手牌区底色）。
     *
     * @param visibleSize 可视尺寸
     * @param origin 可视原点
     */
    void _setupBackground(const cocos2d::Size& visibleSize, const cocos2d::Vec2& origin);

    /**
     * 初始化回退按钮（背景 + 文本）。
     *
     * @param origin 可视原点
     */
    void _setupUndoButton(const cocos2d::Vec2& origin);

    /** 初始化触摸监听。 */
    void _setupTouchListener();

    /** 初始化控制器并完成绑定。 */
    void _setupController();

    /** 预加载纹理，避免首次点击/首次展示时触发磁盘读取造成卡顿。 */
    void _preloadTextures();

    /**
     * 统一处理一次点击抬起事件（入口）。
     *
     * @param worldPoint 世界坐标
     */
    void _handleTap(const cocos2d::Vec2& worldPoint);

    /** 判断是否点击到回退按钮。 */
    bool _hitUndoButton(const cocos2d::Vec2& point) const;

    /** 判断是否点击到待翻堆区域。 */
    bool _hitStockArea(const cocos2d::Vec2& point) const;

    /**
     * 命中桌面牌区的堆索引。
     *
     * 规则：
     * - 只有每堆“视觉最下方、最完整”的那张牌才允许交互
     *
     * @return pileIndex；未命中返回 -1
     */
    int _hitTableauColumn(const cocos2d::Vec2& point) const;

    /**
     * 创建一张正面牌的可视节点（三元素布局）：
     * - 左上：小号点数（绝对定位）
     * - 右上：花色（绝对定位）
     * - 中间：大号点数（居中）
     */
    cocos2d::Node* _createFaceCardNode(const Card& card);

    /** 从对象池获取/创建正面牌节点。 */
    cocos2d::Node* _getOrCreatePooledFaceNode(int cardId);

    /** 更新对象池节点的纹理，使其匹配 card 数据。 */
    void _updatePooledFaceNode(cocos2d::Node* node, const Card& card);

    /** 创建背面牌节点（待翻堆显示用）。 */
    cocos2d::Node* _createBackCardNode();

    /** 从对象池获取/创建背面牌节点。 */
    cocos2d::Node* _getOrCreatePooledBackNode(std::size_t depth);

    /** 刷新 HUD（当前仅控制回退按钮的可用状态，不显示其它文案）。 */
    void _refreshHud(const GameState& state);

    /** 控制器对象（由 Scene 负责生命周期）。 */
    GameController* _controller = nullptr;
    /** 静态牌面层。 */
    cocos2d::Node* _cardLayer = nullptr;
    /** 动画覆盖层（只放临时移动节点）。 */
    cocos2d::Node* _overlayLayer = nullptr;

    /** 回退按钮背景。 */
    cocos2d::LayerColor* _undoBackground = nullptr;
    /** 回退按钮文字。 */
    cocos2d::Label* _undoLabel = nullptr;
    /** 预留 HUD 文本对象（按需求不显示）。 */
    cocos2d::Label* _hudLabel = nullptr;

    /** 输入开关：动画期间关闭，避免重入。 */
    bool _inputEnabled = true;

    /** 最近一次渲染的快照（用于命中检测等）。 */
    GameState _lastState;

    /** 动画期间需要逻辑隐藏的牌 id 集合。 */
    std::unordered_set<int> _hiddenCardIds;

    /** 正面牌节点对象池：key=cardId。 */
    std::unordered_map<int, cocos2d::Node*> _pooledFaceNodes;
    /** 背面牌节点对象池：按深度索引。 */
    std::vector<cocos2d::Node*> _pooledBackNodes;

    /** 待翻堆点击回调。 */
    std::function<void()> _onStockClicked;
    /** 桌面牌堆点击回调。 */
    std::function<void(std::size_t)> _onTableauClicked;
    /** 回退点击回调。 */
    std::function<void()> _onUndoClicked;
};

