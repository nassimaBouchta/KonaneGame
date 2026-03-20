#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "headers.h"

/* Global variable definitions */
char board[SIZE][SIZE];
char player1[30];
char player2[30];
int ground = 0;
int welcomeMenu;
int gameMode;
int exittab;
int startingPlayer;
int hintsPlayer1 = 3;
int hintsPlayer2 = 3;

int main()
{
    firstmenu();
    return 0;
}
