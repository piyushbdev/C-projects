#include <stdio.h>

void sum();
void max();
void min();
void checkEvenOdd();
void factorial();

int main() {
    int option;
    printf("------------CLI UTILITY TOOLKIT------------\n");

    do {
        printf("\nChoose your operation :\n1. Addition\n2. Find Maximum\n3. Find Minimum\n4. Check Even or Odd\n5. Find Factorial\n6. Exit\n");
        scanf("%d", &option);

        switch (option) {
            case 1:
                sum();
                break;
            case 2:
                max();
                break;
            case 3:
                min();
                break;
            case 4:
                checkEvenOdd();
                break;
            case 5:
                factorial();
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Wrong input!\n");
        }
    } while (option != 6);

    return 0;
}


void sum() {
    int a, b;
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);
    printf("Sum of %d and %d = %d\n", a, b, a + b);
}

void max() {
    int a, b;
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);
    printf("Maximum is = %d\n", (a > b) ? a : b);
}

void min() {
    int a, b;
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);
    printf("Minimum is = %d\n", (a < b) ? a : b);
}

void checkEvenOdd() {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);
    printf("%s\n", (n % 2 == 0) ? "Even" : "Odd");
}

void factorial() {
    int n, fact = 1;
    printf("Enter a number: ");
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        fact *= i;
    }
    printf("Factorial of %d = %d\n", n, fact);
}
