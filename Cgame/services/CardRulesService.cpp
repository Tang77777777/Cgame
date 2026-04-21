#include "CardRulesService.h"

#include <cstdlib>

bool CardRulesService::areAdjacentFaces(int lhs, int rhs)
{
    return std::abs(lhs - rhs) == 1;
}

std::string CardRulesService::faceLabel(int face)
{
    switch (face)
    {
    case 1:
        return "A";
    case 11:
        return "J";
    case 12:
        return "Q";
    case 13:
        return "K";
    default:
        return std::to_string(face);
    }
}

std::string CardRulesService::suitColor(CardSuit suit)
{
    return (suit == CardSuit::Hearts || suit == CardSuit::Diamonds) ? "red" : "black";
}

std::string CardRulesService::suitAssetPath(CardSuit suit)
{
    switch (suit)
    {
    case CardSuit::Clubs:
        return "suits/club.png";
    case CardSuit::Diamonds:
        return "suits/diamond.png";
    case CardSuit::Hearts:
        return "suits/heart.png";
    case CardSuit::Spades:
    default:
        return "suits/spade.png";
    }
}

std::string CardRulesService::rankAssetPath(const Card& card, bool big)
{
    return std::string("number/") + (big ? "big_" : "small_") + suitColor(card.suit) + "_" + faceLabel(card.face) + ".png";
}

bool CardRulesService::canMatch(const Card& tableauTop, const Card& handTop)
{
    return areAdjacentFaces(tableauTop.face, handTop.face);
}
