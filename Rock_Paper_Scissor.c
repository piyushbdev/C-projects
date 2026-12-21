#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int choice, comp;

    srand(time(NULL));

    printf("===================== Rock, Paper, Scissors =====================\n");
    printf("1. Rock\n");
    printf("2. Paper\n");
    printf("3. Scissors\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &choice);


    if (choice < 1 || choice > 3) {
        printf("Invalid choice! Please enter 1, 2, or 3.\n");
        return 1;
    }

    comp = (rand() % 3) + 1;

    // Display choices
    char *choices[] = {"", "Rock", "Paper", "Scissors"};
    printf("You chose: %s\n", choices[choice]);
    printf("Computer chose: %s\n", choices[comp]);

    if (choice == comp) {
        printf("Result: It's a tie!\n");
    } else if ((choice == 1 && comp == 3) ||
               (choice == 2 && comp == 1) ||
               (choice == 3 && comp == 2)) {
        printf("Result: You win!\n");
    } else {
        printf("Result: Computer wins!\n");
    }

    return 0;
}