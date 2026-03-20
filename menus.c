#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "headers.h"

/* Displays the main menu and handles user selection */
int firstmenu()
{
    printf("Welcome to Konane\n");
    printf("\n1. Play\n2. Rules\n0. Exit\n");
    scanf("%d", &welcomeMenu);
    switch (welcomeMenu)
    {
    case 1:
        printf("wanna play against a friend or against the machine?!");
        playGame();
        break;
    case 2:
        showRules();
        break;
    case 0:
        return 0;
        break;
    }
    return 0;
}

/* Displays the game rules */
void showRules()
{
    printf("\nHere are the main things you need to know to get started!\n(You can always type 0 to go back to previous menu)\n");
    printf("\nGame Objective:\n The objective of Konane is to be the last player to make a legal move. You win by strategically blocking your opponent so they have no jumps remaining on their turn\n");
    printf("\nThe Board:\nThe game is played on a 7x7 grid completely filled with alternating black and white stones.\n");
    printf("\nStarting Player:\nBlack always moves first.\n");
    printf("\nThe Opening:\n1. Black must remove one stone from a valid starting position: any corner (A1, A7, G1, G7) or the center (D4).\n2. White then removes one white stone adjacent to the space Black just cleared.\n3. This creates the empty spaces needed to begin jumping.\n");
    printf("\nHow to Play:\nOnce the opening stones are removed, players take turns capturing opponent pieces:\nMovement:\nYou must move by jumping over an adjacent opponent's stone into an empty space immediately beyond it.\nDirection:\nJumps must be strictly orthogonal (Up, Down, Left, or Right).\nNo Diagonals:\nMoving or jumping diagonally is strictly forbidden.\nCapturing:\nEvery jumped stone is removed from the board permanently.");
    printf("\nMandatory Multi-Jumps:\nIf your stone lands and can immediately perform another jump, you must continue jumping in the same turn.\nTurn End:\nYour turn only ends once your moving stone has no more legal captures available.\nNo Move is Loss:\nIf it is your turn and you cannot perform any legal jumps, you immediately lose the game.\n");
    scanf("%d", &exittab);
    if(exittab == 0)
    {
        firstmenu();
    }
}

/* Displays game mode selection menu */
void playGame()
{
    printf("\n1.Human vs Human\n2.Human vs machine\n3.Human vs machine(advanced)\n0.Back to previous menu\n");
    scanf("%d", &gameMode);
    switch (gameMode)
    {
    case 1:
        printf("\nHere we go!\n");
        humanHuman();
        break;
    case 2:
        printf("\nHere we go!\n");
        humanMachine();
        break;
    case 3:
        printf("\nHere we go!\n");
        humanAdvMachine();
        break;
    case 0:
        firstmenu();
    }
}

/* Sets up and starts human vs human mode */
void humanHuman()
{
    printf("You can always type 0 to go back to the previous menu\n");
    printf(" Type '911' when choosing a stone to get a hint! (3 hints per player)\n\n");

    hintsPlayer1 = 3;
    hintsPlayer2 = 3;

    createBoard();
    printBoard();
    playingPhase();
    scanf("%d", &exittab);
    if(exittab == 0)
    {
        playGame();
    }
}

/* Sets up and starts human vs basic AI mode */
void humanMachine()
{
    printf("You can always type 0 to go back to the previous menu\n");
    printf("Get ready to play against the AI!\n\n");

    createBoard();
    printBoard();
    playingPhaseAI();

    if(exittab == 0)
    {
        playGame();
    }
}

/* Sets up and starts human vs advanced AI mode */
void humanAdvMachine()
{
    printf("You can always type 0 to go back to the previous menu\n");
    printf("Prepare to face an intelligent opponent!\n\n");

    playingPhaseAdvancedAI();

    if(exittab == 0)
    {
        playGame();
    }
}
