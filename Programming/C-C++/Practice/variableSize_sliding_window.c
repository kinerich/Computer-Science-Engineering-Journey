#include <stdio.h>

int main() {
    int arr[] = {2,1,5,2,3,2};
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = 7;
    int minlength = size + 1;
    int left = 0;
    int sum = 0;

    for(int right = 0; right < size; right++) {
        sum += arr[right];

        while(sum >= target) {

            int curlength = (right - left) + 1;

            if(curlength < minlength) {
                minlength = curlength;
            }


            sum -= arr[left];
            left++;
        }
    }

    printf("%d", minlength);
}
