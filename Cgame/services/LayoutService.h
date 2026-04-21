#pragma once

#include "cocos2d.h"

#include <cstddef>

/**
 * services 层：无状态的布局计算服务。
 *
 * 职责：
 * - 把“逻辑索引”（牌堆、层级）映射到“屏幕坐标/命中区域”
 * - 不持有任何运行时数据，便于测试与复用
 */
class LayoutService
{
public:
    /**
     * 获取桌面牌区左右两堆的起始坐标（以卡牌左下角为基准）。
     *
     * @param pileIndex 0=左堆，1=右堆（其他值会取模）
     * @return 起始坐标
     */
    static cocos2d::Vec2 tableauPileOrigin(std::size_t pileIndex);

    /**
     * 获取桌面牌区中某张牌的位置（从堆顶开始计数）。
     *
     * 说明：
     * - cardIndexFromTop = 0 表示最上方那张（被遮挡最多）
     * - 数值越大越靠下，视觉上越“靠近玩家”，也是“可交互顶部牌”的候选
     *
     * @param pileIndex 0=左堆，1=右堆
     * @param cardIndexFromTop 从堆顶开始的索引
     * @return 坐标
     */
    static cocos2d::Vec2 tableauCardPosition(std::size_t pileIndex, std::size_t cardIndexFromTop);

    /**
     * 获取待翻堆顶部牌的坐标。
     *
     * @return 坐标
     */
    static cocos2d::Vec2 stockTopPosition();

    /**
     * 获取待翻堆中某一层背面牌的坐标（从顶部开始）。
     *
     * @param depthFromTop 0=顶部
     * @return 坐标
     */
    static cocos2d::Vec2 stockCardPosition(std::size_t depthFromTop);

    /**
     * 获取手牌区“当前顶部牌”的坐标。
     *
     * @return 坐标
     */
    static cocos2d::Vec2 handCardPosition();

    /**
     * 获取回退按钮中心点坐标。
     *
     * @return 坐标
     */
    static cocos2d::Vec2 undoButtonCenter();

    /**
     * 获取待翻堆的命中区域。
     *
     * @return Rect（与 GameScene 使用的坐标系一致）
     */
    static cocos2d::Rect stockHitRect();
};

