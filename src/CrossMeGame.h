#ifndef CROSS_ME_GAME_H
#define CROSS_ME_GAME_H

#include "Person.h"
#include "ArrayQueue.h"
#include "LinkedStack.h"

#define MAX_CROSSED 50

typedef struct {
    ArrayQueue waitingQueue;          /* Left bank (FIFO) */
    LinkedStack tempStack;            /* Temporary storage (LIFO) */
    Person crossedPeople[MAX_CROSSED]; /* Right bank (Array) */
    int crossedCount;

    int bridgeHealth;                 /* Starts at 100 (%) */
    int score;
    int bonusPoints;
    int moves;
    int gameOver;
    int gameWon;
    int heavyHandledWithStack;
} CrossMeGame;

void game_init(CrossMeGame *game);
void game_destroy(CrossMeGame *game);
void game_reset_default(CrossMeGame *game);
void game_display_state(const CrossMeGame *game);

/* Core Game Operations (Queue + Stack) */
int game_cross_bridge(CrossMeGame *game);
int game_push_to_stack(CrossMeGame *game);
int game_pop_from_stack_to_rear(CrossMeGame *game);
int game_move_front_to_rear(CrossMeGame *game);

/* CRUD Operations on Waiting Queue */
int game_create_person(CrossMeGame *game, int id, const char *name, int isHeavy);
int game_read_person(const CrossMeGame *game, int id);
int game_update_person(CrossMeGame *game, int id, const char *newName, int newIsHeavy);
int game_delete_person(CrossMeGame *game, int id);

#endif /* CROSS_ME_GAME_H */
