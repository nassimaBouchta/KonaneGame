#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "headers.h"

int singleJump(int row, int col, int nextrow, int nextcol);
int checkWin();

/* Main game loop for human vs human mode with hint system support */
void playingPhase()
{
    int row, col;
    int previousRow, previousCol;
    char input[4];
    currentplayer(ground);

    /* Opening phase: Black removes first stone */
    while (1)
    {
        if (startingPlayer == 1)
            printf("%s (Black) removes a stone (e.g. D4): ", player1);
        else
            printf("%s (Black) removes a stone (e.g. D4): ", player2);

        scanf("%s", input);

        if (!parseCoordinate(input, &row, &col)) continue;

        if (board[row][col] == BLACK && isValidBlackOpening(row, col))
        {
            board[row][col] = EMPTY;
            previousRow = row;
            previousCol = col;
            printBoard();
            ground++;
            break;
        }

        printf("Invalid opening move.\n");
    }

    /* Opening phase: White removes adjacent stone */
    while (1)
    {
        if (startingPlayer == 1)
            printf("%s (White) removes adjacent stone: ", player2);
        else
            printf("%s (White) removes adjacent stone: ", player1);

        scanf("%s", input);

        if (!parseCoordinate(input, &row, &col)) continue;

        if (board[row][col] == WHITE &&
                isAdjacent(row, col, previousRow, previousCol))
        {
            board[row][col] = EMPTY;
            previousRow = row;
            previousCol = col;
            printBoard();
            ground=4;
            break;
        }

        printf("Invalid white removal.\n");
    }

    /* Main game loop with alternating turns */
    while(1)
    {
        if (startingPlayer == 1)
        {
            if (currentplayer(ground)==1)
            {
                /* Player 1's turn (BLACK pieces) */
                int currentRow, currentCol;

                /* Get piece to move (with hint support) */
                while(1)
                {
                    char current[4];
                    printf("\n%s (black) chose a stone to move (or type 911 for a hint): ", player1);
                    scanf("%s", current);

                    /* Handle hint request */
                    if(strcmp(current, "911") == 0)
                    {
                        if(hintsPlayer1 > 0)
                        {
                            int hintFromRow, hintFromCol, hintToRow, hintToCol;
                            getHint(BLACK, &hintFromRow, &hintFromCol, &hintToRow, &hintToCol);

                            if(hintFromRow != -1)
                            {
                                printf("\n HINT: Move from %c%d to %c%d\n",
                                       'A' + hintFromCol, hintFromRow + 1,
                                       'A' + hintToCol, hintToRow + 1);
                                hintsPlayer1--;
                                printf("   (You have %d hint(s) remaining)\n\n", hintsPlayer1);
                            }
                            else
                            {
                                printf("No valid moves available!\n");
                            }
                        }
                        else
                        {
                            printf(" Sorry! You've used all your hints (0 remaining)\n");
                        }
                        continue;
                    }

                    if (!parseCoordinate(current, &currentRow, &currentCol)) continue;

                    if (board[currentRow][currentCol]!=BLACK)
                    {
                        printf("That's not your black stone!\n");
                        continue;
                    }
                    break;
                }

                /* Execute multi-jump sequence */
                while(1)
                {
                    char next[4];
                    int nextrow, nextcol;

                    printf("Where do you want to jump to? ");
                    scanf("%s", next);

                    if (!parseCoordinate(next, &nextrow, &nextcol)) continue;

                    int jumpResult = singleJump(currentRow, currentCol, nextrow, nextcol);

                    if (jumpResult == 0)
                    {
                        printf("Invalid move, try again.\n");
                        continue;
                    }
                    else if (jumpResult == 2)
                    {
                        /* Must continue jumping */
                        printf("You must continue jumping from %c%d!\n", 'A' + nextcol, nextrow + 1);
                        printBoard();
                        currentRow = nextrow;
                        currentCol = nextcol;
                        continue;
                    }
                    else
                    {
                        /* Turn complete */
                        printBoard();
                        ground++;

                        if(checkWin())
                        {
                            do
                            {
                                printf("Press 0 to return to menu: ");
                                scanf("%d", &exittab);
                            }
                            while(exittab!=0);

                            if(exittab == 0)
                            {
                                playGame();
                            }
                            return;
                        }
                        break;
                    }
                }
            }
            else
            {
                /* Player 2's turn (WHITE pieces) */
                int currentRow, currentCol;

                while(1)
                {
                    char current[4];
                    printf("\n%s (white) chose a stone to move (or type 911 for a hint): ", player2);
                    scanf("%s", current);

                    if(strcmp(current, "911") == 0)
                    {
                        if(hintsPlayer2 > 0)
                        {
                            int hintFromRow, hintFromCol, hintToRow, hintToCol;
                            getHint(WHITE, &hintFromRow, &hintFromCol, &hintToRow, &hintToCol);

                            if(hintFromRow != -1)
                            {
                                printf("\n HINT: Move from %c%d to %c%d\n",
                                       'A' + hintFromCol, hintFromRow + 1,
                                       'A' + hintToCol, hintToRow + 1);
                                hintsPlayer2--;
                                printf("   (You have %d hint(s) remaining)\n\n", hintsPlayer2);
                            }
                            else
                            {
                                printf("No valid moves available!\n");
                            }
                        }
                        else
                        {
                            printf(" Sorry! You've used all your hints (0 remaining)\n");
                        }
                        continue;
                    }

                    if (!parseCoordinate(current, &currentRow, &currentCol)) continue;

                    if (board[currentRow][currentCol]!=WHITE)
                    {
                        printf("That's not your white stone!\n");
                        continue;
                    }
                    break;
                }

                while(1)
                {
                    char next[4];
                    int nextrow, nextcol;

                    printf("Where do you want to jump to? ");
                    scanf("%s", next);

                    if (!parseCoordinate(next, &nextrow, &nextcol)) continue;

                    int jumpResult = singleJump(currentRow, currentCol, nextrow, nextcol);

                    if (jumpResult == 0)
                    {
                        printf("Invalid move, try again.\n");
                        continue;
                    }
                    else if (jumpResult == 2)
                    {
                        printf("You must continue jumping from %c%d!\n", 'A' + nextcol, nextrow + 1);
                        printBoard();
                        currentRow = nextrow;
                        currentCol = nextcol;
                        continue;
                    }
                    else
                    {
                        printBoard();
                        ground++;

                        if(checkWin())
                        {
                            do
                            {
                                printf("Press 0 to return to menu: ");
                                scanf("%d", &exittab);
                            }
                            while(exittab!=0);

                            if(exittab == 0)
                            {
                                playGame();
                            }
                            return;
                        }
                        break;
                    }
                }
            }
        }
        else
        {
            /* When startingPlayer == 2, roles are reversed */
            if (currentplayer(ground)==1)
            {
                /* Player 2 has BLACK pieces */
                int currentRow, currentCol;

                while(1)
                {
                    char current[4];
                    printf("\n%s (black) chose a stone to move (or type 911 for a hint): ", player2);
                    scanf("%s", current);

                    if(strcmp(current, "911") == 0)
                    {
                        if(hintsPlayer2 > 0)
                        {
                            int hintFromRow, hintFromCol, hintToRow, hintToCol;
                            getHint(BLACK, &hintFromRow, &hintFromCol, &hintToRow, &hintToCol);

                            if(hintFromRow != -1)
                            {
                                printf("\n HINT: Move from %c%d to %c%d\n",
                                       'A' + hintFromCol, hintFromRow + 1,
                                       'A' + hintToCol, hintToRow + 1);
                                hintsPlayer2--;
                                printf("   (You have %d hint(s) remaining)\n\n", hintsPlayer2);
                            }
                            else
                            {
                                printf("No valid moves available!\n");
                            }
                        }
                        else
                        {
                            printf("Sorry! You've used all your hints (0 remaining)\n");
                        }
                        continue;
                    }

                    if (!parseCoordinate(current, &currentRow, &currentCol)) continue;

                    if (board[currentRow][currentCol]!=BLACK)
                    {
                        printf("That's not your black stone!\n");
                        continue;
                    }
                    break;
                }

                while(1)
                {
                    char next[4];
                    int nextrow, nextcol;

                    printf("Where do you want to jump to? ");
                    scanf("%s", next);

                    if (!parseCoordinate(next, &nextrow, &nextcol)) continue;

                    int jumpResult = singleJump(currentRow, currentCol, nextrow, nextcol);

                    if (jumpResult == 0)
                    {
                        printf("Invalid move, try again.\n");
                        continue;
                    }
                    else if (jumpResult == 2)
                    {
                        printf("You must continue jumping from %c%d!\n", 'A' + nextcol, nextrow + 1);
                        printBoard();
                        currentRow = nextrow;
                        currentCol = nextcol;
                        continue;
                    }
                    else
                    {
                        printBoard();
                        ground++;

                        if(checkWin())
                        {
                            do
                            {
                                printf("Press 0 to return to menu: ");
                                scanf("%d", &exittab);
                            }
                            while(exittab!=0);

                            if(exittab == 0)
                            {
                                playGame();
                            }
                            return;
                        }
                        break;
                    }
                }
            }
            else
            {
                /* Player 1 has WHITE pieces */
                int currentRow, currentCol;

                while(1)
                {
                    char current[4];
                    printf("\n%s (white) chose a stone to move (or type 911 for a hint): ", player1);
                    scanf("%s", current);

                    if(strcmp(current, "911") == 0)
                    {
                        if(hintsPlayer1 > 0)
                        {
                            int hintFromRow, hintFromCol, hintToRow, hintToCol;
                            getHint(WHITE, &hintFromRow, &hintFromCol, &hintToRow, &hintToCol);

                            if(hintFromRow != -1)
                            {
                                printf("\n HINT: Move from %c%d to %c%d\n",
                                       'A' + hintFromCol, hintFromRow + 1,
                                       'A' + hintToCol, hintToRow + 1);
                                hintsPlayer1--;
                                printf("   (You have %d hint(s) remaining)\n\n", hintsPlayer1);
                            }
                            else
                            {
                                printf("No valid moves available!\n");
                            }
                        }
                        else
                        {
                            printf("Sorry! You've used all your hints (0 remaining)\n");
                        }
                        continue;
                    }

                    if (!parseCoordinate(current, &currentRow, &currentCol)) continue;

                    if (board[currentRow][currentCol]!=WHITE)
                    {
                        printf("That's not your white stone!\n");
                        continue;
                    }
                    break;
                }

                while(1)
                {
                    char next[4];
                    int nextrow, nextcol;

                    printf("Where do you want to jump to? ");
                    scanf("%s", next);

                    if (!parseCoordinate(next, &nextrow, &nextcol)) continue;

                    int jumpResult = singleJump(currentRow, currentCol, nextrow, nextcol);

                    if (jumpResult == 0)
                    {
                        printf("Invalid move, try again.\n");
                        continue;
                    }
                    else if (jumpResult == 2)
                    {
                        printf("You must continue jumping from %c%d!\n", 'A' + nextcol, nextrow + 1);
                        printBoard();
                        currentRow = nextrow;
                        currentCol = nextcol;
                        continue;
                    }
                    else
                    {
                        printBoard();
                        ground++;

                        if(checkWin())
                        {
                            do
                            {
                                printf("Press 0 to return to menu: ");
                                scanf("%d", &exittab);
                            }
                            while(exittab!=0);

                            if(exittab == 0)
                            {
                                playGame();
                            }
                            return;
                        }
                        break;
                    }
                }
            }
        }
    }
}
