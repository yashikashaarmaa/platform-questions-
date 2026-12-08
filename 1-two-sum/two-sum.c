#include <stdlib.h>

typedef struct {
    int key;
    int val;
    int occupied;
} HashEntry;

static int hash_index(int key, int cap) {
    unsigned int u = (unsigned int)key;
    u ^= u >> 16;
    u *= 0x7feb352dU;
    u ^= u >> 15;
    return (int)(u % (unsigned int)cap);
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    *returnSize = 0;
    int cap = numsSize * 2 + 1;
    HashEntry* table = (HashEntry*)calloc((size_t)cap, sizeof(HashEntry));
    if (!table) {
        return NULL;
    }

    int* result = (int*)malloc(2 * sizeof(int));
    if (!result) {
        free(table);
        return NULL;
    }

    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        int idx = hash_index(complement, cap);

        while (table[idx].occupied) {
            if (table[idx].key == complement) {
                result[0] = table[idx].val;
                result[1] = i;
                *returnSize = 2;
                free(table);
                return result;
            }
            idx = (idx + 1) % cap;
        }

        int insert_idx = hash_index(nums[i], cap);
        while (table[insert_idx].occupied) {
            if (table[insert_idx].key == nums[i]) {
                break;
            }
            insert_idx = (insert_idx + 1) % cap;
        }
        table[insert_idx].key = nums[i];
        table[insert_idx].val = i;
        table[insert_idx].occupied = 1;
    }

    free(table);
    free(result);
    return NULL;
}