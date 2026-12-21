#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>

int main(){
    void *frame_head = __builtin_frame_address(0);
    printf("Current stack frame base: %p\n", frame_head);

    srand((unsigned int)time(NULL));
    int randnum = rand() % 5 + 1;
    printf("Guess the random number (1 - 5): ");
    fflush(stdout);
    char input[8];
    ssize_t bytesRead = read(0,input,512);
    printf("Read %zu bytes!\n", bytesRead);
    int guess = (int)(input[0] - '0');

    printf("%s The number is %i.\n", guess == randnum ? "Correct!" : "Incorrect!",randnum);

    return 0;
}
