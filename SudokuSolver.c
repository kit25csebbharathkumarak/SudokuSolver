#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifdef _WIN32
#include <conio.h>
#endif
#define N 9
void printGrid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        if (row % 3 == 0)
            printf("+-------+-------+-------+\n");
        for (int col = 0; col < N; col++) {
            if (col % 3 == 0) printf("| ");
            if (grid[row][col] == 0)
                printf(". ");
            else
                printf("%d ", grid[row][col]);
        }
        printf("|\n");
    }
    printf("+-------+-------+-------+\n");
}
int isSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++)
        if (grid[row][x] == num || grid[x][col] == num)
            return 0;
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num)
                return 0;
    return 1;
}
int findEmpty(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++)
        for (*col = 0; *col < N; (*col)++)
            if (grid[*row][*col] == 0)
                return 1;
    return 0;
}

void solveAllSudoku(int grid[N][N], long *solutions) {
    int row, col;
    if (!findEmpty(grid, &row, &col)) {
        (*solutions)++;
        printf("\n--- Solution %ld ---\n", *solutions);
        printGrid(grid);
        return; 
    }

    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;
            solveAllSudoku(grid, solutions);
            grid[row][col] = 0; 
        }
    }
}
void clearLine(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {  }
}

int readGrid(int grid[N][N]);

int readDigitToken(int *out) {
    char buf[32];
    if (scanf("%31s", buf) != 1) return 0;                
    size_t len = strlen(buf);

    if (len != 1) return -1;
    if (!isdigit((unsigned char)buf[0])) return -1;

    int v = buf[0] - '0';
    if (v < 0 || v > 9) return -1;

    *out = v;
    return 1;
}


int readYesNo(void) {
    char buf[16];
    while (1) {
        if (scanf("%15s", buf) != 1) { clearLine(); return 0; }
        
        for (char *p = buf; *p; ++p) *p = (char)tolower((unsigned char)*p);
        if (strcmp(buf, "y") == 0 || strcmp(buf, "yes") == 0) return 1;
        if (strcmp(buf, "n") == 0 || strcmp(buf, "no") == 0) return 0;
        printf("Invalid choice. Please enter only Yes or No (y/n): ");
        clearLine();
    }
}


int main(void) {
    int grid[N][N];
    int runAgain = 1;

    while (runAgain) {
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                grid[i][j] = 0;

        int valid = 1;
        printf("Enter 81 tokens (0-9) row-wise. Use 0 for empty cells.\n");
        printf("Tip: Single digits only. No decimals or special characters allowed.\n");

        while (1) {
            int r = readGrid(grid);
            if (r == 1) {
                valid = 1;
            } else if (r == -1) {
                valid = 0;
                printf("\nInvalid input detected. Only digits 0-9 (and whitespace) are allowed — no floats, decimals, letters or special characters.\n");
                clearLine();
            } else {
                valid = 0;
                printf("\nError or EOF encountered while reading input.\n");
            }

            if (!valid) {
                printf("\nPlease re-enter the 81 digits (0-9) row-wise — you may enter them without spaces.\n");
                continue;
            }
            break;
        }

        printf("\nEntered Sudoku grid:\n");
        printGrid(grid);
        long solutions = 0;
        solveAllSudoku(grid, &solutions);
        if (solutions == 0) {
            printf("\nNo solution exists.\n");
        } else {
            printf("\nTotal solutions found: %ld\n", solutions);
        }

        printf("\nDo you want to run again? (Yes/No): ");
        runAgain = readYesNo();
        if (!runAgain) {
            printf("\nPress any key to exit...\n");
            fflush(stdout);
            clearLine();
    #ifdef _WIN32
            (void)getch();
    #else
            (void)getchar();
    #endif
        }
    }

    return 0;
}

int readGrid(int grid[N][N]) {
    int pos = 0; /* 0..80 */
    int ch;

    while (pos < N * N) {
        ch = getchar();
        if (ch == EOF) {
            return 0;
        }

        if (isspace((unsigned char)ch)) {
            continue;
        }

        if (isdigit((unsigned char)ch)) {
            grid[pos / N][pos % N] = ch - '0';
            ++pos;
            continue;
        }
        int row = pos / N + 1;
        int col = pos % N + 1;
        printf("\nInvalid input for row %d, col %d: '%c'\n", row, col, (char)ch);
        clearLine();
        int corrected = -1;
        while (1) {
            printf("Please enter a digit (0-9) for row %d col %d: ", row, col);
            fflush(stdout);
            int r = readDigitToken(&corrected);
            if (r == 1) {
                grid[pos / N][pos % N] = corrected;
                ++pos;
                break;
            } else if (r == 0) {
                return 0;
            } else {
                printf("Invalid entry — only a single digit 0-9 is allowed.\n");
                clearLine();
                continue;
            }
        }
    }

    return 1;
}