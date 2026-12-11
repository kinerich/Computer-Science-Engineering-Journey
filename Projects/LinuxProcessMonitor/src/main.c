#include <stdio.h>
#include "process.h"

int main() {

     process PROCESS;

    int pid;

    printf("Enter PID: ");
    scanf("%d", &pid);

    if(read_proc(pid, &PROCESS) == 0) {

        printf("\nProcess Information\n");

        printf("PID: %d\n", PROCESS.Identity);
        printf("Name: %s\n", PROCESS.Pname);
        printf("State: %c\n", PROCESS.state);
        printf("Memory: %lu KB\n", PROCESS.ResidentMem);

    } else {
        printf("Unable to read process information.\n");
    }

    return 0;
}
