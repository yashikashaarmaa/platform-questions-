#include <stdbool.h>

bool isPalindrome(int x) {
    // Negative numbers cannot be palindromes.
    // Numbers ending in 0 cannot be palindromes unless x is 0 itself.
    if (x < 0 || (x % 10 == 0 && x != 0)) {
        return false;
    }

    int reversedHalf = 0;
    while (x > reversedHalf) {
        reversedHalf = reversedHalf * 10 + (x % 10);
        x /= 10;
    }

    // For even-length numbers: x == reversedHalf (e.g., 1221 -> x=12, reversedHalf=12)
    // For odd-length numbers: x == reversedHalf / 10 (e.g., 121 -> x=1, reversedHalf=12)
    return x == reversedHalf || x == reversedHalf / 10;
}