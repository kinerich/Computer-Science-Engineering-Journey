#include <stdio.h>
#include <stdlib.h>

void mergeArray(int *a, int *b, int *c) {
    int j = 1;
    int k = 1;
    int i = 0;

    int sA = a[0];
    int sB = b[0];

    while (j <= sA && k <= sB) {
        if(a[j] <= b[k]) {
            c[i] = a[j];
            j++;
        } else {
            c[i] = b[k];
            k++;
        }
        i++;
    }

    while(j <= sA) {
        c[i] = a[j];
        j++;
        i++;
    }

    while(k <= sB) {
        c[i] = b[k];
        k++;
        i++;
    }


};
int main() {
    int s1;
    int s2;

    printf("Enter Array #1 size : ");
    scanf("%d", &s1);
    printf("Enter Array #2 size : ");
    scanf("%d", &s2);

    int *a = malloc((s1 + 1) * sizeof(int));
    int *b = malloc((s2 + 1) * sizeof(int));
    int *c = malloc((s1 + s2) * sizeof(int));

    a[0] = s1;
    b[0] = s2;

    printf("enter List  1: ");
    for(int i = 1; i <= s1; i++) {
        printf("-> ");
        scanf("%d", &a[i]);
    }
    printf("enter List 2 : ");
    for(int i = 1; i <= s2; i++) {
        printf("-> ");
        scanf("%d", &b[i]);
    }

    mergeArray(a,b, c);

    for(int i = 0; i < s1 + s2; i++) {
        printf("%d ", c[i]);
    }

    free(a);
    a = NULL;
    free(b);
    b = NULL;
    free(c);
    c = NULL;
}
