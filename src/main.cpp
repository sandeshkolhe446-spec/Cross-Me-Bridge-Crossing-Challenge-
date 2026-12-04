#include "CrossMeGame.h"
#include <iostream>
#include <limits>
#include <string>

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int readInt(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            clearInput();
            return val;
        }
        std::cout << "[!] Invalid number. Please try again.\n";
        clearInput();
    }
}

static std::string readLine(const std::string& prompt) {
    std::string s;
    std::cout << prompt;
    std::getline(std::cin, s);
    return s;
}

static bool readWeight(const std::string& prompt) {
    while (true) {
        int w = readInt(prompt);
        if (w == 0) return false;
        if (w == 1) return true;
        std::cout << "[!] Enter 0 for Normal (5% damage) or 1 for Heavy (50% damage).\n";
    }
}

static void runAutoDemo(CrossMeGame& game) {
    std::cout << "\n>>> Starting Optimal Queue + Stack Strategy Demo <<<\n";
    game.resetDefault();
    game.displayState();

    // P1 (Normal) crosses
    game.crossBridge();
    // P2 (Normal) crosses
    game.crossBridge();
    // P3 (Heavy) -> Push to Stack
    game.pushToStack();
    game.displayState();

    // P4, P5, P6, P7 (Normal) cross
    game.crossBridge();
    game.crossBridge();
    game.crossBridge();
    game.crossBridge();
    game.displayState();

    // Pop P3 (Heavy) from Stack -> Enqueue to Rear, then Cross
    game.popFromStackToRear();
    game.crossBridge();
    game.displayState();
}

static void printMenu() {
    std::cout << "\n--- MENU ---\n";
    std::cout << "  [Game Operations - Queue & Stack]\n";
    std::cout << "   1. Cross Bridge        (Dequeue front -> Cross)\n";
    std::cout << "   2. Push to Stack       (Dequeue front -> Push to Stack)\n";
    std::cout << "   3. Pop from Stack      (Pop top -> Enqueue to Rear)\n";
    std::cout << "   4. Move Front to Rear  (Dequeue front -> Enqueue to Rear)\n";
    std::cout << "  [CRUD Operations - Waiting Queue]\n";
    std::cout << "   5. Create Person       (Add new person to Queue)\n";
    std::cout << "   6. Read / Find Person  (Search by ID)\n";
    std::cout << "   7. Update Person       (Edit Name / Weight in Queue)\n";
    std::cout << "   8. Delete Person       (Remove from Queue by ID)\n";
    std::cout << "  [Utilities]\n";
    std::cout << "   9. Auto-Demo Optimal Solution\n";
    std::cout << "  10. Reset Game (Default 7 People)\n";
    std::cout << "   0. Exit\n";
}

int main() {
    CrossMeGame game;
    std::cout << "Welcome to Game 5: Cross Me (Bridge Crossing Challenge)!\n";
    std::cout << "Data Structures: Circular Array Queue (FIFO) + Linked List Stack (LIFO)\n";

    while (true) {
        game.displayState();
        printMenu();

        int choice = readInt("Enter choice: ");
        switch (choice) {
            case 1:
                game.crossBridge();
                break;
            case 2:
                game.pushToStack();
                break;
            case 3:
                game.popFromStackToRear();
                break;
            case 4:
                game.moveFrontToRear();
                break;
            case 5: {
                int id = readInt("Enter new Person ID (positive integer): ");
                std::string name = readLine("Enter Person Name: ");
                bool isHeavy = readWeight("Weight (0 = Normal 5%, 1 = Heavy 50%): ");
                game.createPerson(id, name, isHeavy);
                break;
            }
            case 6: {
                int id = readInt("Enter Person ID to search: ");
                game.readPerson(id);
                break;
            }
            case 7: {
                int id = readInt("Enter Person ID in Queue to update: ");
                std::string name = readLine("Enter new Name: ");
                bool isHeavy = readWeight("New Weight (0 = Normal 5%, 1 = Heavy 50%): ");
                game.updatePerson(id, name, isHeavy);
                break;
            }
            case 8: {
                int id = readInt("Enter Person ID in Queue to delete: ");
                game.deletePerson(id);
                break;
            }
            case 9:
                runAutoDemo(game);
                break;
            case 10:
                game.resetDefault();
                std::cout << ">> Game reset to default 7 people.\n";
                break;
            case 0:
                std::cout << "Thank you for playing Cross Me! Goodbye.\n";
                return 0;
            default:
                std::cout << "[!] Invalid choice. Please select 0-10.\n";
                break;
        }
    }
}
