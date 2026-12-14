#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int guess;
    int attempts = 0;
    srand((unsigned int)time(NULL));
    int n = rand() % 100 + 1;

    printf("=== Number Guessing Game ===\n");
    printf("I'm thinking of a number between 1 and 100.\n");

    do
    {
        printf("Enter your guess: ");
        scanf("%d", &guess);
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

    return 0;
}
