#include <stdio.h>

int main() {
      int arr[] = {4, 2, 7, 2, 4, 4, 9, 7, 2, 2};

      int size = sizeof(arr) / sizeof(int);
      int occurence = 0;
      int frequencyNumber = 0;

      int frequencyTable[10] = {0};

      for(int i = 0; i < size; i++) {
          frequencyTable[arr[i]]++;
      }

      for(int i = 0; i < size; i++) {
          if(frequencyTable[i] > occurence) {
              frequencyNumber = i;
              occurence = frequencyTable[i]; 
          }
      

      }
    printf("Most frequent: %d\n", frequencyNumber);
    printf("Occurrences: %d\n", occurence);
}
