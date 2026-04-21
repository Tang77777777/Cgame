#include "LayoutService.h"

namespace
{
// 桌面牌区：左右两堆的起始点（以卡牌左下角为基准）
constexpr float kTableauPileStartX[] = {300.0f, 780.0f};
constexpr float kTableauPileStartY = 1600.0f;

// 关键：阶梯式堆叠算法（每张牌相对上一张向下偏移 120px）
constexpr float kTableauCardStepY = 120.0f;

// 手牌区：左侧为待翻堆（背面/堆叠提示），右侧为当前顶部牌（匹配终点）
const cocos2d::Vec2 kStockBasePos{240.0f, 150.0f};
const cocos2d::Vec2 kHandPos{470.0f, 150.0f};
const cocos2d::Vec2 kUndoButtonCenter{900.0f, 290.0f};

// 待翻堆命中区域：做大一点，避免玩家需要精确点到某一张背面牌
const cocos2d::Rect kStockHitRect{kStockBasePos.x - 40.0f, kStockBasePos.y - 30.0f, 320.0f, 340.0f};
} // namespace

cocos2d::Vec2 LayoutService::tableauPileOrigin(std::size_t pileIndex)
{
    const std::size_t safeIndex = pileIndex % 2;
    return cocos2d::Vec2(kTableauPileStartX[safeIndex], kTableauPileStartY);
}

cocos2d::Vec2 LayoutService::tableauCardPosition(std::size_t pileIndex, std::size_t cardIndexFromTop)
{
    const cocos2d::Vec2 origin = tableauPileOrigin(pileIndex);
    return cocos2d::Vec2(origin.x, origin.y - static_cast<float>(cardIndexFromTop) * kTableauCardStepY);
}

cocos2d::Vec2 LayoutService::stockTopPosition()
{
    return stockCardPosition(0);
}

cocos2d::Vec2 LayoutService::stockCardPosition(std::size_t depthFromTop)
{
    // 待翻堆：参考原型图做“水平叠放”，顶部牌在最右侧，后面的牌略微向左错位即可。
    const float offsetX = -30.0f * static_cast<float>(depthFromTop);
    const float offsetY = 0.0f;
    return cocos2d::Vec2(kStockBasePos.x + offsetX, kStockBasePos.y + offsetY);
}

cocos2d::Vec2 LayoutService::handCardPosition()
{
    return kHandPos;
}

cocos2d::Vec2 LayoutService::undoButtonCenter()
{
    return kUndoButtonCenter;
}

cocos2d::Rect LayoutService::stockHitRect()
{
    return kStockHitRect;
}
