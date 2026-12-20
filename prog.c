#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int mode;
    int attempts = 0;

    printf("1 - You guess the number\n");
    printf("2 - The computer guesses the number\n");
    printf("Choose a mode: ");

    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        printf("Enter 1 or 2.\n");
        return 1;
    }

    if (mode == 1) {
        srand((unsigned int)time(NULL));
        int secret = rand() % 1000 + 1;
        int guess;

        while (1) {
            printf("Enter your guess (1 to 1000): ");

            if (scanf("%d", &guess) != 1) {
                printf("Enter a whole number.\n");
                return 1;
            }

            if (guess < 1 || guess > 1000) {
                printf("The number must be between 1 and 1000.\n");
                continue;
            }

            attempts++;

            if (guess < secret) {
                printf("The secret number is higher.\n");
            } else if (guess > secret) {
                printf("The secret number is lower.\n");
            } else {
                printf("Correct!\n");
                break;
            }
        }
    } else {
        int secret;
        int left = 1;
        int right = 1000;

        printf("Enter your secret number (1 to 1000): ");
        if (scanf("%d", &secret) != 1 || secret < 1 || secret > 1000) {
            printf("Enter a whole number from 1 to 1000.\n");
            return 1;
        }

        printf("> means the secret number is higher\n");
        printf("< means the secret number is lower\n");
        printf("= means the guess is correct\n");

        while (1) {
            int guess = left + (right - left) / 2;
            char answer;
            attempts++;

            printf("My guess is %d. Enter >, < or =: ", guess);

            while (1) {
                if (scanf(" %c", &answer) != 1) {
                    return 1;
                }

                if ((answer == '>' && secret > guess) ||
                    (answer == '<' && secret < guess) ||
                    (answer == '=' && secret == guess)) {
                    break;
                }

                printf("That answer does not match. Try again: ");
            }

            if (answer == '>') {
                left = guess + 1;
            } else if (answer == '<') {
                right = guess - 1;
            } else {
                printf("The computer guessed your number: %d!\n", guess);
                break;
            }
        }
    }

    printf("Number of attempts: %d\n", attempts);
    return 0;
}