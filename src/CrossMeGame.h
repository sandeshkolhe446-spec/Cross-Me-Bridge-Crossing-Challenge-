#ifndef CROSS_ME_GAME_H
#define CROSS_ME_GAME_H

#include "Person.h"
#include "ArrayQueue.h"
#include "LinkedStack.h"
#include <string>

class CrossMeGame {
private:
    static const int MAX_CROSSED = 50;

    ArrayQueue waitingQueue;       // Left bank (FIFO)
    LinkedStack tempStack;         // Temporary storage (LIFO)
    Person crossedPeople[MAX_CROSSED]; // Right bank (Array)
    int crossedCount;

    int bridgeHealth;              // Starts at 100 (%)
    int score;
    int bonusPoints;
    int moves;
    bool gameOver;
    bool gameWon;
    bool heavyHandledWithStack;

    bool idExistsAnywhere(int id) const;
    void checkWinCondition();

public:
    CrossMeGame();

    void resetDefault();
    void displayState() const;

    // Core Game Operations (Queue + Stack)
    bool crossBridge();          // Dequeue front -> cross bridge
    bool pushToStack();          // Dequeue front -> push onto stack
    bool popFromStackToRear();   // Pop top from stack -> enqueue at rear
    bool moveFrontToRear();      // Dequeue front -> enqueue at rear

    // CRUD Operations on Waiting Queue
    bool createPerson(int id, const std::string& name, bool isHeavy);
    bool readPerson(int id) const;
    bool updatePerson(int id, const std::string& newName, bool newIsHeavy);
    bool deletePerson(int id);

    // Status Getters
    int getBridgeHealth() const { return bridgeHealth; }
    int getScore() const { return score; }
    int getBonusPoints() const { return bonusPoints; }
    int getMoves() const { return moves; }
    int getQueueSize() const { return waitingQueue.size(); }
    int getStackSize() const { return tempStack.size(); }
    int getCrossedCount() const { return crossedCount; }
    bool isGameOver() const { return gameOver; }
    bool isGameWon() const { return gameWon; }
};

#endif // CROSS_ME_GAME_H
