#include "../src/CrossMeGame.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static Person make_test_person(int id, const char *name, int isHeavy) {
    Person p;
    p.id = id;
    strncpy(p.name, name, MAX_NAME_LEN - 1);
    p.name[MAX_NAME_LEN - 1] = '\0';
    p.isHeavy = isHeavy;
    return p;
}

static void test_array_queue_fifo(void) {
    ArrayQueue q;
    queue_init(&q);
    assert(queue_is_empty(&q));
    assert(queue_enqueue(&q, make_test_person(1, "A", 0)));
    assert(queue_enqueue(&q, make_test_person(2, "B", 1)));
    assert(queue_enqueue(&q, make_test_person(3, "C", 0)));
    assert(queue_size(&q) == 3);

    Person p;
    assert(queue_peek(&q, &p) && p.id == 1);
    assert(queue_dequeue(&q, &p) && p.id == 1);
    assert(queue_dequeue(&q, &p) && p.id == 2 && p.isHeavy);
    assert(queue_size(&q) == 1);

    assert(queue_update_by_id(&q, 3, "C_Updated", 1));
    assert(queue_find_by_id(&q, 3, &p) && strcmp(p.name, "C_Updated") == 0 && p.isHeavy);
    assert(queue_remove_by_id(&q, 3, &p) && p.id == 3);
    assert(queue_is_empty(&q));
    printf("[PASS] test_array_queue_fifo\n");
}

static void test_linked_stack_lifo(void) {
    LinkedStack s;
    stack_init(&s);
    assert(stack_is_empty(&s));
    assert(stack_push(&s, make_test_person(10, "X", 0)));
    assert(stack_push(&s, make_test_person(20, "Y", 1)));
    assert(stack_size(&s) == 2);

    Person p;
    assert(stack_peek(&s, &p) && p.id == 20);
    assert(stack_pop(&s, &p) && p.id == 20);
    assert(stack_pop(&s, &p) && p.id == 10);
    assert(stack_is_empty(&s));
    assert(!stack_pop(&s, &p));
    stack_clear(&s);
    printf("[PASS] test_linked_stack_lifo\n");
}

static void test_optimal_win_scenario(void) {
    CrossMeGame game;
    game_init(&game);
    assert(queue_size(&game.waitingQueue) == 7);
    assert(game.bridgeHealth == 100);

    assert(game_cross_bridge(&game));
    assert(game_cross_bridge(&game));
    assert(game.bridgeHealth == 90);

    assert(game_push_to_stack(&game));
    assert(stack_size(&game.tempStack) == 1);
    assert(game.bonusPoints == 50);

    assert(game_cross_bridge(&game));
    assert(game_cross_bridge(&game));
    assert(game_cross_bridge(&game));
    assert(game_cross_bridge(&game));
    assert(game.bridgeHealth == 70);

    assert(game_pop_from_stack_to_rear(&game));
    assert(stack_size(&game.tempStack) == 0);
    assert(game_cross_bridge(&game));

    assert(game.gameWon == 1);
    assert(game.gameOver == 0);
    assert(game.bridgeHealth == 20);
    assert(game.crossedCount == 7);
    assert(game.score == 700);
    assert(game.bonusPoints == 200);
    game_destroy(&game);
    printf("[PASS] test_optimal_win_scenario\n");
}

static void test_crud_operations(void) {
    CrossMeGame game;
    game_init(&game);
    assert(!game_create_person(&game, 1, "Dup", 0));
    assert(game_create_person(&game, 8, "Hannah", 0));
    assert(queue_size(&game.waitingQueue) == 8);
    assert(game_read_person(&game, 8));
    assert(!game_read_person(&game, 999));
    assert(game_update_person(&game, 8, "Hannah_Updated", 1));
    assert(!game_update_person(&game, 999, "Nobody", 0));
    assert(game_delete_person(&game, 8));
    assert(queue_size(&game.waitingQueue) == 7);
    assert(!game_delete_person(&game, 8));
    game_destroy(&game);
    printf("[PASS] test_crud_operations\n");
}

static void test_bridge_collapse_game_over(void) {
    CrossMeGame game;
    game_init(&game);
    assert(game_create_person(&game, 8, "Titan", 1));

    assert(game_cross_bridge(&game));
    assert(game_cross_bridge(&game));
    assert(game_cross_bridge(&game));
    assert(game.bridgeHealth == 40);
    assert(game_cross_bridge(&game));
    assert(game_cross_bridge(&game));
    assert(game_cross_bridge(&game));
    assert(game_cross_bridge(&game));
    assert(game.bridgeHealth == 20);
    assert(!game_cross_bridge(&game));
    assert(game.gameOver == 1);
    assert(game.bridgeHealth == 0);
    game_destroy(&game);
    printf("[PASS] test_bridge_collapse_game_over\n");
}

int main(void) {
    test_array_queue_fifo();
    test_linked_stack_lifo();
    test_optimal_win_scenario();
    test_crud_operations();
    test_bridge_collapse_game_over();
    printf("\nALL C TESTS PASSED SUCCESSFULLY!\n");
    return 0;
}
