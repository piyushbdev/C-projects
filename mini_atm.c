#include <stdio.h>

int main() {
    const int CORRECT_PIN = 1234;
    int enteredPin;
    int attempts = 0;
    int balance = 1000;
    int choice;
    int amount;

    printf("\n******************************************\n");
    printf("       WELCOME TO MY MINI ATM       \n");
    printf("******************************************\n");


    while (attempts < 3) {
        printf("\nPlease enter your 4-digit security PIN: ");
        if (scanf("%d", &enteredPin) != 1) {
            printf("Invalid input. Numbers only, please.\n");
            while (getchar() != '\n');
            continue;
        }

        if (enteredPin == CORRECT_PIN) {
            printf("Access granted! Loading your account...\n");
            break;
        } else {
            attempts++;
            if (attempts < 3) {
                printf("Incorrect PIN. You have %d attempt(s) left.\n", 3 - attempts);
            } else {
                printf("Maximum attempts reached. Your card is temporarily locked.\n");
                return 0;
            }
        }
    }

\
    while (1) {
        printf("\n-------------- MAIN MENU --------------\n");
        printf("[1] View Account Balance\n");
        printf("[2] Deposit Funds\n");
        printf("[3] Withdraw Cash\n");
        printf("[4] Quit\n");
        printf("Select an option (1-4): ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Please enter a valid number between 1 and 4.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                printf("\n>> Available Balance: Rs. %d\n", balance);
                break;

            case 2:
                printf("\nEnter the amount to deposit: Rs. ");
                scanf("%d", &amount);
                if (amount > 0) {
                    balance += amount;
                    printf(">> Success! Rs. %d added. New Balance: Rs. %d\n", amount, balance);
                } else {
                    printf(">> Error: Deposit amount must be greater than zero..:(\n");
                }
                break;

            case 3:
                printf("\nEnter the amount to withdraw: Rs. ");
                scanf("%d", &amount);
                if (amount <= 0) {
                    printf(">> Error: Withdrawal amount must be greater than zero.\n");
                } else if (amount <= balance) {
                    balance -= amount;
                    printf(">> Please collect your cash (Rs. %d). Remaining Balance: Rs. %d\n", amount, balance);
                } else {
                    printf(">> Transaction declined: Insufficient funds.\n");
                }
                break;

            case 4:
                printf("\nThank you for banking with us. Have a great day!\n");
                return 0;

            default:
                printf("\n>> Invalid selection. Please pick an option from 1 to 4.\n");
        }
    }

    return 0;
}
