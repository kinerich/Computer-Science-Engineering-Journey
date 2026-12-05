#include <stdio.h>

int main() {
    int arr[6] = {2,1,5,4,3,2};
    int k = 3;
    int size = sizeof(arr) / sizeof(int);
    int out = -1;
    int sum = 0;
    int highest = 0;
    int j;
    for(int i = k-1; i < size; i++) {
        int temp = 0;
        if(i == k-1) {
            for(j = 0; j < k;j++) {
                sum += arr[j];
                highest = sum;
            } 
        }

        else {
            out++;
            sum = (sum + arr[i]) - arr[out];
            temp = sum;
            if(temp > highest) {
                highest = temp;
            }
        }
       temp = 0; 
    }

    printf("%d", highest);
}
