#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void clear_input(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

int read_guess(int min, int max)
{
    int guess = 0;

    while (1)
    {
        printf("Enter your guess: ");
        if (scanf("%d", &guess) != 1)
        {
            clear_input();
            printf("Invalid input! Please enter a whole number.\n");
            continue;
        }

        if (guess < min || guess > max)
        {
            printf("Out of range! Please enter a number between %d and %d.\n", min, max);
            continue;
        }

        return guess;
    }
}

int play_round(int min, int max)
{
    int n = rand() % (max - min + 1) + min;
    int guess = 0;
    int attempts = 0;

    printf("I'm thinking of a number between %d and %d.\n", min, max);

    do
    {
        guess = read_guess(min, max);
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
        }
    } while (guess != n);

    return attempts;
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

int main(void)
{
    srand((unsigned int)time(NULL));

    printf("=== Number Guessing Game ===\n");

    do
    {
        play_round(1, 100);
    } while (ask_play_again());

    printf("\nThanks for playing! Goodbye.\n");
    return 0;
}
