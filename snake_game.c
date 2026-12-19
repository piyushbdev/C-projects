#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define MAX_TAIL 100

int x, y, snake_len, foodx, foody, score, last_score;
int tailx[MAX_TAIL], taily[MAX_TAIL];
int gameover;


//Here, STOP/START = 0
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
enum Direction dir;


void setup();
void draw();
void input();
void logic();
void generatefood();

void SetCursorPosition(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void clearScreen() {
    printf("\033[H\033[2J");
    fflush(stdout);
}
void hidecursor(){
    printf("\e[?25l"); 
    fflush(stdout);
}
void showcursor(){
    printf("\e[?25h"); 
    fflush(stdout);
}
void saveLastScore(int s) {
    FILE *file = fopen("last_score.txt", "w");
    if (file != NULL) {
        fprintf(file, "%d", s);
        fclose(file);
    }
}
int loadLastScore() {
    int s = 0;
    FILE *file = fopen("last_score.txt", "r");
    if (file != NULL) {
        fscanf(file, "%d", &s);
        fclose(file);
    }
    return s;
}



int main(){
    int choice;
    printf("====================  Welcome to Snake game  ====================\n");
    printf("============================= Menu ===============================\n");
    printf("1.Play\n");
    printf("2.Last Game score\n");
    printf("3.Exit\n\n");

    printf("Your Choice: ");
    scanf("%d",&choice);

    switch (choice)
    {
    case 1:
        hidecursor();
        clearScreen();
        srand(time(NULL));
        setup();
        while (gameover!=1)
        {
            draw();
            input();
            logic();

            Sleep(100);
        }
        saveLastScore(score);
        clearScreen();
        printf("================================\n");
        printf("================================\n");
        printf("Final Score: %d\n", score);
        printf("\nPress any key to exit...");
        getch();
        printf("-------------------GAME OVER-------------------\n");
        showcursor();
        break;
    case 2:
        last_score = loadLastScore();
        printf("Last Game Score: %d\n", last_score);
        break;

    case 3: printf("Thank you for playing this game.......:)");
    showcursor();
     return 0;

    default: printf("Invalid choice!!");
        break;
    }
    return 0;
}

void generatefood()
{
    foodx = rand() % WIDTH;
    foody = rand() % HEIGHT;
}


void setup(){
    score = 0;
    gameover = 0;
    snake_len=0;
    dir = STOP;
    x = WIDTH/2;
    y = HEIGHT/2;

    generatefood();

}
void draw()
{
    SetCursorPosition(0, 0);

    printf("Score: %d                   \n", score);
    printf("Use Arrow Keys to Move | Press ESC to Exit\n");

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");

    printf("\n");


    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            if (j == 0)
                printf("#"); // Left Wall

            if (i == y && j == x)
                printf("O"); //head
            else if (i == foody && j == foodx)
                printf("*"); // Food
            else
            {
                
                int printTail = 0;
                for (int k = 0; k < snake_len; k++)
                {
                    if (tailx[k] == j && taily[k] == i)
                    {
                        printf("o"); 
                        printTail = 1;
                        break;
                    }
                }
                if (!printTail)
                    printf(" "); 
            }

            if (j == WIDTH - 1)
                printf("#"); 
        }

        printf("\n");
    }

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");

    printf("\n");
}
void input()
{
    if (_kbhit())
    {
        int key = _getch();


        if (key == 27)
        {
            gameover = 1;
            last_score = score;
        }
        else if (key == 224 || key == 0)
        {
            key = _getch();

            switch (key)
            {
            case 75:   // Left Arrow
                if (dir != RIGHT)
                    dir = LEFT;
                break;

            case 77:   // Right Arrow
                if (dir != LEFT)
                    dir = RIGHT;
                break;

            case 72:   // Up Arrow
                if (dir != DOWN)
                    dir = UP;
                break;

            case 80:   // Down Arrow
                if (dir != UP)
                    dir = DOWN;
                break;
            }
        }
    }
}
void logic()
{
    int prevX = tailx[0];
    int prevY = taily[0];

    int prev2X, prev2Y;

    tailx[0] = x;
    taily[0] = y;

    for (int i = 1; i < snake_len; i++)
    {
        prev2X = tailx[i];
        prev2Y = taily[i];

        tailx[i] = prevX;
        taily[i] = prevY;

        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir)
    {
    case LEFT:
        x--;
        break;

    case RIGHT:
        x++;
        break;

    case UP:
        y--;
        break;

    case DOWN:
        y++;
        break;

    default:
        break;
    }

    // Wall Collision
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    {
        gameover = 1;
        last_score = score;
    }

    // Food Collision
    if (x == foodx && y == foody)
    {
        score += 10;

        if (snake_len < MAX_TAIL)
            snake_len++;

        generatefood();
    }

    // Self Collision
    for (int i = 0; i < snake_len; i++)
    {
        if (tailx[i] == x && taily[i] == y)
        {
            gameover = 1;
            last_score = score;
        }
    }
}

