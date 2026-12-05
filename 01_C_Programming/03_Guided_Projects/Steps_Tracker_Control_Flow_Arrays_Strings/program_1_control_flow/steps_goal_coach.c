#include <stdio.h>

#define DAYS 3

int main(void)
{
    int goal, steps, choice;
    int total = 0;
    int valid_days = 0;
    int goal_days = 0;

    printf("STEPS GOAL COACH\n");
    printf("Enter a daily goal (1 to 100000): ");
    if (scanf("%d", &goal) != 1 || goal < 1 || goal > 100000) {
        printf("Invalid goal.\n");
        return 1;
    }

    for (int day = 1; day <= DAYS; day++) {
        printf("Day %d steps (negative number skips this day): ", day);
        if (scanf("%d", &steps) != 1) {
            printf("Invalid numeric input.\n");
            return 1;
        }
        if (steps < 0 || steps > 100000) {
            printf("Day %d not recorded.\n", day);
            continue;
        }

        total += steps;
        valid_days++;

        if (steps >= goal) {
            goal_days++;
            if (steps == goal) {
                printf("Day %d: goal met exactly.\n", day);
            } else {
                printf("Day %d: goal exceeded.\n", day);
            }
        } else {
            printf("Day %d: %d more steps needed.\n", day, goal - steps);
        }
    }

    do {
        printf("\n1. Show total  2. Show average  3. Show goal days  0. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid menu input.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                printf("Valid days: %d; total steps: %d\n", valid_days, total);
                break;
            case 2:
                if (valid_days > 0) {
                    printf("Average: %.1f steps\n", (double)total / valid_days);
                } else {
                    printf("No valid day is available for an average.\n");
                }
                break;
            case 3:
                printf("Days meeting or exceeding goal: %d\n", goal_days);
                break;
            case 0:
                printf("Session complete.\n");
                break;
            default:
                printf("Choose 0, 1, 2 or 3.\n");
        }
    } while (choice != 0);

    return 0;
}
