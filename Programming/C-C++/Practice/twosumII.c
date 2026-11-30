#include <stdio.h>
#include <stdlib.h>

int* twosumII(int *n, int sz, int targ, int * rz) {
    int r = 0;
    int l = sz - 1;

    int *reslt = malloc(sizeof(int) * 2);
    while(r < l) {
        int csm = n[r] + n[l];
        if(csm > targ) {
            l--;
        }else if(csm < targ) {
            r++;
        }else {
            *rz = 2;
            reslt[0] = r + 1;
            reslt[1] = l + 1;

            return reslt;
        }
    }
    
    *rz = 0;
    free(reslt);
    return NULL;
};
int main() {
    int rz = 0;
    int z = 10;
    int *n = malloc(z * sizeof(int));

    for(int i = 0; i < z; i++) {
        printf(" #%d : ",i + 1);
        scanf("%d", &n[i]);
    }

    int * ans = twosumII(n, z, 8, &rz);

    if(ans != NULL) {
        printf("Return -> [%d] : [%d]\n", ans[0], ans[1]);
    }

    free(n);
    n = NULL;

    
}
