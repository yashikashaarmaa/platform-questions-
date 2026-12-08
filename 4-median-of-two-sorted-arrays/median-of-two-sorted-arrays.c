#include <limits.h>

static int max_int(int a, int b) {
    return a > b ? a : b;
}

static int min_int(int a, int b) {
    return a < b ? a : b;
}

double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size) {
    // Always binary search on the shorter array to keep time O(log(min(m, n))).
    if (nums1Size > nums2Size) {
        return findMedianSortedArrays(nums2, nums2Size, nums1, nums1Size);
    }

    int m = nums1Size;
    int n = nums2Size;
    int leftHalfSize = (m + n + 1) / 2;

    int low = 0;
    int high = m;

    while (low <= high) {
        int cut1 = low + (high - low) / 2;
        int cut2 = leftHalfSize - cut1;

        int left1 = (cut1 == 0) ? INT_MIN : nums1[cut1 - 1];
        int right1 = (cut1 == m) ? INT_MAX : nums1[cut1];

        int left2 = (cut2 == 0) ? INT_MIN : nums2[cut2 - 1];
        int right2 = (cut2 == n) ? INT_MAX : nums2[cut2];

        if (left1 <= right2 && left2 <= right1) {
            if (((m + n) & 1) == 1) {
                return (double)max_int(left1, left2);
            }
            return ((double)max_int(left1, left2) + (double)min_int(right1, right2)) / 2.0;
        } else if (left1 > right2) {
            // cut1 is too far right; move left.
            high = cut1 - 1;
        } else {
            // left2 > right1, so cut1 is too far left; move right.
            low = cut1 + 1;
        }
    }

    return 0.0;
}