#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct
{
    const char *name;
    int min;
    int max;
    int max_guesses;
} Difficulty;

typedef struct
{
    int rounds_played;
    int rounds_won;
    int best_attempts;
} GameStats;

static const Difficulty DIFFICULTIES[] = {
    {"Easy", 1, 50, 10},
    {"Medium", 1, 100, 7},
    {"Hard", 1, 500, 9}
};

void clear_input(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

int read_int_in_range(const char *prompt, int min, int max)
{
    int value = 0;

    while (1)
    {
        printf("%s", prompt);
        if (scanf("%d", &value) != 1)
        {
            clear_input();
            printf("Invalid input! Please enter a whole number.\n");
            continue;
        }
        clear_input();

        if (value < min || value > max)
        {
            printf("Out of range! Please enter a number between %d and %d.\n", min, max);
            continue;
        }

        return value;
    }
}

Difficulty choose_difficulty(void)
{
    int count = (int)(sizeof(DIFFICULTIES) / sizeof(DIFFICULTIES[0]));

    printf("\nSelect Difficulty:\n");
    for (int i = 0; i < count; i++)
    {
        printf("  %d) %-6s (%d-%d, %d guesses)\n",
               i + 1,
               DIFFICULTIES[i].name,
               DIFFICULTIES[i].min,
               DIFFICULTIES[i].max,
               DIFFICULTIES[i].max_guesses);
    }

    int choice = read_int_in_range("Choose (1-3): ", 1, count);
    return DIFFICULTIES[choice - 1];
}

int play_round(Difficulty level)
{
    int n = rand() % (level.max - level.min + 1) + level.min;
    int attempts = 0;

    printf("\n[%s] I'm thinking of a number between %d and %d.\n",
           level.name, level.min, level.max);
    printf("You have %d guesses.\n", level.max_guesses);

    while (attempts < level.max_guesses)
    {
        printf("\nAttempt %d of %d\n", attempts + 1, level.max_guesses);
        int guess = read_int_in_range("Enter your guess: ", level.min, level.max);
        attempts++;

        if (n > guess)
        {
            printf("Too low! Try a higher number.\n");
        }
        else if (n < guess)
        {
            printf("Too high! Try a lower number.\n");
        }
        else
        {
            printf("Correct! You guessed the secret number in %d %s!\n",
                   attempts, attempts == 1 ? "attempt" : "attempts");
            return attempts;
        }
    }

    printf("\nOut of guesses! The secret number was %d.\n", n);
    return 0;
}

int ask_play_again(void)
{
    char choice = '\0';

    while (1)
    {
        printf("\nPlay again? (y/n): ");
        if (scanf(" %c", &choice) != 1)
        {
            clear_input();
            return 0;
        }
        clear_input();

        if (choice == 'y' || choice == 'Y')
        {
            return 1;
        }
        if (choice == 'n' || choice == 'N')
        {
            return 0;
        }

        printf("Please enter 'y' or 'n'.\n");
    }
}

void print_stats(const GameStats *stats)
{
    printf("\n--- Session Summary ---\n");
    printf("Rounds played : %d\n", stats->rounds_played);
    printf("Rounds won    : %d\n", stats->rounds_won);
    if (stats->rounds_won > 0)
    {
        printf("Best score    : %d %s\n",
               stats->best_attempts,
               stats->best_attempts == 1 ? "attempt" : "attempts");
    }
    else
    {
        printf("Best score    : N/A\n");
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));
    GameStats stats = {0, 0, 0};

    printf("=== Number Guessing Game ===\n");

    do
    {
        Difficulty level = choose_difficulty();
        int result = play_round(level);
        stats.rounds_played++;

        if (result > 0)
        {
            stats.rounds_won++;
            if (stats.best_attempts == 0 || result < stats.best_attempts)
            {
                stats.best_attempts = result;
            }
        }
    } while (ask_play_again());

    print_stats(&stats);
    printf("\nThanks for playing! Goodbye.\n");
    return 0;
}
