#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED

/* Game Constants */
#define SIZE 7          /* Board dimensions (7x7) */
#define BLACK 'B'       /* Black piece character */
#define WHITE 'W'       /* White piece character */
#define EMPTY '.'       /* Empty cell character */

/* Move structure used by Advanced AI */
typedef struct {
    int fromRow;
    int fromCol;
    int toRow;
    int toCol;
    long long resultingBoard;
} Move;

/* Global Variables */
extern char board[SIZE][SIZE];  /* Game board */
extern char player1[30];         /* Player 1 name */
extern char player2[30];         /* Player 2 name */
extern int ground;                /* Current round number */
extern int welcomeMenu;          /* Menu selection */
extern int gameMode;             /* Game mode selection */
extern int exittab;              /* Exit/navigation variable */
extern int startingPlayer;       /* Which player starts (1 or 2) */
extern int hintsPlayer1;         /* Hint counter for player 1 */
extern int hintsPlayer2;         /* Hint counter for player 2 */

/* Menu Functions */
int firstmenu();
void playGame();
void showRules();
void humanMachine();
void humanAdvMachine();
void humanHuman();

/* Game Phase Functions */
void playingPhase();            /* Human vs Human */
void playingPhaseAI();          /* Human vs Simple AI */
void playingPhaseAdvancedAI();  /* Human vs Advanced AI */

/* Board Functions */
void createBoard();
void printBoard();

/* Helper Functions */
int parseCoordinate(char input[], int *row, int *col);
int isValidBlackOpening(int row, int col);
int isAdjacent(int r1, int c1, int r2, int c2);
int isOrthogonal(int r1, int c1, int r2, int c2);
int currentplayer(int round);

/* Win Checking Functions */
int pieceHasLegalJump(int row, int col, char playerColor);
int hasLegalMoves(char playerColor);
int checkWin();

/* AI Functions */
int PickPiece(char playerColor);
int findRandomJump(int row, int col, char playerColor, int *outRow, int *outCol);
void firstMove(int *outRow, int *outCol);
int secondMove(int previousRow, int previousCol, int *outRow, int *outCol);

/* Hint System Functions - reuses Advanced AI */
void getHint(char playerColor, int *fromRow, int *fromCol, int *toRow, int *toCol);
Move findBestMove(char aiColor);  /* Advanced AI function */

#endif
