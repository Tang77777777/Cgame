#include "views/GameScene.h"

#include "services/CardRulesService.h"
#include "views/GameSceneConstants.h"

#include <array>

USING_NS_CC;

using namespace GameSceneConstants;

void GameScene::_preloadTextures()
{
    auto cache = Director::getInstance()->getTextureCache();
    cache->addImage("card_general.png");

    const std::array<std::string, 4> suits = {"suits/club.png", "suits/diamond.png", "suits/heart.png", "suits/spade.png"};
    for (const auto& path : suits)
    {
        cache->addImage(path);
    }

    // 预加载红/黑两套点数纹理（大/小），避免首次展示某张点数时卡顿。
    int face = 1;
    for (; face <= 13; ++face)
    {
        const std::string label = CardRulesService::faceLabel(face);
        for (const auto& color : {"red", "black"})
        {
            cache->addImage(std::string("number/big_") + color + "_" + label + ".png");
            cache->addImage(std::string("number/small_") + color + "_" + label + ".png");
        }
    }
}

Node* GameScene::_createFaceCardNode(const Card& card)
{
    auto node = Node::create();
    node->setContentSize(Size(kCardWidth, kCardHeight));

    auto base = Sprite::create("card_general.png");
    base->setPosition(kCardWidth / 2.0f, kCardHeight / 2.0f);
    base->setScaleX(kCardWidth / base->getContentSize().width);
    base->setScaleY(kCardHeight / base->getContentSize().height);
    node->addChild(base);

    auto smallRank = Sprite::create(CardRulesService::rankAssetPath(card, false));
    smallRank->setAnchorPoint(Vec2(0.0f, 1.0f));
    smallRank->setPosition(8.0f, kCardHeight - 8.0f);
    smallRank->setScale(0.60f);
    smallRank->setTag(kFaceTagSmallRank);
    node->addChild(smallRank);

    auto suit = Sprite::create(CardRulesService::suitAssetPath(card.suit));
    suit->setAnchorPoint(Vec2(1.0f, 1.0f));
    suit->setPosition(kCardWidth - 8.0f, kCardHeight - 8.0f);
    suit->setScale(0.45f);
    suit->setTag(kFaceTagSuit);
    node->addChild(suit);

    auto bigRank = Sprite::create(CardRulesService::rankAssetPath(card, true));
    bigRank->setAnchorPoint(Vec2(0.5f, 0.5f));
    bigRank->setPosition(kCardWidth / 2.0f, kCardHeight / 2.0f);
    bigRank->setScale(0.88f);
    bigRank->setTag(kFaceTagBigRank);
    node->addChild(bigRank);

    return node;
}

Node* GameScene::_getOrCreatePooledFaceNode(int cardId)
{
    auto it = _pooledFaceNodes.find(cardId);
    if (it != _pooledFaceNodes.end() && it->second != nullptr)
    {
        return it->second;
    }

    // 对象池：首次创建用占位数据生成节点，真正显示前会再按卡牌数据替换纹理。
    Card placeholder;
    placeholder.id = cardId;
    placeholder.face = 1;
    placeholder.suit = CardSuit::Clubs;
    auto node = _createFaceCardNode(placeholder);
    node->setVisible(false);
    _cardLayer->addChild(node);
    _pooledFaceNodes[cardId] = node;
    return node;
}

void GameScene::_updatePooledFaceNode(Node* node, const Card& card)
{
    if (node == nullptr)
    {
        return;
    }

    auto smallRank = dynamic_cast<Sprite*>(node->getChildByTag(kFaceTagSmallRank));
    auto suit = dynamic_cast<Sprite*>(node->getChildByTag(kFaceTagSuit));
    auto bigRank = dynamic_cast<Sprite*>(node->getChildByTag(kFaceTagBigRank));
    if (smallRank)
    {
        smallRank->setTexture(CardRulesService::rankAssetPath(card, false));
    }
    if (suit)
    {
        suit->setTexture(CardRulesService::suitAssetPath(card.suit));
    }
    if (bigRank)
    {
        bigRank->setTexture(CardRulesService::rankAssetPath(card, true));
    }
}

Node* GameScene::_createBackCardNode()
{
    auto node = Node::create();
    node->setContentSize(Size(kCardWidth, kCardHeight));

    auto base = Sprite::create("card_general.png");
    base->setColor(Color3B(150, 150, 170));
    base->setOpacity(200);
    base->setPosition(kCardWidth / 2.0f, kCardHeight / 2.0f);
    base->setScaleX(kCardWidth / base->getContentSize().width);
    base->setScaleY(kCardHeight / base->getContentSize().height);
    node->addChild(base);

    return node;
}

Node* GameScene::_getOrCreatePooledBackNode(std::size_t depth)
{
    if (depth < _pooledBackNodes.size() && _pooledBackNodes[depth] != nullptr)
    {
        return _pooledBackNodes[depth];
    }

    if (depth >= _pooledBackNodes.size())
    {
        _pooledBackNodes.resize(depth + 1, nullptr);
    }

    auto node = _createBackCardNode();
    node->setVisible(false);
    _cardLayer->addChild(node);
    _pooledBackNodes[depth] = node;
    return node;
}
