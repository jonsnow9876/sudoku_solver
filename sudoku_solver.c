#include <stdio.h>
#include <stdbool.h>

int board[9][9];
int rowMask[9], colMask[9], boxMask[9];

/* box index for (r,c) */
static inline int boxIndex(int r, int c) {
    return (r / 3) * 3 + (c / 3);
}

/* set bit for number n (1..9) */
static inline int bitFor(int n) {
    return 1 << (n - 1);
}

/* initialize masks from board */
void initMasks() {
    for (int i = 0; i < 9; ++i) {
        rowMask[i] = colMask[i] = boxMask[i] = 0;
    }
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            int v = board[r][c];
            if (v != 0) {
                int b = boxIndex(r, c);
                int bmask = bitFor(v);
                rowMask[r] |= bmask;
                colMask[c] |= bmask;
                boxMask[b] |= bmask;
            }
        }
    }
}

/* print board */
void printBoard() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }
}

/* count bits set in 9-bit mask */
static inline int popcount9(int x) {
    return __builtin_popcount(x);
}

/* Solve using backtracking with heuristic (min remaining candidates).
   Returns true if solved. */
bool solve() {
    int bestR = -1, bestC = -1;
    int bestCount = 10; /* more than maximum 9 */
    bool anyEmpty = false;

    /* find empty cell with fewest candidates */
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (board[r][c] == 0) {
                anyEmpty = true;
                int b = boxIndex(r, c);
                int used = rowMask[r] | colMask[c] | boxMask[b];
                int candidates = (~used) & 0x1FF; /* only 9 bits */
                int cnt = popcount9(candidates);
                if (cnt == 0) return false; /* dead end */
                if (cnt < bestCount) {
                    bestCount = cnt;
                    bestR = r;
                    bestC = c;
                    if (bestCount == 1) goto PICKED; /* can't do better */
                }
            }
        }
    }

PICKED:
    if (!anyEmpty) return true; /* solved */

    int bidx = boxIndex(bestR, bestC);
    int used = rowMask[bestR] | colMask[bestC] | boxMask[bidx];
    int candidates = (~used) & 0x1FF;

    /* try each candidate (extract least significant set bit repeatedly) */
    while (candidates) {
        int pickBit = candidates & -candidates; /* lowest set bit */
        int num = __builtin_ctz(pickBit) + 1;   /* number from 1..9 */

        /* place */
        board[bestR][bestC] = num;
        rowMask[bestR] |= pickBit;
        colMask[bestC] |= pickBit;
        boxMask[bidx] |= pickBit;

        if (solve()) return true; /* solved down the line */

        /* undo */
        board[bestR][bestC] = 0;
        rowMask[bestR] &= ~pickBit;
        colMask[bestC] &= ~pickBit;
        boxMask[bidx] &= ~pickBit;

        candidates &= candidates - 1; /* remove lowest set bit */
    }

    return false;
}

int main() {
    /* Input format options:
       - 9 lines each with 9 integers (0-9), separated by spaces, where 0 means empty.
       Example row: 5 3 0 0 7 0 0 0 0
    */
    printf("Enter Sudoku (9 lines, 9 numbers per line; use 0 for empty):\n");
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (scanf("%d", &board[r][c]) != 1) {
                fprintf(stderr, "Invalid input\n");
                return 1;
            }
        }
    }

    initMasks();

    if (solve()) {
        printf("Solved Sudoku:\n");
        printBoard();
    } else {
        printf("No solution exists for the given board.\n");
    }

    return 0;
}
