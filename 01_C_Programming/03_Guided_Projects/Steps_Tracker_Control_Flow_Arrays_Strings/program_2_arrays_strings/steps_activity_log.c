#include <stdio.h>
#include <string.h>

#define DAYS 3
#define SESSIONS 2

int main(void)
{
    char name[32];
    int sessions[DAYS][SESSIONS] = {{0}};
    int daily_total[DAYS] = {0};
    int total = 0;
    int best_day = 0;
    int active_days = 0;

    printf("STEPS TRACKER ACTIVITY LOG\n");
    printf("Enter your name (at most 31 characters): ");
    if (fgets(name, sizeof name, stdin) == NULL) {
        printf("Name input failed.\n");
        return 1;
    }
    name[strcspn(name, "\n")] = '\0';
    if (strlen(name) == 0) {
        printf("Name cannot be empty.\n");
        return 1;
    }

    for (int day = 0; day < DAYS; day++) {
        for (int session = 0; session < SESSIONS; session++) {
            printf("Day %d %s steps: ", day + 1,
                   session == 0 ? "morning" : "evening");
            if (scanf("%d", &sessions[day][session]) != 1 ||
                sessions[day][session] < 0 ||
                sessions[day][session] > 100000) {
                printf("Enter a whole number from 0 to 100000.\n");
                return 1;
            }
            daily_total[day] += sessions[day][session];
        }
        total += daily_total[day];
        if (daily_total[day] >= 3000) {
            active_days++;
        }
        if (daily_total[day] > daily_total[best_day]) {
            best_day = day;
        }
    }

    printf("\nActivity report for %s\n", name);
    for (int day = 0; day < DAYS; day++) {
        printf("Day %d: %d steps\n", day + 1, daily_total[day]);
    }
    printf("Total: %d steps\n", total);
    printf("Average per day: %.1f steps\n", (double)total / DAYS);
    printf("Best day: Day %d (%d steps)\n",
           best_day + 1, daily_total[best_day]);
    printf("Active days (>= 3000 steps): %d\n", active_days);

    return 0;
}
