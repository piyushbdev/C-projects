
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRIES 6

struct WordWithHint {
    char word[MAX_WORD_LENGTH];
    char hint[MAX_WORD_LENGTH];
};

void displayWord(const char hiddenWord[]);
void drawHangman(int tries);
void displayGuessedLetters(bool letters[]);

int main()
{
    srand(time(NULL));

    struct WordWithHint wordList[] = {
        {"elephant", "A large mammal with a trunk"},
        {"pizza", "A popular Italian dish"},
        {"beach", "Sandy shore by the sea"},
        {"computer", "An electronic computing device"},
        {"keyboard", "An input device"},
        {"guitar", "A musical instrument"},
        {"diamond", "A precious gemstone"},
        {"rainbow", "A colorful arc in the sky"}
    };

    int count = sizeof(wordList) / sizeof(wordList[0]);
    char again;

    do {
        int index = rand() % count;

        const char *word = wordList[index].word;
        const char *hint = wordList[index].hint;

        int len = strlen(word);

        char hiddenWord[MAX_WORD_LENGTH];
        bool letters[26] = {false};

        for (int i = 0; i < len; i++) {
            hiddenWord[i] = '_';
        }

        hiddenWord[len] = '\0';

        int tries = 0;
        bool won = false;

        printf("\n========== HANGMAN GAME ==========\n");
        printf("Guess the hidden word!\n");
        printf("Hint: %s\n", hint);

        while (tries < MAX_TRIES) {

            printf("\n");
            displayWord(hiddenWord);
            displayGuessedLetters(letters);
            drawHangman(tries);

            char guess;

            printf("\nEnter a letter: ");

            if (scanf(" %c", &guess) != 1) {
                return 0;
            }

            guess = tolower((unsigned char)guess);

            if (guess < 'a' || guess > 'z') {
                printf("Please enter a valid alphabet.\n");
                continue;
            }

            if (letters[guess - 'a']) {
                printf("You already guessed this letter!\n");
                continue;
            }

            letters[guess - 'a'] = true;

            bool found = false;

            for (int i = 0; i < len; i++) {
                if (word[i] == guess) {
                    hiddenWord[i] = guess;
                    found = true;
                }
            }

            if (found) {
                printf("Correct guess!\n");
            } else {
                printf("Wrong guess!\n");
                tries++;
            }

            if (strcmp(word, hiddenWord) == 0) {
                won = true;
                break;
            }
        }

        if (won) {
            printf("\nCongratulations! You won!\n");
            printf("The word was: %s\n", word);
        } else {
            drawHangman(tries);
            printf("\nGame Over! You lost.\n");
            printf("The correct word was: %s\n", word);
        }

        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &again);

    } while (tolower((unsigned char)again) == 'y');

    printf("\nThanks for playing Hangman!\n");

    return 0;
}

void displayWord(const char hiddenWord[])
{
    printf("Word: ");

    for (int i = 0; hiddenWord[i] != '\0'; i++) {
        printf("%c ", hiddenWord[i]);
    }

    printf("\n");
}

void displayGuessedLetters(bool letters[])
{
    printf("Guessed letters: ");

    for (int i = 0; i < 26; i++) {
        if (letters[i]) {
            printf("%c ", 'a' + i);
        }
    }

    printf("\n");
}

void drawHangman(int tries)
{
    const char *hangmanParts[] = {
        "     _________",
        "    |         |",
        "    |         O",
        "    |        /|\\",
        "    |        / \\",
        "    |"
    };

    printf("\n");

    for (int i = 0; i <= tries && i < 6; i++) {
        printf("%s\n", hangmanParts[i]);
    }
}
