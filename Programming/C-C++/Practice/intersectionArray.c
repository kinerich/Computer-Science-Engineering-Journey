#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int key;
    int free;
    int used;
}table;

int hashf(int key, int setSize) {
    return (unsigned int) key % setSize; 
}

int* intersection(int* nums1, int nums1Size, int* nums2, int nums2Size, int* returnSize) {

int maxSize = nums1Size < nums2Size
              ? nums1Size
              : nums2Size;

int *result = malloc(maxSize * sizeof(int));

    int t_size = nums1Size * 2 + 1;
table *hashset = calloc(t_size, sizeof(table));

if(result == NULL || hashset == NULL) {
    free(result);
    free(hashset);
    *returnSize = 0;
    return NULL;
}
    *returnSize = 0;
    for(int i = 0; i < nums1Size; i++) {
        int index1 = hashf(nums1[i], t_size);

        while(hashset[index1].free && hashset[index1].key != nums1[i]) {
           index1 = (index1 + 1) % t_size;
        }

        if(!hashset[index1].free) {
            hashset[index1].free = 1;
            hashset[index1].key = nums1[i];
        }
    }

    for(int i = 0; i < nums2Size; i++) {
        int index = hashf(nums2[i], t_size);

        while(hashset[index].free && hashset[index].key != nums2[i]) {
            index = (index + 1) % t_size; 
        }

        if(hashset[index].free && hashset[index].key == nums2[i] && !hashset[index].used) {

           hashset[index].used = 1;
           result[*returnSize] = nums2[i];
           (*returnSize)++;
        }
    }

    return result;
    free(result);

};
int main() {
 int nums1[] = {1, 2, 2, 1};
    int nums2[] = {2, 2};

    int nums1Size = sizeof(nums1) / sizeof(nums1[0]);
    int nums2Size = sizeof(nums2) / sizeof(nums2[0]);

    int returnSize = 0;

    int *result = intersection(
        nums1, nums1Size,
        nums2, nums2Size,
        &returnSize
    );

    if (result == NULL) {
        printf("Allocation failed.\n");
        return 1;
    }

    printf("Intersection: ");

    for (int i = 0; i < returnSize; i++) {
        printf("%d ", result[i]);
    }

    printf("\n");

    free(result);

    return 0;
}
