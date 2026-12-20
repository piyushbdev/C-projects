
#include <stdio.h>
#include <ctype.h>

int checkWin(char board[3][3]); 

int main()
{
    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };

    printf("=============== TIC TAC TOE ===============\n");

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf(" %c ", board[i][j]);
        }
        printf("\n");
    }

    int count = 0;
    char current_player = 'X';

    while (1)
    {
        printf("\nPlayer %c's turn\n", current_player);

        int choice;
        printf("Choose a box/cell (1-9): ");


        if (scanf("%d", &choice) != 1)
        {
            printf("Please enter a number!\n");

            while (getchar() != '\n');
            continue;
        }

        if (choice < 1 || choice > 9)
        {
            printf("Invalid choice!\n");
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (isdigit((unsigned char)board[row][col]))
        {
            board[row][col] = current_player;
        }
        else
        {
            printf("Cell already taken! Please try again.\n");
            continue;
        }

        
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                printf(" %c ", board[i][j]);
            }
            printf("\n");
        }

        count++;


        if (checkWin(board) == 1)
        {
            printf("Player %c Won! Congrats!\n", current_player);
            return 0;  
        }

        if (count == 9)
        {
            printf("Oops! It's a draw!\n");
            return 0;  
        }

        if (current_player == 'X')
            current_player = 'O';
        else
            current_player = 'X';
    }

    return 0;
}

int checkWin(char board[3][3])
{
        for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2] &&
            !isdigit((unsigned char)board[i][0]))
            return 1;
    }


    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] == board[1][j] &&
            board[1][j] == board[2][j] &&
            !isdigit((unsigned char)board[0][j]))
            return 1;
    }


    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2] &&
        !isdigit((unsigned char)board[1][1]))
        return 1;

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0] &&
        !isdigit((unsigned char)board[1][1]))
        return 1;

    return 0;
}
