#include <stdio.h>
#include <stdlib.h>

int main() {
    int arr[] = {1, 1, 1, 2, 2, 2, 3, 4, 4, 5};
    
    int j = 0;
    for(int i = 0; i < (sizeof(arr) / sizeof(int)); i++) {
       if(arr[i] == arr[j]) {
           continue;

       } else if(arr[i] != arr[j]) {
           j++;
           arr[j] = arr[i];
       }
    }

    for(int i = 0; i < j; i++) {
        printf("%d ", arr[i]);
    }

}
