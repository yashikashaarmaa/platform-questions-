#include <string.h>

int lengthOfLongestSubstring(char* s) {
    int last_index[128];
    for (int i = 0; i < 128; i++) {
        last_index[i] = -1;
    }

    int left = 0;
    int max_len = 0;
    int n = (int)strlen(s);

    for (int right = 0; right < n; right++) {
        unsigned char ch = (unsigned char)s[right];

        // Only move left forward; never retreat it behind a prior duplicate jump.
        if (last_index[ch] >= left) {
            left = last_index[ch] + 1;
        }

        last_index[ch] = right;

        int curr_len = right - left + 1;
        if (curr_len > max_len) {
            max_len = curr_len;
        }
    }

    return max_len;
}