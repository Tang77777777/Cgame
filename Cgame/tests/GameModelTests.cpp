#include "managers/GameManager.h"
#include "services/CardRulesService.h"

#include <cstdlib>
#include <iostream>

static void require(bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << "Test failure: " << message << std::endl;
        std::exit(1);
    }
}

int main()
{
    require(!CardRulesService::areAdjacentFaces(1, 13), "Ace and King do not wrap in the chosen rule");
    require(CardRulesService::areAdjacentFaces(3, 4), "Adjacent faces should match");

    GameManager manager;
    manager.reset();

    auto initialState = manager.snapshot();
    require(initialState.handTop.face == 4, "Initial hand top should be 4");

    MoveAction action{};
    require(manager.cycleHandTop(action), "Cycling the hand should succeed");
    require(manager.snapshot().handTop.face == 1, "Cycle should bring the Ace on top");
    require(manager.canUndo(), "Undo stack should contain one action");
    require(manager.undoDepth() == 1, "Undo depth should be one after the first move");

    require(!manager.matchTableauTop(0, action), "Column 0 top 3 should not match Ace");
    require(manager.matchTableauTop(1, action), "Column 1 top 2 should match Ace");
    require(manager.snapshot().handTop.face == 2, "Matching should move the tableau card to hand top");

    std::string serialized = manager.serialize();
    GameManager restored;
    require(restored.deserialize(serialized), "Serialized state should round-trip");
    require(restored.snapshot().handTop.face == 2, "Deserialization should preserve hand top");

    require(manager.undoLastMove(), "Undo should revert the tableau match");
    require(manager.snapshot().handTop.face == 1, "Undo should restore the previous hand top");
    require(manager.snapshot().tableau[1].back().face == 2, "Undo should restore the removed tableau card");

    require(manager.undoLastMove(), "Undo should revert the cycle move");
    require(manager.snapshot().handTop.face == 4, "Undo should restore the original hand top");
    require(manager.undoDepth() == 0, "Undo depth should be zero after both reversions");
    require(!manager.canUndo(), "Undo stack should be empty after two reversions");

    std::cout << "All GameManager tests passed." << std::endl;
    return 0;
}
