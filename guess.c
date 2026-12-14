#include<stdio.h>
#include<stdlib.h>
#include<time.h>


int main(int argc, char const *argv[])
{
    srand(time(NULL));
    int n = rand()%100 + 1;
    printf("I'm thinking of a number between 1 and 100.\n");
    


    return 0;
}
