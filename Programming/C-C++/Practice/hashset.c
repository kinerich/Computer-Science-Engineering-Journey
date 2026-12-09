
#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 100

int hash(int key) {
    return (key % TABLE_SIZE + TABLE_SIZE) % TABLE_SIZE;
}

int contains(int table[], int key) {
    int index = hash(key);

    while (table[index] != -1) {
        if (table[index] == key) {
            return 1;
        }

        index = (index + 1) % TABLE_SIZE;
    }

    return 0;
}

void insert(int table[], int key) {
    int index = hash(key);

    while (table[index] != -1) {
        if (table[index] == key) {
            return;
        }

        index = (index + 1) % TABLE_SIZE;
    }

    table[index] = key;
}

int main() {
    int arr[] = {100, 4, 200, 1, 3, 2};
    int size = sizeof(arr) / sizeof(arr[0]);

    int table[TABLE_SIZE];

    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = -1;
    }

    for (int i = 0; i < size; i++) {
        insert(table, arr[i]);
    }

    int longest = 0;

    for (int i = 0; i < size; i++) {
        int current = arr[i];

        if (!contains(table, current - 1)) {
            int length = 1;

            while (contains(table, current + 1)) {
                current++;
                length++;
            }

            if (length > longest) {
                longest = length;
            }
        }
    }

    printf("Longest consecutive sequence: %d\n", longest);

    return 0;
}

