
#include <stdio.h>
#include <string.h>

#define FILE_NAME "expenses.txt"

struct Expense {
    int id;
    char item[50];
    char category[30];
    float amount;
};

void addExpense() {
    FILE *file;
    struct Expense expense;

    file = fopen(FILE_NAME, "a");

    if (file == NULL) {
        printf("Couldn't open the file.\n");
        return;
    }

    printf("\nEnter expense ID: ");
    scanf("%d", &expense.id);

    printf("What did you spend on? ");
    scanf(" %49[^\n]", expense.item);

    printf("Enter category (Food/Travel/Shopping/Other): ");
    scanf(" %29s", expense.category);

    printf("Enter amount: Rs. ");
    scanf("%f", &expense.amount);

    if (expense.amount <= 0) {
        printf("Please enter a valid amount.\n");
        fclose(file);
        return;
    }

    fprintf(file, "%d | %s | %s | %.2f\n", expense.id, expense.item, expense.category, expense.amount);

    fclose(file);

    printf("\nExpense saved successfully!\n");
}

void viewExpenses() {
    FILE *file = fopen(FILE_NAME, "r");
    struct Expense expense;
    int found = 0;

    if (file == NULL) {
        printf("\nNo expenses recorded yet.\n");
        return;
    }

    printf("\n========== YOUR EXPENSES ==========\n");

    printf("%-5s %-20s %-15s %s\n",
           "ID", "Item", "Category", "Amount");

    while (fscanf(file, "%d|%49[^|]|%29[^|]|%f", &expense.id, expense.item, expense.category, &expense.amount) == 4) {

        printf("%-5d %-20s %-15s Rs. %.2f\n", expense.id, expense.item, expense.category, expense.amount);

        found = 1;
    }

    if (!found)
        printf("No expenses found.\n");

    fclose(file);
}

void searchCategory() {
    FILE *file = fopen(FILE_NAME, "r");
    struct Expense expense;
    char category[30];
    int found = 0;

    if (file == NULL) {
        printf("No expense records found.\n");
        return;
    }

    printf("Enter category to search: ");
    scanf(" %29s", category);

    printf("\nExpenses in %s:\n", category);

    while (fscanf(file, "%d | %49[^|] | %29[^|] | %f", &expense.id, expense.item, expense.category, &expense.amount) == 4) {

        if (strcmp(expense.category, category) == 0) {
            printf("%s - Rs. %.2f\n",
                   expense.item, expense.amount);
            found = 1;
        }
    }

    if (!found)
        printf("No expenses in this category.\n");

    fclose(file);
}

void totalSpending() {
    FILE *file = fopen(FILE_NAME, "r");
    struct Expense expense;
    float total = 0;

    if (file == NULL) {
        printf("No expense records found.\n");
        return;
    }

    while (fscanf(file, "%d | %49[^|] | %29[^|] | %f",&expense.id, expense.item, expense.category, &expense.amount) == 4) {
        total += expense.amount;
    }

    printf("\nYour total spending is Rs. %.2f\n", total);

    fclose(file);
}

void highestExpense() {
    FILE *file = fopen(FILE_NAME, "r");
    struct Expense expense, highest;
    int found = 0;

    if (file == NULL) {
        printf("No expense records found.\n");
        return;
    }

    while (fscanf(file, "%d | %49[^|] | %29[^|] | %f", &expense.id, expense.item, expense.category, &expense.amount) == 4) {

        if (!found || expense.amount > highest.amount) {
            highest = expense;
            found = 1;
        }
    }

    if (found) {
        printf("\nHighest Expense:\n");
        printf("Item: %s\n", highest.item);
        printf("Category: %s\n", highest.category);
        printf("Amount: Rs. %.2f\n", highest.amount);
    } else {
        printf("No expenses available.\n");
    }

    fclose(file);
}

void deleteExpense() {
    FILE *file = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");

    struct Expense expense;
    int id, found = 0;

    if (file == NULL || temp == NULL) {
        printf("Couldn't open the files.\n");

        if (file != NULL) fclose(file);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("Enter expense ID to delete: ");
    scanf("%d", &id);

    while (fscanf(file, "%d | %49[^|] | %29[^|] | %f", &expense.id, expense.item, expense.category, &expense.amount) == 4) {

        if (expense.id == id) {
            found = 1;
            continue;
        }

        fprintf(temp, "%d | %s | %s | %.2f\n", expense.id, expense.item, expense.category, expense.amount);
    }

    fclose(file);
    fclose(temp);

    if (found) {
        remove(FILE_NAME);
        rename("temp.txt", FILE_NAME);
        printf("Expense deleted.\n");
    } else {
        remove("temp.txt");
        printf("Expense ID not found.\n");
    }
}

int main() {
    int choice;

    while (1){
        printf("\n======================================\n");
        printf("        PERSONAL EXPENSE TRACKER        \n");
        printf("========================================\n");

        printf("1. Add an expense\n");
        printf("2. View all expenses\n");
        printf("3. Search by category\n");
        printf("4. Calculate total spending\n");
        printf("5. Find highest expense\n");
        printf("6. Delete an expense\n");
        printf("7. Exit\n");

        printf("\nWhat would you like to do?\n");
        printf("Enter option: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {
            case 1:
                addExpense();
                break;

            case 2:
                viewExpenses();
                break;

            case 3:
                searchCategory();
                break;

            case 4:
                totalSpending();
                break;

            case 5:
                highestExpense();
                break;

            case 6:
                deleteExpense();
                break;

            case 7:
                printf("\nThanks for using Expense Tracker!\n");
                return 0;

            default:
                printf("\nPlease choose a valid option.\n");
        }

    }

    return 0;
}
