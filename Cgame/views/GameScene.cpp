#include "GameScene.h"

#include "controllers/GameController.h"
#include "services/LayoutService.h"
#include "views/GameSceneConstants.h"

USING_NS_CC;

using namespace GameSceneConstants;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

GameScene::~GameScene()
{
    delete _controller;
    _controller = nullptr;
}

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    _preloadTextures();

    auto visibleSize = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();

    _setupBackground(visibleSize, origin);

    _cardLayer = Node::create();
    addChild(_cardLayer, 1);

    _overlayLayer = Node::create();
    addChild(_overlayLayer, 3);

    // 按需求：界面除“回退”按钮外不显示任何文字。
    _setupUndoButton(origin);
    _setupTouchListener();
    _setupController();
    return true;
}

void GameScene::_setupBackground(const Size& visibleSize, const Vec2& origin)
{
    auto boardLayer = LayerColor::create(Color4B(161, 124, 72, 255), visibleSize.width, kBoardHeight);
    boardLayer->setAnchorPoint(Vec2::ZERO);
    boardLayer->setPosition(origin.x, origin.y + kHandHeight);
    addChild(boardLayer, 0);

    auto handLayer = LayerColor::create(Color4B(116, 12, 127, 255), visibleSize.width, kHandHeight);
    handLayer->setAnchorPoint(Vec2::ZERO);
    handLayer->setPosition(origin);
    addChild(handLayer, 0);
}

void GameScene::_setupUndoButton(const Vec2& origin)
{
    _undoBackground = LayerColor::create(Color4B(70, 70, 70, 220), kUndoButtonWidth, kUndoButtonHeight);
    // 关键点：颜色层默认忽略锚点，会导致“视觉按钮位置”和“点击命中区域”错位。
    // 启用锚点后再用包围盒命中，保证在分辨率缩放下仍然稳定。
    _undoBackground->setIgnoreAnchorPointForPosition(false);
    _undoBackground->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    _undoBackground->setPosition(origin.x + LayoutService::undoButtonCenter().x, origin.y + LayoutService::undoButtonCenter().y);
    addChild(_undoBackground, 2);

    // 使用更稳的中文字体，避免部分环境下出现缺字。
    _undoLabel = Label::createWithSystemFont("回退", "Microsoft YaHei", 30);
    _undoLabel->setPosition(_undoBackground->getContentSize().width / 2.0f, _undoBackground->getContentSize().height / 2.0f);
    _undoBackground->addChild(_undoLabel, 1);
}

void GameScene::_setupTouchListener()
{
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [](Touch*, Event*) { return true; };
    listener->onTouchEnded = [this](Touch* touch, Event*) {
        if (!_inputEnabled)
        {
            return;
        }
        _handleTap(touch->getLocation());
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void GameScene::_setupController()
{
    _controller = new GameController();
    _controller->attachView(this);
}

void GameScene::setOnStockClicked(std::function<void()> callback)
{
    _onStockClicked = std::move(callback);
}

void GameScene::setOnTableauClicked(std::function<void(std::size_t)> callback)
{
    _onTableauClicked = std::move(callback);
}

void GameScene::setOnUndoClicked(std::function<void()> callback)
{
    _onUndoClicked = std::move(callback);
}

void GameScene::setInteractionEnabled(bool enabled)
{
    _inputEnabled = enabled;
}

void GameScene::render(const GameState& state)
{
    _lastState = state;
    _refreshBoard();
}

void GameScene::playMoveAnimation(const Card& card, const Vec2& from, const Vec2& to, const std::function<void()>& onComplete)
{
    auto movingCard = _createFaceCardNode(card);
    movingCard->setPosition(from);
    _overlayLayer->addChild(movingCard, 1000);

    auto move = EaseSineInOut::create(MoveTo::create(0.20f, to));
    auto scale = EaseSineInOut::create(ScaleTo::create(0.20f, 1.04f));
    movingCard->runAction(Sequence::create(Spawn::create(move, scale, nullptr), CallFunc::create([this, movingCard, onComplete]() {
        movingCard->removeFromParent();
        onComplete();
    }), nullptr));
}

void GameScene::concealCard(int cardId)
{
    _hiddenCardIds.insert(cardId);
}

void GameScene::revealCard(int cardId)
{
    _hiddenCardIds.erase(cardId);
}

Vec2 GameScene::stockCardPosition(std::size_t depth) const
{
    return LayoutService::stockCardPosition(depth);
}

Vec2 GameScene::stockTopPosition() const
{
    return LayoutService::stockTopPosition();
}

Vec2 GameScene::handCardPosition() const
{
    return LayoutService::handCardPosition();
}

Vec2 GameScene::tableauCardPosition(std::size_t columnIndex, std::size_t depth) const
{
    return LayoutService::tableauCardPosition(columnIndex, depth);
}

Vec2 GameScene::stockUndoPosition(std::size_t stockIndex) const
{
    (void)stockIndex;
    return LayoutService::stockCardPosition(0);
}

Vec2 GameScene::tableauUndoPosition(std::size_t columnIndex) const
{
    return LayoutService::tableauCardPosition(columnIndex, _lastState.tableau[columnIndex].size());
}
