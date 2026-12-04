#include "../src/CrossMeGame.h"
#include <cassert>
#include <iostream>

static void testArrayQueueFIFO() {
    ArrayQueue q;
    assert(q.isEmpty());
    assert(q.enqueue(Person(1, "A", false)));
    assert(q.enqueue(Person(2, "B", true)));
    assert(q.enqueue(Person(3, "C", false)));
    assert(q.size() == 3);

    Person p;
    assert(q.peek(p) && p.id == 1);
    assert(q.dequeue(p) && p.id == 1);
    assert(q.dequeue(p) && p.id == 2 && p.isHeavy);
    assert(q.size() == 1);

    // Test update and remove
    assert(q.updateById(3, "C_Updated", true));
    assert(q.findById(3, p) && p.name == "C_Updated" && p.isHeavy);
    assert(q.removeById(3, p) && p.id == 3);
    assert(q.isEmpty());
    std::cout << "[PASS] testArrayQueueFIFO\n";
}

static void testLinkedStackLIFO() {
    LinkedStack s;
    assert(s.isEmpty());
    s.push(Person(10, "X", false));
    s.push(Person(20, "Y", true));
    assert(s.size() == 2);

    Person p;
    assert(s.peek(p) && p.id == 20);
    assert(s.pop(p) && p.id == 20);
    assert(s.pop(p) && p.id == 10);
    assert(s.isEmpty());
    assert(!s.pop(p));
    std::cout << "[PASS] testLinkedStackLIFO\n";
}

static void testOptimalWinScenario() {
    CrossMeGame game;
    assert(game.getQueueSize() == 7);
    assert(game.getBridgeHealth() == 100);

    // P1, P2 cross (10% damage -> 90%)
    assert(game.crossBridge());
    assert(game.crossBridge());
    assert(game.getBridgeHealth() == 90);

    // P3 (Heavy) pushed to stack
    assert(game.pushToStack());
    assert(game.getStackSize() == 1);
    assert(game.getBonusPoints() == 50);

    // P4, P5, P6, P7 cross (20% damage -> 70%)
    assert(game.crossBridge());
    assert(game.crossBridge());
    assert(game.crossBridge());
    assert(game.crossBridge());
    assert(game.getBridgeHealth() == 70);

    // Pop P3 from stack to rear, then cross (50% damage -> 20%)
    assert(game.popFromStackToRear());
    assert(game.getStackSize() == 0);
    assert(game.crossBridge());

    assert(game.isGameWon());
    assert(!game.isGameOver());
    assert(game.getBridgeHealth() == 20);
    assert(game.getCrossedCount() == 7);
    assert(game.getScore() == 700);
    assert(game.getBonusPoints() == 200); // 50 + 150
    std::cout << "[PASS] testOptimalWinScenario\n";
}

static void testCRUDOperations() {
    CrossMeGame game;
    // Duplicate ID should fail
    assert(!game.createPerson(1, "Dup", false));
    // Valid Create
    assert(game.createPerson(8, "Hannah", false));
    assert(game.getQueueSize() == 8);
    // Read
    assert(game.readPerson(8));
    assert(!game.readPerson(999));
    // Update
    assert(game.updatePerson(8, "Hannah_Updated", true));
    assert(!game.updatePerson(999, "Nobody", false));
    // Delete
    assert(game.deletePerson(8));
    assert(game.getQueueSize() == 7);
    assert(!game.deletePerson(8));
    std::cout << "[PASS] testCRUDOperations\n";
}

static void testBridgeCollapseGameOver() {
    CrossMeGame game;
    // Add another heavy person (total 2 heavy = 100% damage -> bridge collapses)
    assert(game.createPerson(8, "Titan", true));

    // P1, P2 cross -> 90%
    assert(game.crossBridge());
    assert(game.crossBridge());
    // P3 (Heavy) crosses -> 40%
    assert(game.crossBridge());
    assert(game.getBridgeHealth() == 40);
    // P4..P7 cross -> 20%
    assert(game.crossBridge());
    assert(game.crossBridge());
    assert(game.crossBridge());
    assert(game.crossBridge());
    assert(game.getBridgeHealth() == 20);
    // P8 (Heavy, 50% damage) attempts to cross with only 20% health -> Collapse!
    assert(!game.crossBridge());
    assert(game.isGameOver());
    assert(game.getBridgeHealth() == 0);
    std::cout << "[PASS] testBridgeCollapseGameOver\n";
}

int main() {
    testArrayQueueFIFO();
    testLinkedStackLIFO();
    testOptimalWinScenario();
    testCRUDOperations();
    testBridgeCollapseGameOver();
    std::cout << "\nALL TESTS PASSED SUCCESSFULLY!\n";
    return 0;
}
