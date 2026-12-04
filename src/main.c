#include "CrossMeGame.h"
#include <stdio.h>
#include <string.h>

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int read_int(const char *prompt) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1) {
            clear_input_buffer();
            return val;
        }
        printf("[!] Invalid number. Please try again.\n");
        clear_input_buffer();
    }
}

static void read_line(const char *prompt, char *buf, int bufSize) {
    printf("%s", prompt);
    if (fgets(buf, bufSize, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
        }
    } else {
        buf[0] = '\0';
    }
}

static int read_weight(const char *prompt) {
    while (1) {
        int w = read_int(prompt);
        if (w == 0 || w == 1) {
            return w;
        }
        printf("[!] Enter 0 for Normal (5%% damage) or 1 for Heavy (50%% damage).\n");
    }
}

static void run_auto_demo(CrossMeGame *game) {
    printf("\n>>> Starting Optimal Queue + Stack Strategy Demo <<<\n");
    game_reset_default(game);
    game_display_state(game);

    game_cross_bridge(game);
    game_cross_bridge(game);
    game_push_to_stack(game);
    game_display_state(game);

    game_cross_bridge(game);
    game_cross_bridge(game);
    game_cross_bridge(game);
    game_cross_bridge(game);
    game_display_state(game);

    game_pop_from_stack_to_rear(game);
    game_cross_bridge(game);
    game_display_state(game);
}

static void print_menu(void) {
    printf("\n--- MENU ---\n");
    printf("  [Game Operations - Queue & Stack]\n");
    printf("   1. Cross Bridge        (Dequeue front -> Cross)\n");
    printf("   2. Push to Stack       (Dequeue front -> Push to Stack)\n");
    printf("   3. Pop from Stack      (Pop top -> Enqueue to Rear)\n");
    printf("   4. Move Front to Rear  (Dequeue front -> Enqueue to Rear)\n");
    printf("  [CRUD Operations - Waiting Queue]\n");
    printf("   5. Create Person       (Add new person to Queue)\n");
    printf("   6. Read / Find Person  (Search by ID)\n");
    printf("   7. Update Person       (Edit Name / Weight in Queue)\n");
    printf("   8. Delete Person       (Remove from Queue by ID)\n");
    printf("  [Utilities]\n");
    printf("   9. Auto-Demo Optimal Solution\n");
    printf("  10. Reset Game (Default 7 People)\n");
    printf("   0. Exit\n");
}

int main(void) {
    CrossMeGame game;
    game_init(&game);

    printf("Welcome to Game 5: Cross Me (Bridge Crossing Challenge)!\n");
    printf("Data Structures: Circular Array Queue (FIFO) + Linked List Stack (LIFO) in C\n");

    while (1) {
        game_display_state(&game);
        print_menu();

        int choice = read_int("Enter choice: ");
        switch (choice) {
            case 1:
                game_cross_bridge(&game);
                break;
            case 2:
                game_push_to_stack(&game);
                break;
            case 3:
                game_pop_from_stack_to_rear(&game);
                break;
            case 4:
                game_move_front_to_rear(&game);
                break;
            case 5: {
                int id = read_int("Enter new Person ID (positive integer): ");
                char name[MAX_NAME_LEN];
                read_line("Enter Person Name: ", name, MAX_NAME_LEN);
                int isHeavy = read_weight("Weight (0 = Normal 5%, 1 = Heavy 50%): ");
                game_create_person(&game, id, name, isHeavy);
                break;
            }
            case 6: {
                int id = read_int("Enter Person ID to search: ");
                game_read_person(&game, id);
                break;
            }
            case 7: {
                int id = read_int("Enter Person ID in Queue to update: ");
                char name[MAX_NAME_LEN];
                read_line("Enter new Name: ", name, MAX_NAME_LEN);
                int isHeavy = read_weight("New Weight (0 = Normal 5%, 1 = Heavy 50%): ");
                game_update_person(&game, id, name, isHeavy);
                break;
            }
            case 8: {
                int id = read_int("Enter Person ID in Queue to delete: ");
                game_delete_person(&game, id);
                break;
            }
            case 9:
                run_auto_demo(&game);
                break;
            case 10:
                game_reset_default(&game);
                printf(">> Game reset to default 7 people.\n");
                break;
            case 0:
                printf("Thank you for playing Cross Me! Goodbye.\n");
                game_destroy(&game);
                return 0;
            default:
                printf("[!] Invalid choice. Please select 0-10.\n");
                break;
        }
    }
}
