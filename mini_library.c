#include <stdio.h>
#include <string.h>

int main()
{
    printf("================ MINI LIBRARY SYSTEM ================\n");

    struct Book
    {
        char title[100];
        char author[100];
        int isIssued;
    };

    struct Book books[100] = {
        {"The Rama", "Amish", 0},
        {"Harry potter and the philosophers stone", "J.K. Rowling", 0},
        {"To kill a mockingbird", "Harper Lee", 0},
        {"The Hobbit", "J.R.R. Tolkien", 0},
        {"Pride and Prejudice", "Jane Austen", 0}};
    int Books_count = 5;

    while (1)
    {
        printf("-------MENU--------\n");
        printf("1. Add a Book\n2. View All Books\n3. Issue a Book\n4. Return a Book\n5. Exit\n");

        int input;
        printf("Choose the option (1-5): ");

        if (scanf("%d", &input) != 1)
        {
            while (getchar() != '\n');
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (input)
        {
        case 1:
            if (Books_count >= 100)
            {
                printf("Sorry, the shelf is full! Cannot add more books.\n");
                break;
            }
            printf("Enter Book Name: ");
            scanf(" %99[^\n]", books[Books_count].title);
            printf("Enter Author Name: ");
            scanf(" %99[^\n]", books[Books_count].author);
            books[Books_count].isIssued = 0;
            printf("Done! '%s' has been added to the library.\n", books[Books_count].title);
            Books_count++;
            break;

        case 2:
            printf("\n--- Library Collection ---\n");
            for (int i = 0; i < Books_count; i++)
            {
                printf("Book Number: %d\n", i + 1);
                printf("Book Name: %s\n", books[i].title);
                printf("Author Name: %s\n", books[i].author);
                if (books[i].isIssued == 0)
                {
                    printf("Available!\n\n");
                }
                else
                {
                    printf("Unavailable!\n\n");
                }
            }
            break;

        case 3:
        {
            char search_title[100];
            int found = 0;
            printf("Which book do you want to borrow? ");
            scanf(" %99[^\n]", search_title);

            for (int i = 0; i < Books_count; i++)
            {
                if (strcmp(books[i].title, search_title) == 0)
                {
                    if (books[i].isIssued == 0)
                    {
                        printf("Book issued! Enjoy reading '%s'.\n", books[i].title);
                        books[i].isIssued = 1;
                    }
                    else
                    {
                        printf("Oops, someone already borrowed this book!\n");
                    }
                    found = 1;
                    break;
                }
            }
            if (found == 0)
            {
                printf("Book Not Found -_-, couldn't find that book in the library.\n");
            }
            break;
        }

        case 4:
        {
            char title[100];
            int found = 0;
            printf("Which book are you returning? ");
            scanf(" %99[^\n]", title);

            for (int i = 0; i < Books_count; i++)
            {
                if (strcmp(books[i].title, title) == 0)
                {
                    if (books[i].isIssued == 1)
                    {
                        books[i].isIssued = 0;
                        printf("Thanks! '%s' has been returned successfully.\n", books[i].title);
                    }
                    else
                    {
                        printf("Book wasn't issued in the first place!\n");
                    }
                    found = 1;
                    break;
                }
            }
            if (found == 0)
            {
                printf("Book Not Found -_-\n");
            }
            break;
        }

        case 5:
            printf("Closing library....... See you next time!\n\n");
            return 0;

        default:
            printf("Invalid input! Pick a number between 1 and 5.\n");
        }
    }
    return 0;
}
