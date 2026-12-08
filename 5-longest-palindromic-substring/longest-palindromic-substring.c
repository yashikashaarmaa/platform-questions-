#include <stdlib.h>
#include <string.h>

static void expandAroundCenter(const char* s, int n, int left, int right, int* bestStart, int* bestLen) {
    while (left >= 0 && right < n && s[left] == s[right]) {
        left--;
        right++;
    }

    int curLen = right - left - 1;
    if (curLen > *bestLen) {
        *bestLen = curLen;
        *bestStart = left + 1;
    }
}

char* longestPalindrome(char* s) {
    int n = (int)strlen(s);
    if (n == 0) {
        char* empty = (char*)malloc(1);
        if (empty) {
            empty[0] = '\0';
        }
        return empty;
    }

    int bestStart = 0;
    int bestLen = 1;

    for (int i = 0; i < n; i++) {
        expandAroundCenter(s, n, i, i, &bestStart, &bestLen);
        expandAroundCenter(s, n, i, i + 1, &bestStart, &bestLen);
    }

    char* ans = (char*)malloc((size_t)bestLen + 1);
    if (!ans) {
        return NULL;
    }

    memcpy(ans, s + bestStart, (size_t)bestLen);
    ans[bestLen] = '\0';
    return ans;
}