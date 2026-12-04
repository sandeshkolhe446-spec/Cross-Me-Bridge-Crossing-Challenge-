#include "CrossMeGame.h"
#include <stdio.h>
#include <string.h>

static Person make_person(int id, const char *name, int isHeavy) {
    Person p;
    p.id = id;
    strncpy(p.name, name, MAX_NAME_LEN - 1);
    p.name[MAX_NAME_LEN - 1] = '\0';
    p.isHeavy = isHeavy ? 1 : 0;
    return p;
}

static int id_exists_anywhere(const CrossMeGame *game, int id) {
    if (queue_contains_id(&game->waitingQueue, id) ||
        stack_contains_id(&game->tempStack, id)) {
        return 1;
    }
    for (int i = 0; i < game->crossedCount; ++i) {
        if (game->crossedPeople[i].id == id) {
            return 1;
        }
    }
    return 0;
}

static void check_win_condition(CrossMeGame *game) {
    if (queue_is_empty(&game->waitingQueue) &&
        stack_is_empty(&game->tempStack) &&
        game->crossedCount > 0 &&
        !game->gameOver) {
        game->gameWon = 1;
        printf("\n==================================================\n");
        printf("  VICTORY! Everyone has safely crossed the bridge!\n");
        printf("  Bridge Health Remaining : %d%%\n", game->bridgeHealth);
        printf("  Base Score              : %d\n", game->score);
        printf("  Stack Efficiency Bonus  : %d\n", game->bonusPoints);
        printf("  Total Score             : %d\n", game->score + game->bonusPoints);
        printf("  Total Moves             : %d\n", game->moves);
        printf("==================================================\n");
    }
}

void game_init(CrossMeGame *game) {
    queue_init(&game->waitingQueue);
    stack_init(&game->tempStack);
    game_reset_default(game);
}

void game_destroy(CrossMeGame *game) {
    queue_clear(&game->waitingQueue);
    stack_clear(&game->tempStack);
}

void game_reset_default(CrossMeGame *game) {
    queue_clear(&game->waitingQueue);
    stack_clear(&game->tempStack);
    game->crossedCount = 0;
    game->bridgeHealth = 100;
    game->score = 0;
    game->bonusPoints = 0;
    game->moves = 0;
    game->gameOver = 0;
    game->gameWon = 0;
    game->heavyHandledWithStack = 0;

    /* Default 7 people as specified in Game 5 (one heavy person: P3) */
    queue_enqueue(&game->waitingQueue, make_person(1, "Alice", 0));
    queue_enqueue(&game->waitingQueue, make_person(2, "Bob", 0));
    queue_enqueue(&game->waitingQueue, make_person(3, "Chunk", 1));
    queue_enqueue(&game->waitingQueue, make_person(4, "Diana", 0));
    queue_enqueue(&game->waitingQueue, make_person(5, "Ethan", 0));
    queue_enqueue(&game->waitingQueue, make_person(6, "Fiona", 0));
    queue_enqueue(&game->waitingQueue, make_person(7, "George", 0));
}

void game_display_state(const CrossMeGame *game) {
    printf("\n+--------------------------------------------------------------+\n");
    printf("|               CROSS ME - BRIDGE CROSSING CHALLENGE           |\n");
    printf("+--------------------------------------------------------------+\n");

    int filled = game->bridgeHealth / 5;
    printf("  Bridge Health: [");
    for (int i = 0; i < 20; ++i) {
        putchar(i < filled ? '#' : '-');
    }
    printf("] %d%%\n", game->bridgeHealth);

    printf("  Score: %d | Bonus: %d | Total: %d | Moves: %d\n",
           game->score, game->bonusPoints, game->score + game->bonusPoints, game->moves);
    printf("----------------------------------------------------------------\n");

    printf("  LEFT BANK - WAITING QUEUE (FIFO) [%d]:\n", queue_size(&game->waitingQueue));
    queue_display(&game->waitingQueue);

    printf("\n  TEMPORARY STACK (LIFO) [%d]:\n", stack_size(&game->tempStack));
    stack_display(&game->tempStack);

    printf("\n  RIGHT BANK - CROSSED [%d]:\n  ", game->crossedCount);
    if (game->crossedCount == 0) {
        printf("[NONE YET]");
    } else {
        for (int i = 0; i < game->crossedCount; ++i) {
            printf("[P%d:%s]", game->crossedPeople[i].id, game->crossedPeople[i].name);
            if (i < game->crossedCount - 1) {
                printf(" ");
            }
        }
    }
    printf("\n+--------------------------------------------------------------+\n");
}

int game_cross_bridge(CrossMeGame *game) {
    if (game->gameOver || game->gameWon) {
        printf("[!] Game has already ended. Reset to play again.\n");
        return 0;
    }
    if (queue_is_empty(&game->waitingQueue)) {
        printf("[!] Waiting queue is empty! Pop from stack if someone is waiting there.\n");
        return 0;
    }

    Person frontPerson;
    queue_dequeue(&game->waitingQueue, &frontPerson);
    game->moves++;

    int dmg = person_damage(&frontPerson);
    printf("\n>> [DEQUEUE & CROSS] P%d (%s, %s) steps onto the bridge...\n",
           frontPerson.id, frontPerson.name, person_weight_label(&frontPerson));

    if (game->bridgeHealth - dmg <= 0) {
        game->bridgeHealth = 0;
        game->gameOver = 1;
        printf(">> [CRASH!] Bridge health dropped to 0%%! The bridge collapsed!\n");
        printf(">> GAME OVER! Final Score: %d\n", game->score + game->bonusPoints);
        return 0;
    }

    game->bridgeHealth -= dmg;
    if (game->crossedCount < MAX_CROSSED) {
        game->crossedPeople[game->crossedCount++] = frontPerson;
    }
    game->score += 100;

    printf(">> P%d (%s) crossed safely! Bridge health -%d%% -> %d%%.\n",
           frontPerson.id, frontPerson.name, dmg, game->bridgeHealth);

    if (frontPerson.isHeavy && game->heavyHandledWithStack &&
        queue_is_empty(&game->waitingQueue)) {
        game->bonusPoints += 150;
        printf(">> [BONUS +150!] Heavy person crossed last using the stack strategy!\n");
    } else if (frontPerson.isHeavy && !queue_is_empty(&game->waitingQueue)) {
        printf(">> [TIP] Heavy person crossed while others were still waiting (no stack bonus).\n");
    }

    check_win_condition(game);
    return 1;
}

int game_push_to_stack(CrossMeGame *game) {
    if (game->gameOver || game->gameWon) {
        printf("[!] Game has already ended. Reset to play again.\n");
        return 0;
    }
    if (queue_is_empty(&game->waitingQueue)) {
        printf("[!] Waiting queue is empty! Nothing to push onto stack.\n");
        return 0;
    }

    Person frontPerson;
    queue_dequeue(&game->waitingQueue, &frontPerson);
    if (!stack_push(&game->tempStack, frontPerson)) {
        queue_enqueue(&game->waitingQueue, frontPerson);
        printf("[!] Memory allocation failed while pushing to stack.\n");
        return 0;
    }
    game->moves++;

    if (frontPerson.isHeavy) {
        game->heavyHandledWithStack = 1;
        game->bonusPoints += 50;
        printf("\n>> [DEQUEUE -> PUSH] Heavy person P%d (%s) moved to Temporary Stack! (+50 stack bonus)\n",
               frontPerson.id, frontPerson.name);
    } else {
        printf("\n>> [DEQUEUE -> PUSH] P%d (%s) moved to Temporary Stack.\n",
               frontPerson.id, frontPerson.name);
    }
    return 1;
}

int game_pop_from_stack_to_rear(CrossMeGame *game) {
    if (game->gameOver || game->gameWon) {
        printf("[!] Game has already ended. Reset to play again.\n");
        return 0;
    }
    if (stack_is_empty(&game->tempStack)) {
        printf("[!] Temporary stack is empty! Nothing to pop.\n");
        return 0;
    }
    if (queue_is_full(&game->waitingQueue)) {
        printf("[!] Waiting queue is full! Cannot enqueue.\n");
        return 0;
    }

    Person topPerson;
    stack_pop(&game->tempStack, &topPerson);
    queue_enqueue(&game->waitingQueue, topPerson);
    game->moves++;

    printf("\n>> [POP -> ENQUEUE REAR] P%d (%s) popped from stack and placed at REAR of waiting queue.\n",
           topPerson.id, topPerson.name);
    return 1;
}

int game_move_front_to_rear(CrossMeGame *game) {
    if (game->gameOver || game->gameWon) {
        printf("[!] Game has already ended. Reset to play again.\n");
        return 0;
    }
    if (queue_is_empty(&game->waitingQueue)) {
        printf("[!] Waiting queue is empty! Nothing to move.\n");
        return 0;
    }
    if (queue_size(&game->waitingQueue) == 1) {
        printf("[!] Only one person in queue; already at both front and rear.\n");
        return 0;
    }

    Person frontPerson;
    queue_dequeue(&game->waitingQueue, &frontPerson);
    queue_enqueue(&game->waitingQueue, frontPerson);
    game->moves++;

    printf("\n>> [DEQUEUE -> ENQUEUE REAR] P%d (%s) moved from front to rear of queue.\n",
           frontPerson.id, frontPerson.name);
    return 1;
}

/* ==================== CRUD OPERATIONS ==================== */

int game_create_person(CrossMeGame *game, int id, const char *name, int isHeavy) {
    if (id <= 0) {
        printf("[!] Error: ID must be a positive integer.\n");
        return 0;
    }
    if (name == NULL || name[0] == '\0') {
        printf("[!] Error: Name cannot be empty.\n");
        return 0;
    }
    if (id_exists_anywhere(game, id)) {
        printf("[!] Error: Person with ID %d already exists.\n", id);
        return 0;
    }
    if (queue_is_full(&game->waitingQueue)) {
        printf("[!] Error: Waiting queue is full.\n");
        return 0;
    }

    Person p = make_person(id, name, isHeavy);
    queue_enqueue(&game->waitingQueue, p);
    if (game->gameWon) {
        game->gameWon = 0;
    }
    printf(">> [CREATE] Added P%d (%s, %s) to the REAR of the waiting queue.\n",
           p.id, p.name, person_weight_label(&p));
    return 1;
}

int game_read_person(const CrossMeGame *game, int id) {
    Person p;
    if (queue_find_by_id(&game->waitingQueue, id, &p)) {
        printf(">> [READ] Found in WAITING QUEUE -> ID: P%d | Name: %s | Weight: %s\n",
               p.id, p.name, person_weight_label(&p));
        return 1;
    }
    if (stack_contains_id(&game->tempStack, id)) {
        printf(">> [READ] Person P%d is currently waiting in the TEMPORARY STACK.\n", id);
        return 1;
    }
    for (int i = 0; i < game->crossedCount; ++i) {
        if (game->crossedPeople[i].id == id) {
            printf(">> [READ] Found on RIGHT BANK (Crossed) -> ID: P%d | Name: %s | Weight: %s\n",
                   game->crossedPeople[i].id, game->crossedPeople[i].name,
                   person_weight_label(&game->crossedPeople[i]));
            return 1;
        }
    }
    printf("[!] Person with ID %d not found.\n", id);
    return 0;
}

int game_update_person(CrossMeGame *game, int id, const char *newName, int newIsHeavy) {
    if (newName == NULL || newName[0] == '\0') {
        printf("[!] Error: Name cannot be empty.\n");
        return 0;
    }
    if (queue_update_by_id(&game->waitingQueue, id, newName, newIsHeavy)) {
        printf(">> [UPDATE] Updated P%d -> Name: %s, Weight: %s\n",
               id, newName, newIsHeavy ? "HEAVY (50%)" : "NORMAL (5%)");
        return 1;
    }
    printf("[!] Error: Person with ID %d not found in the waiting queue.\n", id);
    return 0;
}

int game_delete_person(CrossMeGame *game, int id) {
    Person removed;
    if (queue_remove_by_id(&game->waitingQueue, id, &removed)) {
        printf(">> [DELETE] Removed P%d (%s) from the waiting queue.\n",
               removed.id, removed.name);
        check_win_condition(game);
        return 1;
    }
    printf("[!] Error: Person with ID %d not found in the waiting queue.\n", id);
    return 0;
}
