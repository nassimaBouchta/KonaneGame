#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "headers.h"

int singleJump(int row, int col, int nextrow, int nextcol);
int checkWin();

/* Finds a random piece that can make a legal move */
int PickPiece(char playerColor)
{
    int startRow = rand() % SIZE;
    int startCol = rand() % SIZE;

    int row = startRow;
    int col = startCol;

    do
    {
        if(board[row][col] == playerColor && pieceHasLegalJump(row, col, playerColor))
        {
            return (row * SIZE) + col;
        }

        col = (col + 1) % SIZE;
        if(col == 0)
        {
            row = (row + 1) % SIZE;
        }
    }
    while(row != startRow || col != startCol);

    return -1;
}

/* Finds all valid jumps for a piece and selects one randomly */
int findRandomJump(int row, int col, char playerColor, int *outRow, int *outCol)
{
    char opponentColor = (playerColor == BLACK) ? WHITE : BLACK;
    int possibleJumps[20][2];
    int jumpCount = 0;

    /* Check right direction */
    int c = col + 1;
    int foundOpponent = 0;

    while(c < SIZE && board[row][c] == opponentColor)
    {
        foundOpponent = 1;
        c++;
    }

    if(foundOpponent && c < SIZE && board[row][c] == EMPTY)
    {
        possibleJumps[jumpCount][0] = row;
        possibleJumps[jumpCount][1] = c;
        jumpCount++;
    }

    /* Check left direction */
    c = col - 1;
    foundOpponent = 0;

    while(c >= 0 && board[row][c] == opponentColor)
    {
        foundOpponent = 1;
        c--;
    }

    if(foundOpponent && c >= 0 && board[row][c] == EMPTY)
    {
        possibleJumps[jumpCount][0] = row;
        possibleJumps[jumpCount][1] = c;
        jumpCount++;
    }

    /* Check down direction */
    int r = row + 1;
    foundOpponent = 0;

    while(r < SIZE && board[r][col] == opponentColor)
    {
        foundOpponent = 1;
        r++;
    }

    if(foundOpponent && r < SIZE && board[r][col] == EMPTY)
    {
        possibleJumps[jumpCount][0] = r;
        possibleJumps[jumpCount][1] = col;
        jumpCount++;
    }

    /* Check up direction */
    r = row - 1;
    foundOpponent = 0;

    while(r >= 0 && board[r][col] == opponentColor)
    {
        foundOpponent = 1;
        r--;
    }

    if(foundOpponent && r >= 0 && board[r][col] == EMPTY)
    {
        possibleJumps[jumpCount][0] = r;
        possibleJumps[jumpCount][1] = col;
        jumpCount++;
    }

    if(jumpCount == 0)
        return 0;

    /* Select one jump randomly */
    int choice = rand() % jumpCount;
    *outRow = possibleJumps[choice][0];
    *outCol = possibleJumps[choice][1];

    return 1;
}

/* AI selects opening move from valid positions */
void firstMove(int *outRow, int *outCol)
{
    int validOpenings[5][2] = {
        {0, 0},
        {0, SIZE - 1},
        {SIZE - 1, 0},
        {SIZE - 1, SIZE - 1},
        {SIZE / 2, SIZE / 2}
    };

    int choice = rand() % 5;
    *outRow = validOpenings[choice][0];
    *outCol = validOpenings[choice][1];
}

/* AI selects adjacent white stone for second opening move */
int secondMove(int previousRow, int previousCol, int *outRow, int *outCol)
{
    int adjacent[4][2];
    int adjCount = 0;

    /* Find all adjacent white stones */
    if(previousRow > 0 && board[previousRow - 1][previousCol] == WHITE)
    {
        adjacent[adjCount][0] = previousRow - 1;
        adjacent[adjCount][1] = previousCol;
        adjCount++;
    }
    if(previousRow < SIZE - 1 && board[previousRow + 1][previousCol] == WHITE)
    {
        adjacent[adjCount][0] = previousRow + 1;
        adjacent[adjCount][1] = previousCol;
        adjCount++;
    }
    if(previousCol > 0 && board[previousRow][previousCol - 1] == WHITE)
    {
        adjacent[adjCount][0] = previousRow;
        adjacent[adjCount][1] = previousCol - 1;
        adjCount++;
    }
    if(previousCol < SIZE - 1 && board[previousRow][previousCol + 1] == WHITE)
    {
        adjacent[adjCount][0] = previousRow;
        adjacent[adjCount][1] = previousCol + 1;
        adjCount++;
    }

    if(adjCount == 0)
        return 0;

    int choice = rand() % adjCount;
    *outRow = adjacent[choice][0];
    *outCol = adjacent[choice][1];

    return 1;
}

/* Main game loop for human vs simple AI mode */
void playingPhaseAI()
{
    int row, col;
    int previousRow, previousCol;
    char input[4];

    srand(time(NULL));

    printf("What's your name?: ");
    scanf("%s", player1);
    strcpy(player2, "AI");

    startingPlayer = (rand() % 2) + 1;

    if(startingPlayer == 1)
    {
        printf("\n%s is Black and starts.\n", player1);
        printf("%s is White.\n\n", player2);
        ground = 2;
    }
    else
    {
        printf("\n%s is Black and starts.\n", player2);
        printf("%s is White.\n\n", player1);
        ground = 1;
    }

    /* Opening phase: Black removes first stone */
    while(1)
    {
        if(startingPlayer == 1)
        {
            printf("%s (Black) removes a stone (e.g. D4): ", player1);
            scanf("%s", input);

            if(!parseCoordinate(input, &row, &col)) continue;

            if(board[row][col] == BLACK && isValidBlackOpening(row, col))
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
        else
        {
            firstMove(&row, &col);
            printf("%s (Black) removes stone at %c%d\n", player2, 'A' + col, row + 1);
            board[row][col] = EMPTY;
            previousRow = row;
            previousCol = col;
            printBoard();
            ground++;
            break;
        }
    }

    /* Opening phase: White removes adjacent stone */
    while(1)
    {
        if(startingPlayer == 1)
        {
            if(secondMove(previousRow, previousCol, &row, &col))
            {
                printf("%s (White) removes adjacent stone at %c%d\n",
                       player2, 'A' + col, row + 1);
                board[row][col] = EMPTY;
                printBoard();
                ground++;
                break;
            }
        }
        else
        {
            printf("%s (White) removes adjacent stone: ", player1);
            scanf("%s", input);

            if(!parseCoordinate(input, &row, &col)) continue;

            if(board[row][col] == WHITE &&
                    isAdjacent(row, col, previousRow, previousCol))
            {
                board[row][col] = EMPTY;
                printBoard();
                ground++;
                break;
            }
            printf("Invalid white removal.\n");
        }
    }

    /* Main game loop */
    while(1)
    {
        int isHumanTurn;
        char humanColor, aiColor;

        if(startingPlayer == 1)
        {
            isHumanTurn = (ground % 2 == 0);
            humanColor = BLACK;
            aiColor = WHITE;
        }
        else
        {
            isHumanTurn = (ground % 2 == 0);
            humanColor = WHITE;
            aiColor = BLACK;
        }

        if(isHumanTurn)
        {
            /* Human player's turn */
            int currentRow, currentCol;

            while(1)
            {
                char current[4];
                printf("\n%s (%s) chose a stone to move: ",
                       player1, (humanColor == BLACK) ? "black" : "white");
                scanf("%s", current);

                if(!parseCoordinate(current, &currentRow, &currentCol)) continue;

                if(board[currentRow][currentCol] != humanColor)
                {
                    printf("That's not your %s stone!\n",
                           (humanColor == BLACK) ? "black" : "white");
                    continue;
                }
                break;
            }

            /* Multi-jump sequence */
            while(1)
            {
                char next[4];
                int nextrow, nextcol;

                printf("Where do you want to jump to? ");
                scanf("%s", next);

                if(!parseCoordinate(next, &nextrow, &nextcol)) continue;

                int jumpResult = singleJump(currentRow, currentCol, nextrow, nextcol);

                if(jumpResult == 0)
                {
                    printf("Invalid move, try again.\n");
                    continue;
                }
                else if(jumpResult == 2)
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
                        while(exittab != 0);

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
            /* AI's turn */
            printf("\n%s (%s) is thinking...\n",
                   player2, (aiColor == BLACK) ? "black" : "white");

            int encoded = PickPiece(aiColor);

            if(encoded == -1)
            {
                printf("AI has no valid moves!\n");
                checkWin();
                do
                {
                    printf("Press 0 to return to menu: ");
                    scanf("%d", &exittab);
                }
                while(exittab != 0);

                if(exittab == 0)
                {
                    playGame();
                }
                return;
            }

            int currentRow = encoded / SIZE;
            int currentCol = encoded % SIZE;

            /* AI multi-jump sequence */
            while(1)
            {
                int toRow, toCol;

                if(findRandomJump(currentRow, currentCol, aiColor, &toRow, &toCol))
                {
                    printf("%s moves from %c%d to %c%d\n",
                           player2, 'A' + currentCol, currentRow + 1,
                           'A' + toCol, toRow + 1);

                    int jumpResult = singleJump(currentRow, currentCol, toRow, toCol);

                    if(jumpResult == 2)
                    {
                        printf("AI continues jumping from %c%d!\n", 'A' + toCol, toRow + 1);
                        printBoard();
                        currentRow = toRow;
                        currentCol = toCol;
                        continue;
                    }
                    else if(jumpResult == 1)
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
                            while(exittab != 0);

                            if(exittab == 0)
                            {
                                playGame();
                            }
                            return;
                        }
                        break;
                    }
                }
                else
                {
                    printf("AI error: No valid jump found!\n");
                    break;
                }
            }
        }
    }
}
