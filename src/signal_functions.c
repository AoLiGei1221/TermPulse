#include "main.h"

// when user press CTRL + C, program will go here
void c(int signum) {
    int status;
    char response;
    fprintf(stderr, "\nDo you want to quit? (y/n): ");
    fflush(stdout);
    scanf(" %c", &response);
    if (tolower(response) == 'y') {
        //wait for all children processes to end
        // and then we will exit
        while(wait(&status) > 0){}
        exit(0);
    } else {
        return;
    }
}

// I have already handled CTRL + Z in the main function(block)
