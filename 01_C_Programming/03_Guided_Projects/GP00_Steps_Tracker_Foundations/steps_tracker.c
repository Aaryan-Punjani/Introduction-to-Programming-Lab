#include <stdio.h>

int main(void)
{
    const int step_goal = 12000;

    char user_initial = 'A';
    int current_steps = 7500;
    double distance_km = 5.70;
    double calories_burned = 312.5;
    int active_minutes = 54;

    int remaining_steps = step_goal - current_steps;
    double completion_percentage =
        ((double)current_steps / step_goal) * 100.0;

    printf("DAILY STEPS TRACKER\n");
    printf("-------------------\n");
    printf("User initial       : %c\n", user_initial);
    printf("Daily step goal    : %d steps\n", step_goal);
    printf("Current steps      : %d steps\n", current_steps);
    printf("Remaining steps    : %d steps\n", remaining_steps);
    printf("Distance covered   : %.2f km\n", distance_km);
    printf("Calories burned    : %.1f kcal\n", calories_burned);
    printf("Active minutes     : %d mins\n", active_minutes);
    printf("Goal completed     : %.2f%%\n", completion_percentage);

    return 0;
}
