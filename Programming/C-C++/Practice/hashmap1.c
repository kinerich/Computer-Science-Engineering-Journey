#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#define TABLE_SIZE 23

typedef struct {
    int key;
    int count;
    int used;
}entries;

int hashfunction(int key) {
    return (unsigned int) key % TABLE_SIZE;
}
int main() {

    entries table[TABLE_SIZE] = {0};
    int size;
    printf("Enter size : ");
    scanf("%d", &size);

    int *arr = malloc(size * sizeof(int));

    printf("Enter Array : \n");
    for(int i = 0; i < size; i++) {
        printf("-> ");
        scanf("%d", &arr[i]);
    }

    for(int i = 0; i < size; i++) {
        int index = hashfunction(arr[i]);

        while (table[index].used && table[index].key != arr[i]) {
             index = (index + 1) % TABLE_SIZE;
        }

        if(table[index].used) {
            table[index].count++;
        } else {
            table[index].used = 1;
            table[index].count = 1;
            table[index].key = arr[i];
        }


    }
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].used) {
            printf("%d appears %d times\n",
                   table[i].key,
                   table[i].count);
        }
    }


    free(arr);
    arr = NULL;
    return 0;

}
