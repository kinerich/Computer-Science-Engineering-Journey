#include <stdio.h>
#include <stdlib.h>

int main() {
  int size = 10;
  int *lists = malloc(size * sizeof(int));
  printf("Enter lists : ");

  int frequentNumber;
  int frequenctCount;

  int hashtable[10] = {0};
    
  for(int i = 0; i < size; i++) {
      printf("#%d -> ", i);
      scanf("%d", &lists[i]);
  }

  for(int i = 0; i < size; i++) {
      hashtable[lists[i]]++;
  }

  for(int i = 0; i < size; i++) {
      if(hashtable[i] > frequenctCount) {
          frequenctCount = hashtable[i];
          frequentNumber = i;
      }
  }

  printf("Most frequent number -> %d\n",frequentNumber);
  printf("Most frequent count -> %d\n", frequenctCount);

  free(lists);
  lists = NULL;
}
