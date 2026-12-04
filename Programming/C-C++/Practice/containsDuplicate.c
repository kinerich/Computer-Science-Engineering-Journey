#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
typedef struct {
    int key;
    int seen;
}entry;

int hashfunc(int key, int SIZE_T) {
    return (unsigned int) key % SIZE_T; 
}
bool containsDuplicate(int* nums, int numsSize) {
    int SIZE_T = numsSize * 2 + 1;

    entry *table = calloc(SIZE_T, sizeof(entry));

    for(int i = 0; i < numsSize; i++) {
        int index = hashfunc(nums[i], SIZE_T);
        while(table[index].seen && table[index].key != nums[i]) {
            index = (index + 1) % SIZE_T;
        }

        if(table[index].seen) {
            return true;
        }

        if(!table[index].seen) {
            table[index].seen = 1;
            table[index].key = nums[i];
        }

    }
    return false;
};
int main() {
    int nums[4] = {1,2,1,4};
    int numsSize = 4;
    
    int result = containsDuplicate(nums,  numsSize);
    printf("%d",result);
}
