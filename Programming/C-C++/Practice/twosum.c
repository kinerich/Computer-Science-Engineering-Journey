#include <stdio.h>
#include <stdlib.h>
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int hashmap[10];
    for(int i = 0; i < 10; i++) {
        hashmap[i] = -1;
    }
    int *result = malloc(sizeof(int) * 2);

    for(int i = 0; i < numsSize; i++) {
        int completer = target - nums[i];
        if(completer <= 9 && completer >= 0 && hashmap[completer] != -1) {
            *returnSize = 2;

            result[0] = i;
            result[1] = hashmap[completer];

            return result;
        }
        hashmap[nums[i]] = i;
    }   

    *returnSize = 0;
    free(result);
    result = NULL;
    return NULL; 
}

int main() {
    int size;

    printf("Enter size : ");
    scanf("%d", &size);

    int *nums = malloc(size * sizeof(int));

        printf("Enter Numbers\n ");
    for(int i = 0; i < size; i++) {
        printf("-> ");
        scanf("%d", &nums[i]);
    }
    
    int numsSize = 4;
    int target = 6;
    int returnSize = 0; 

    int* result = twoSum(nums, numsSize, target, &returnSize);

    if (result != NULL && returnSize == 2) {
        printf("Index: [%d, %d]\n", result[0], result[1]);
        free(result); 
    } 

    free(nums);

    nums = NULL;
    return 0;
}
