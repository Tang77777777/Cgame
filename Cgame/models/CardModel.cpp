#include "CardModel.h"

#include <cassert>
#include <sstream>

namespace
{
CardSuit parseSuit(int value)
{
    switch (value)
    {
    case 1:
        return CardSuit::Diamonds;
    case 2:
        return CardSuit::Hearts;
    case 3:
        return CardSuit::Spades;
    default:
        return CardSuit::Clubs;
    }
}

void writeCard(std::ostream& out, const Card& card)
{
    out << card.id << ' ' << card.face << ' ' << static_cast<int>(card.suit);
}

bool readCard(std::istream& in, Card& card)
{
    int suitValue = 0;
    if (!(in >> card.id >> card.face >> suitValue))
    {
        return false;
    }
    card.suit = parseSuit(suitValue);
    return true;
}
struct CardModelParsed
{
    std::size_t stockIndex = 0;
    bool hasHandTop = false;
    int nextCardId = 1;
    std::vector<std::vector<Card>> tableau;
    std::vector<Card> stock;
    Card handTop{};
};

bool readHeader(std::istream& in, CardModelParsed& out)
{
    int hasHandTopValue = 0;
    if (!(in >> out.stockIndex >> hasHandTopValue >> out.nextCardId))
    {
        return false;
    }
    out.hasHandTop = hasHandTopValue != 0;
    return true;
}

bool readTableau(std::istream& in, std::vector<std::vector<Card>>& outTableau)
{
    std::size_t tableauSize = 0;
    if (!(in >> tableauSize))
    {
        return false;
    }

    outTableau.clear();
    outTableau.resize(tableauSize);
    for (std::size_t column = 0; column < tableauSize; ++column)
    {
        std::size_t columnSize = 0;
        if (!(in >> columnSize))
        {
            return false;
        }

        outTableau[column].clear();
        outTableau[column].reserve(columnSize);
        for (std::size_t index = 0; index < columnSize; ++index)
        {
            Card card{};
            if (!readCard(in, card))
            {
                return false;
            }
            outTableau[column].push_back(card);
        }
    }

    return true;
}

bool readStock(std::istream& in, std::vector<Card>& outStock)
{
    std::size_t stockSize = 0;
    if (!(in >> stockSize))
    {
        return false;
    }

    outStock.clear();
    outStock.reserve(stockSize);
    for (std::size_t index = 0; index < stockSize; ++index)
    {
        Card card{};
        if (!readCard(in, card))
        {
            return false;
        }
        outStock.push_back(card);
    }

    return true;
}
} // 匿名命名空间

const std::vector<std::vector<Card>>& CardModel::tableau() const
{
    return _tableau;
}

const std::vector<Card>& CardModel::stock() const
{
    return _stock;
}

const Card& CardModel::handTop() const
{
    return _handTop;
}

bool CardModel::hasHandTop() const
{
    return _hasHandTop;
}

std::size_t CardModel::stockIndex() const
{
    // 有限牌堆不再使用“循环游标”，保留接口仅为兼容快照中的旧字段。
    return 0;
}

int CardModel::nextCardId() const
{
    return _nextCardId;
}

void CardModel::reset()
{
    _tableau.clear();
    _stock.clear();
    _hasHandTop = false;
    _stockIndex = 0;
    _nextCardId = 1;

    _tableau = {
        {_makeCard(13, CardSuit::Clubs), _makeCard(9, CardSuit::Spades), _makeCard(3, CardSuit::Clubs)},
        {_makeCard(7, CardSuit::Hearts), _makeCard(5, CardSuit::Clubs), _makeCard(2, CardSuit::Spades)},
    };

    _stock = {
        _makeCard(6, CardSuit::Spades),
        _makeCard(3, CardSuit::Clubs),
        _makeCard(1, CardSuit::Hearts),
    };

    _handTop = _makeCard(4, CardSuit::Spades);
    _hasHandTop = true;
}

void CardModel::setHandTop(const Card& card)
{
    _handTop = card;
}

void CardModel::setHasHandTop(bool hasHandTop)
{
    _hasHandTop = hasHandTop;
}

void CardModel::setStockIndex(std::size_t stockIndex)
{
    (void)stockIndex;
}

bool CardModel::popStockTop(Card& card)
{
    if (_stock.empty())
    {
        return false;
    }

    card = _stock.back();
    _stock.pop_back();
    return true;
}

void CardModel::pushStockTop(const Card& card)
{
    _stock.push_back(card);
}

void CardModel::popTableauTop(std::size_t columnIndex)
{
    assert(columnIndex < _tableau.size() && !_tableau[columnIndex].empty());
    _tableau[columnIndex].pop_back();
}

void CardModel::pushTableauTop(std::size_t columnIndex, const Card& card)
{
    assert(columnIndex < _tableau.size());
    _tableau[columnIndex].push_back(card);
}

std::string CardModel::serialize() const
{
    std::ostringstream out;
    out << _stockIndex << ' ' << _hasHandTop << ' ' << _nextCardId << '\n';
    out << _tableau.size() << '\n';
    for (const auto& column : _tableau)
    {
        out << column.size();
        for (const auto& card : column)
        {
            out << ' ';
            writeCard(out, card);
        }
        out << '\n';
    }

    out << _stock.size() << '\n';
    for (const auto& card : _stock)
    {
        writeCard(out, card);
        out << '\n';
    }

    out << _handTop.id << ' ' << _handTop.face << ' ' << static_cast<int>(_handTop.suit) << '\n';
    return out.str();
}

bool CardModel::deserialize(const std::string& data)
{
    std::istringstream input(data);
    CardModelParsed parsed{};
    if (!readHeader(input, parsed))
    {
        return false;
    }
    if (!readTableau(input, parsed.tableau))
    {
        return false;
    }
    if (!readStock(input, parsed.stock))
    {
        return false;
    }
    if (!readCard(input, parsed.handTop))
    {
        return false;
    }

    // 解析成功后再整体替换，避免部分失败时污染已有状态。
    _stockIndex = parsed.stockIndex;
    _hasHandTop = parsed.hasHandTop;
    _nextCardId = parsed.nextCardId;
    _tableau = std::move(parsed.tableau);
    _stock = std::move(parsed.stock);
    _handTop = parsed.handTop;
    return true;
}

Card CardModel::_makeCard(int face, CardSuit suit)
{
    return Card{_nextCardId++, face, suit};
}
