#include "CrossMeGame.h"
#include <iostream>
#include <iomanip>

CrossMeGame::CrossMeGame() {
    resetDefault();
}

void CrossMeGame::resetDefault() {
    waitingQueue.clear();
    tempStack.clear();
    crossedCount = 0;
    bridgeHealth = 100;
    score = 0;
    bonusPoints = 0;
    moves = 0;
    gameOver = false;
    gameWon = false;
    heavyHandledWithStack = false;

    // Default 7 people as specified in Game 5 (one heavy person: P3)
    waitingQueue.enqueue(Person(1, "Alice", false));
    waitingQueue.enqueue(Person(2, "Bob", false));
    waitingQueue.enqueue(Person(3, "Chunk", true));   // Heavy person (50% damage)
    waitingQueue.enqueue(Person(4, "Diana", false));
    waitingQueue.enqueue(Person(5, "Ethan", false));
    waitingQueue.enqueue(Person(6, "Fiona", false));
    waitingQueue.enqueue(Person(7, "George", false));
}

bool CrossMeGame::idExistsAnywhere(int id) const {
    if (waitingQueue.containsId(id) || tempStack.containsId(id)) {
        return true;
    }
    for (int i = 0; i < crossedCount; ++i) {
        if (crossedPeople[i].id == id) {
            return true;
        }
    }
    return false;
}

void CrossMeGame::checkWinCondition() {
    if (waitingQueue.isEmpty() && tempStack.isEmpty() && crossedCount > 0 && !gameOver) {
        gameWon = true;
        std::cout << "\n==================================================\n";
        std::cout << "  VICTORY! Everyone has safely crossed the bridge!\n";
        std::cout << "  Bridge Health Remaining : " << bridgeHealth << "%\n";
        std::cout << "  Base Score              : " << score << "\n";
        std::cout << "  Stack Efficiency Bonus  : " << bonusPoints << "\n";
        std::cout << "  Total Score             : " << (score + bonusPoints) << "\n";
        std::cout << "  Total Moves             : " << moves << "\n";
        std::cout << "==================================================\n";
    }
}

void CrossMeGame::displayState() const {
    std::cout << "\n+--------------------------------------------------------------+\n";
    std::cout << "|               CROSS ME - BRIDGE CROSSING CHALLENGE           |\n";
    std::cout << "+--------------------------------------------------------------+\n";

    // Bridge Health Bar (20 blocks = 100%)
    int filled = bridgeHealth / 5;
    std::cout << "  Bridge Health: [";
    for (int i = 0; i < 20; ++i) {
        std::cout << (i < filled ? '#' : '-');
    }
    std::cout << "] " << bridgeHealth << "%\n";

    std::cout << "  Score: " << score << " | Bonus: " << bonusPoints
              << " | Total: " << (score + bonusPoints)
              << " | Moves: " << moves << "\n";
    std::cout << "----------------------------------------------------------------\n";

    std::cout << "  LEFT BANK - WAITING QUEUE (FIFO) [" << waitingQueue.size() << "]:\n";
    waitingQueue.display();

    std::cout << "\n  TEMPORARY STACK (LIFO) [" << tempStack.size() << "]:\n";
    tempStack.display();

    std::cout << "\n  RIGHT BANK - CROSSED [" << crossedCount << "]:\n  ";
    if (crossedCount == 0) {
        std::cout << "[NONE YET]";
    } else {
        for (int i = 0; i < crossedCount; ++i) {
            std::cout << "[P" << crossedPeople[i].id << ":" << crossedPeople[i].name << "]";
            if (i < crossedCount - 1) {
                std::cout << " ";
            }
        }
    }
    std::cout << "\n+--------------------------------------------------------------+\n";
}

bool CrossMeGame::crossBridge() {
    if (gameOver || gameWon) {
        std::cout << "[!] Game has already ended. Reset to play again.\n";
        return false;
    }
    if (waitingQueue.isEmpty()) {
        std::cout << "[!] Waiting queue is empty! Pop from stack if someone is waiting there.\n";
        return false;
    }

    Person frontPerson;
    waitingQueue.dequeue(frontPerson);
    moves++;

    int dmg = frontPerson.damage();
    std::cout << "\n>> [DEQUEUE & CROSS] P" << frontPerson.id << " (" << frontPerson.name
              << ", " << frontPerson.weightLabel() << ") steps onto the bridge...\n";

    if (bridgeHealth - dmg <= 0) {
        bridgeHealth = 0;
        gameOver = true;
        std::cout << ">> [CRASH!] Bridge health dropped to 0%! The bridge collapsed!\n";
        std::cout << ">> GAME OVER! Final Score: " << (score + bonusPoints) << "\n";
        return false;
    }

    bridgeHealth -= dmg;
    if (crossedCount < MAX_CROSSED) {
        crossedPeople[crossedCount++] = frontPerson;
    }
    score += 100;

    std::cout << ">> P" << frontPerson.id << " (" << frontPerson.name
              << ") crossed safely! Bridge health -" << dmg << "% -> " << bridgeHealth << "%.\n";

    // Award efficiency bonus if a heavy person was held in the stack and crosses last
    if (frontPerson.isHeavy && heavyHandledWithStack && waitingQueue.isEmpty()) {
        bonusPoints += 150;
        std::cout << ">> [BONUS +150!] Heavy person crossed last using the stack strategy!\n";
    } else if (frontPerson.isHeavy && !waitingQueue.isEmpty()) {
        std::cout << ">> [TIP] Heavy person crossed while others were still waiting (no stack bonus).\n";
    }

    checkWinCondition();
    return true;
}

bool CrossMeGame::pushToStack() {
    if (gameOver || gameWon) {
        std::cout << "[!] Game has already ended. Reset to play again.\n";
        return false;
    }
    if (waitingQueue.isEmpty()) {
        std::cout << "[!] Waiting queue is empty! Nothing to push onto stack.\n";
        return false;
    }

    Person frontPerson;
    waitingQueue.dequeue(frontPerson);
    tempStack.push(frontPerson);
    moves++;

    if (frontPerson.isHeavy) {
        heavyHandledWithStack = true;
        bonusPoints += 50;
        std::cout << "\n>> [DEQUEUE -> PUSH] Heavy person P" << frontPerson.id
                  << " (" << frontPerson.name << ") moved to Temporary Stack! (+50 stack bonus)\n";
    } else {
        std::cout << "\n>> [DEQUEUE -> PUSH] P" << frontPerson.id
                  << " (" << frontPerson.name << ") moved to Temporary Stack.\n";
    }
    return true;
}

bool CrossMeGame::popFromStackToRear() {
    if (gameOver || gameWon) {
        std::cout << "[!] Game has already ended. Reset to play again.\n";
        return false;
    }
    if (tempStack.isEmpty()) {
        std::cout << "[!] Temporary stack is empty! Nothing to pop.\n";
        return false;
    }
    if (waitingQueue.isFull()) {
        std::cout << "[!] Waiting queue is full! Cannot enqueue.\n";
        return false;
    }

    Person topPerson;
    tempStack.pop(topPerson);
    waitingQueue.enqueue(topPerson);
    moves++;

    std::cout << "\n>> [POP -> ENQUEUE REAR] P" << topPerson.id << " (" << topPerson.name
              << ") popped from stack and placed at REAR of waiting queue.\n";
    return true;
}

bool CrossMeGame::moveFrontToRear() {
    if (gameOver || gameWon) {
        std::cout << "[!] Game has already ended. Reset to play again.\n";
        return false;
    }
    if (waitingQueue.isEmpty()) {
        std::cout << "[!] Waiting queue is empty! Nothing to move.\n";
        return false;
    }
    if (waitingQueue.size() == 1) {
        std::cout << "[!] Only one person in queue; already at both front and rear.\n";
        return false;
    }

    Person frontPerson;
    waitingQueue.dequeue(frontPerson);
    waitingQueue.enqueue(frontPerson);
    moves++;

    std::cout << "\n>> [DEQUEUE -> ENQUEUE REAR] P" << frontPerson.id << " (" << frontPerson.name
              << ") moved from front to rear of queue.\n";
    return true;
}

// ==================== CRUD OPERATIONS ====================

bool CrossMeGame::createPerson(int id, const std::string& name, bool isHeavy) {
    if (id <= 0) {
        std::cout << "[!] Error: ID must be a positive integer.\n";
        return false;
    }
    if (name.empty()) {
        std::cout << "[!] Error: Name cannot be empty.\n";
        return false;
    }
    if (idExistsAnywhere(id)) {
        std::cout << "[!] Error: Person with ID " << id << " already exists.\n";
        return false;
    }
    if (waitingQueue.isFull()) {
        std::cout << "[!] Error: Waiting queue is full.\n";
        return false;
    }

    Person p(id, name, isHeavy);
    waitingQueue.enqueue(p);
    if (gameWon) {
        gameWon = false; // New person added to queue needs to cross
    }
    std::cout << ">> [CREATE] Added P" << p.id << " (" << p.name << ", "
              << p.weightLabel() << ") to the REAR of the waiting queue.\n";
    return true;
}

bool CrossMeGame::readPerson(int id) const {
    Person p;
    if (waitingQueue.findById(id, p)) {
        std::cout << ">> [READ] Found in WAITING QUEUE -> ID: P" << p.id
                  << " | Name: " << p.name << " | Weight: " << p.weightLabel() << "\n";
        return true;
    }
    if (tempStack.containsId(id)) {
        std::cout << ">> [READ] Person P" << id << " is currently waiting in the TEMPORARY STACK.\n";
        return true;
    }
    for (int i = 0; i < crossedCount; ++i) {
        if (crossedPeople[i].id == id) {
            std::cout << ">> [READ] Found on RIGHT BANK (Crossed) -> ID: P" << crossedPeople[i].id
                      << " | Name: " << crossedPeople[i].name
                      << " | Weight: " << crossedPeople[i].weightLabel() << "\n";
            return true;
        }
    }
    std::cout << "[!] Person with ID " << id << " not found.\n";
    return false;
}

bool CrossMeGame::updatePerson(int id, const std::string& newName, bool newIsHeavy) {
    if (newName.empty()) {
        std::cout << "[!] Error: Name cannot be empty.\n";
        return false;
    }
    if (waitingQueue.updateById(id, newName, newIsHeavy)) {
        std::cout << ">> [UPDATE] Updated P" << id << " -> Name: " << newName
                  << ", Weight: " << (newIsHeavy ? "HEAVY (50%)" : "NORMAL (5%)") << "\n";
        return true;
    }
    std::cout << "[!] Error: Person with ID " << id << " not found in the waiting queue.\n";
    return false;
}

bool CrossMeGame::deletePerson(int id) {
    Person removed;
    if (waitingQueue.removeById(id, removed)) {
        std::cout << ">> [DELETE] Removed P" << removed.id << " (" << removed.name
                  << ") from the waiting queue.\n";
        checkWinCondition();
        return true;
    }
    std::cout << "[!] Error: Person with ID " << id << " not found in the waiting queue.\n";
    return false;
}
