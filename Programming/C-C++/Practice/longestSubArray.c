#include <stdio.h>

int main() {
    int arr[] = {2, 1, 3, 2, 1, 1, 1};
    int k = 5;
    int size = sizeof(arr) / sizeof(int);
    int curlen = 0;
    int j = 0;
    int sum = 0;
    int min = -1;
    for(int i = 0; i < size; i++) {
        sum += arr[i];
        while(sum > k) {
            sum -= arr[j];
            j++;

        }

         curlen = i - j + 1;
         if(curlen > min) {
             min = curlen;
         }
    }

    printf("%d", min);
}
