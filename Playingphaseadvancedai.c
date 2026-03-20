#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include "headers.h"

/* Min/max integer values for minimax algorithm (2^32)*/
#define INT_MIN_VALUE -2147483648
#define INT_MAX_VALUE 2147483647

int singleJump(int row, int col, int nextrow, int nextcol);
int checkWin();
long long boardToBits();

/* Converts bit representation back to the global board */
void bitsToBoard(long long bits)
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            int pos = i * SIZE + j;
            long long cellValue = (long long)pow(2, pos);

            long long shifted = bits / cellValue;

            if(shifted % 2 == 1)
            {
                board[i][j] = ((i + j) % 2 == 0) ? BLACK : WHITE;
            }
            else
            {
                board[i][j] = EMPTY;
            }
        }
    }
}

/* Converts the global board to a bit representation */
long long boardToBits()
{
    long long bits = 0;
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(board[i][j] != EMPTY)
            {
                int pos = i * SIZE + j;
                long long cellValue = (long long)pow(2, pos);
                bits += cellValue;
            }
        }
    }
    return bits;
}

/* Returns the color of a cell based on its position */
char getCellColor(int row, int col)
{
    return ((row + col) % 2 == 0) ? BLACK : WHITE;
}

/* Counts available legal moves for a player on a bit-board */
int countMovesOnBitBoard(long long bits, char playerColor)
{
    char tempBoard[SIZE][SIZE];
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            int pos = i * SIZE + j;
            long long cellValue = (long long)pow(2, pos);
            long long shifted = bits / cellValue;

            if(shifted % 2 == 1)
            {
                tempBoard[i][j] = getCellColor(i, j);
            }
            else
            {
                tempBoard[i][j] = EMPTY;
            }
        }
    }

    int moveCount = 0;
    char opponentColor = (playerColor == BLACK) ? WHITE : BLACK;

    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(tempBoard[i][j] != playerColor) continue;

            /* Check right direction */
            int c = j + 1;
            int foundOpponent = 0;
            while(c < SIZE && tempBoard[i][c] == opponentColor)
            {
                foundOpponent = 1;
                c++;
            }
            if(foundOpponent && c < SIZE && tempBoard[i][c] == EMPTY)
                moveCount++;

            /* Check left direction */
            c = j - 1;
            foundOpponent = 0;
            while(c >= 0 && tempBoard[i][c] == opponentColor)
            {
                foundOpponent = 1;
                c--;
            }
            if(foundOpponent && c >= 0 && tempBoard[i][c] == EMPTY)
                moveCount++;

            /* Check down direction */
            int r = i + 1;
            foundOpponent = 0;
            while(r < SIZE && tempBoard[r][j] == opponentColor)
            {
                foundOpponent = 1;
                r++;
            }
            if(foundOpponent && r < SIZE && tempBoard[r][j] == EMPTY)
                moveCount++;

            /* Check up direction */
            r = i - 1;
            foundOpponent = 0;
            while(r >= 0 && tempBoard[r][j] == opponentColor)
            {
                foundOpponent = 1;
                r--;
            }
            if(foundOpponent && r >= 0 && tempBoard[r][j] == EMPTY)
                moveCount++;
        }
    }

    return moveCount;
}

/* Evaluates board position based on mobility difference */
int evaluatePosition(long long bits, char aiColor)
{
    char opponentColor = (aiColor == BLACK) ? WHITE : BLACK;

    int aiMoves = countMovesOnBitBoard(bits, aiColor);
    int opponentMoves = countMovesOnBitBoard(bits, opponentColor);

    if(opponentMoves == 0)
        return 10000;

    if(aiMoves == 0)
        return -10000;

    return aiMoves - opponentMoves;
}

#define MAX_DEPTH 3

/* Simple minimax without pruning */
int minimax(long long bits, int depth, int isMaximizing, char aiColor);

/* Searches all moves and returns the one with best score */
Move findBestMove(char aiColor)
{
    long long currentBits = boardToBits();

    Move bestMove;
    bestMove.fromRow = -1;
    bestMove.fromCol = -1;
    bestMove.toRow = -1;
    bestMove.toCol = -1;
    bestMove.resultingBoard = currentBits;

    int bestScore = INT_MIN_VALUE;

    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(board[i][j] != aiColor) continue;

            char opponentColor = (aiColor == BLACK) ? WHITE : BLACK;

            /* Check right direction */
            int c = j + 1;
            int foundOpponent = 0;
            while(c < SIZE && board[i][c] == opponentColor)
            {
                foundOpponent = 1;
                c++;
            }
            if(foundOpponent && c < SIZE && board[i][c] == EMPTY)
            {
                char savedBoard[SIZE][SIZE];
                memcpy(savedBoard, board, sizeof(board));

                if(singleJump(i, j, i, c) >= 1)
                {
                    long long newBits = boardToBits();
                    int score = minimax(newBits, MAX_DEPTH - 1, 0, aiColor);

                    if(score > bestScore)
                    {
                        bestScore = score;
                        bestMove.fromRow = i;
                        bestMove.fromCol = j;
                        bestMove.toRow = i;
                        bestMove.toCol = c;
                        bestMove.resultingBoard = newBits;
                    }
                }

                memcpy(board, savedBoard, sizeof(board));
            }

            /* Check left direction */
            c = j - 1;
            foundOpponent = 0;
            while(c >= 0 && board[i][c] == opponentColor)
            {
                foundOpponent = 1;
                c--;
            }
            if(foundOpponent && c >= 0 && board[i][c] == EMPTY)
            {
                char savedBoard[SIZE][SIZE];
                memcpy(savedBoard, board, sizeof(board));

                if(singleJump(i, j, i, c) >= 1)
                {
                    long long newBits = boardToBits();
                    int score = minimax(newBits, MAX_DEPTH - 1, 0, aiColor);

                    if(score > bestScore)
                    {
                        bestScore = score;
                        bestMove.fromRow = i;
                        bestMove.fromCol = j;
                        bestMove.toRow = i;
                        bestMove.toCol = c;
                        bestMove.resultingBoard = newBits;
                    }
                }

                memcpy(board, savedBoard, sizeof(board));
            }

            /* Check down direction */
            int r = i + 1;
            foundOpponent = 0;
            while(r < SIZE && board[r][j] == opponentColor)
            {
                foundOpponent = 1;
                r++;
            }
            if(foundOpponent && r < SIZE && board[r][j] == EMPTY)
            {
                char savedBoard[SIZE][SIZE];
                memcpy(savedBoard, board, sizeof(board));

                if(singleJump(i, j, r, j) >= 1)
                {
                    long long newBits = boardToBits();
                    int score = minimax(newBits, MAX_DEPTH - 1, 0, aiColor);

                    if(score > bestScore)
                    {
                        bestScore = score;
                        bestMove.fromRow = i;
                        bestMove.fromCol = j;
                        bestMove.toRow = r;
                        bestMove.toCol = j;
                        bestMove.resultingBoard = newBits;
                    }
                }

                memcpy(board, savedBoard, sizeof(board));
            }

            /* Check up direction */
            r = i - 1;
            foundOpponent = 0;
            while(r >= 0 && board[r][j] == opponentColor)
            {
                foundOpponent = 1;
                r--;
            }
            if(foundOpponent && r >= 0 && board[r][j] == EMPTY)
            {
                char savedBoard[SIZE][SIZE];
                memcpy(savedBoard, board, sizeof(board));

                if(singleJump(i, j, r, j) >= 1)
                {
                    long long newBits = boardToBits();
                    int score = minimax(newBits, MAX_DEPTH - 1, 0, aiColor);

                    if(score > bestScore)
                    {
                        bestScore = score;
                        bestMove.fromRow = i;
                        bestMove.fromCol = j;
                        bestMove.toRow = r;
                        bestMove.toCol = j;
                        bestMove.resultingBoard = newBits;
                    }
                }

                memcpy(board, savedBoard, sizeof(board));
            }
        }
    }

    printf("AI evaluation: Best move score = %d\n", bestScore);
    return bestMove;
}

/*  minimax algorithm  */
int minimax(long long bits, int depth, int isMaximizing, char aiColor)
{
    /* Base case: reached depth limit */
    if(depth == 0)
    {
        return evaluatePosition(bits, aiColor);
    }

    char opponentColor = (aiColor == BLACK) ? WHITE : BLACK;
    char currentPlayer = isMaximizing ? aiColor : opponentColor;

    /* Check if current player has any moves */
    if(countMovesOnBitBoard(bits, currentPlayer) == 0)
    {
        return isMaximizing ? -10000 : 10000;
    }


   bitsToBoard(bits);

    int bestScore = isMaximizing ? INT_MIN_VALUE : INT_MAX_VALUE;
    char opponentColor2 = (aiColor == BLACK) ? WHITE : BLACK;

    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(board[i][j] != currentPlayer) continue;

            char opponentOfCurrent = (currentPlayer == BLACK) ? WHITE : BLACK;

            int dirs[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
            for(int d = 0; d < 4; d++)
            {
                int r = i, c = j;
                int foundOpp = 0;
                while(1)
                {
                    r += dirs[d][0];
                    c += dirs[d][1];
                    if(r < 0 || r >= SIZE || c < 0 || c >= SIZE) break;
                    if(board[r][c] == opponentOfCurrent) { foundOpp = 1; continue; }
                    if(board[r][c] == EMPTY && foundOpp)
                    {
                        char savedBoard[SIZE][SIZE];
                        memcpy(savedBoard, board, sizeof(board));

                        if(singleJump(i, j, r, c) >= 1)
                        {
                            long long newBits = boardToBits();
                            int score = minimax(newBits, depth - 1, !isMaximizing, aiColor);

                            if(isMaximizing && score > bestScore) bestScore = score;
                            if(!isMaximizing && score < bestScore) bestScore = score;
                        }

                        memcpy(board, savedBoard, sizeof(board));
                    }
                    break;
                }
            }
        }
    }

    return bestScore;
}

/* Main game loop for human vs advanced AI using simple minimax */
void playingPhaseAdvancedAI()
{
    printf("Advanced AI with Minimax algorithm!\n");
    printf("This AI thinks ahead and evaluates positions.\n\n");

    int row, col;
    int previousRow, previousCol;
    char input[4];

    srand(time(NULL));

    printf("What's your name?: ");
    scanf("%s", player1);
    strcpy(player2, "Advanced AI");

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

    createBoard();
    printBoard();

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
            row = SIZE / 2;
            col = SIZE / 2;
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
            if(board[row][col] == WHITE && isAdjacent(row, col, previousRow, previousCol))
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
                        if(exittab == 0) playGame();
                        return;
                    }
                    break;
                }
            }
        }
        else
        {
            /* AI's turn */
            printf("\n%s (%s) is calculating best move...\n",
                   player2, (aiColor == BLACK) ? "black" : "white");

            Move bestMove = findBestMove(aiColor);

            if(bestMove.fromRow == -1)
            {
                printf("AI has no valid moves!\n");
                checkWin();
                do
                {
                    printf("Press 0 to return to menu: ");
                    scanf("%d", &exittab);
                }
                while(exittab != 0);
                if(exittab == 0) playGame();
                return;
            }

            printf("%s moves from %c%d to %c%d\n",
                   player2,
                   'A' + bestMove.fromCol, bestMove.fromRow + 1,
                   'A' + bestMove.toCol, bestMove.toRow + 1);

            bitsToBoard(bestMove.resultingBoard);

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
                if(exittab == 0) playGame();
                return;
            }
        }
    }
}
