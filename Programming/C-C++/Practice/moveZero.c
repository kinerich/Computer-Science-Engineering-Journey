#include <stdio.h>

int main() {

    int arr[] = {4, 0, 2, 0, 7, 0, 9};
    int i = 0;

    int arrsize = sizeof(arr) / sizeof(int);

    for(int j = 0; j < arrsize; j++) {
        if(arr[j] > 0) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
        }

    }

    for(int k = 0; k < arrsize; k++) {
        printf("%d ", arr[k]);
    }
    return 0;
}
