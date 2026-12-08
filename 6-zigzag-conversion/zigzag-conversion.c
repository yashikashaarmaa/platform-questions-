#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

char* convert(char* s, int numRows) {
    int n = (int)strlen(s);
    if (numRows <= 1 || n <= numRows) {
        char* direct = (char*)malloc((size_t)n + 1);
        if (!direct) {
            return NULL;
        }
        memcpy(direct, s, (size_t)n + 1);
        return direct;
    }

    char** rows = (char**)malloc((size_t)numRows * sizeof(char*));
    int* rowLen = (int*)calloc((size_t)numRows, sizeof(int));
    char* result = (char*)malloc((size_t)n + 1);

    if (!rows || !rowLen || !result) {
        free(rows);
        free(rowLen);
        free(result);
        return NULL;
    }

    for (int r = 0; r < numRows; r++) {
        rows[r] = (char*)malloc((size_t)n + 1);
        if (!rows[r]) {
            for (int prev = 0; prev < r; prev++) {
                free(rows[prev]);
            }
            free(rows);
            free(rowLen);
            free(result);
            return NULL;
        }
    }

    int curRow = 0;
    bool goingDown = false;

    for (int i = 0; i < n; i++) {
        rows[curRow][rowLen[curRow]++] = s[i];
        if (curRow == 0 || curRow == numRows - 1) {
            goingDown = !goingDown;
        }
        curRow += goingDown ? 1 : -1;
    }

    int pos = 0;
    for (int r = 0; r < numRows; r++) {
        memcpy(result + pos, rows[r], (size_t)rowLen[r]);
        pos += rowLen[r];
        free(rows[r]);
    }
    result[n] = '\0';

    free(rows);
    free(rowLen);
    return result;
}