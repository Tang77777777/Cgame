#pragma once

#include "configs/CardSuitType.h"

#include <cstddef>
#include <string>
#include <vector>

/**
 * models 层：卡牌运行时数据模型。
 *
 * 职责：
 * - 持有桌面两堆、待翻堆、手牌顶部等“状态数据”
 * - 提供序列化/反序列化能力（用于存档恢复）
 *
 * 约束：
 * - 不包含匹配规则等复杂业务校验（由 services 层负责）
 */
class CardModel
{
public:
    /** 重置为确定性的初始布局（便于面试验收与测试复现）。 */
    void reset();

    /**
     * 获取桌面牌区两堆数据。
     *
     * 约定：
     * - 每堆使用 vector 表示
     * - `back()` 为视觉上最下方、最完整、可交互的“顶部牌”
     */
    const std::vector<std::vector<Card>>& tableau() const;

    /**
     * 获取待翻堆数据。
     *
     * 约定：
     * - `back()` 为待翻堆顶部牌
     */
    const std::vector<Card>& stock() const;

    /** 获取手牌区当前顶部牌（匹配终点）。 */
    const Card& handTop() const;

    /** 当前是否存在手牌顶部牌。 */
    bool hasHandTop() const;

    /**
     * 兼容旧“循环牌堆”接口：有限牌堆模式下恒为 0。
     *
     * @return 索引
     */
    std::size_t stockIndex() const;

    /** 获取下一张卡的运行时唯一编号（用于节点池 key）。 */
    int nextCardId() const;

    /** 设置手牌区顶部牌。 */
    void setHandTop(const Card& card);

    /** 设置是否存在手牌顶部牌。 */
    void setHasHandTop(bool hasHandTop);

    /** 兼容旧接口：有限牌堆模式下不使用。 */
    void setStockIndex(std::size_t stockIndex);

    /**
     * 弹出待翻堆顶部牌。
     *
     * @param card 输出参数：被弹出的牌
     * @return 是否成功（堆空则失败）
     */
    bool popStockTop(Card& card);

    /** 将一张牌压回待翻堆顶部（用于撤销翻牌）。 */
    void pushStockTop(const Card& card);

    /** 弹出指定桌面堆的顶部牌（视觉最下方那张）。 */
    void popTableauTop(std::size_t columnIndex);

    /** 将一张牌压回指定桌面堆顶部（用于撤销匹配）。 */
    void pushTableauTop(std::size_t columnIndex, const Card& card);

    /**
     * 序列化为纯文本（便于调试/验收）。
     *
     * @return 序列化结果
     */
    std::string serialize() const;

    /**
     * 从纯文本反序列化恢复。
     *
     * @param data 序列化数据
     * @return 是否成功
     */
    bool deserialize(const std::string& data);

private:
    /** 创建一张带唯一编号的卡牌。 */
    Card _makeCard(int face, CardSuit suit);

    /** 桌面牌区：两堆，`back()` 为视觉最下方/可交互的“顶部牌”。 */
    std::vector<std::vector<Card>> _tableau;
    /** 待翻堆：有限牌堆，`back()` 为顶部。 */
    std::vector<Card> _stock;
    /** 当前手牌区顶部牌。 */
    Card _handTop{};
    /** 是否存在手牌区顶部牌。 */
    bool _hasHandTop = false;
    /** 兼容旧逻辑的字段（有限牌堆模式下不使用）。 */
    std::size_t _stockIndex = 0;
    /** 下一张卡牌的运行时编号。 */
    int _nextCardId = 1;
};

