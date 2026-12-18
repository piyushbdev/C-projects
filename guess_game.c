#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main(){
    int number, guess;
    srand(time(NULL));
    number = (rand()%100)+1;

        printf("===================Welcome to the Guess Game===================\n");

    do
    {
        printf("Enter your guess (1-100): ");
        scanf("%d",&guess);

        if(number > guess){
            printf("Try higher!!");
        }
        else if (number<guess)
        {
            printf("Try lower!!");
        }
        else printf("YAYY!! Your entered guess is right....");
    } while (number != guess);
    return 0;
}