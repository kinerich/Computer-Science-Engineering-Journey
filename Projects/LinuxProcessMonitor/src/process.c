#include <stdio.h>
#include <string.h>
#include "process.h"
int read_proc(int pid, process *PROCESS) {

    char line[256];
    char path[64];
    PROCESS->Identity = pid;

    snprintf(path, sizeof(path),"/proc/%d/status", pid);

    FILE *file = fopen(path, "r");


    if(file == NULL) {
        perror("error");
        return -1;
    }

    while(fgets(line, sizeof(line), file)) {
        if(strncmp(line, "Name:", 5) == 0) {
            sscanf(line, "Name: \t%255s", PROCESS->Pname);
        }
        else if(strncmp(line, "State:", 6) == 0) {
            sscanf(line, "State:\t%c", &PROCESS->state);
        }

        else if(strncmp(line, "VmRSS:", 6) == 0) {
            sscanf(line, "VmRSS: %lu", &PROCESS->ResidentMem);
        }
    };



    fclose(file);
    return 0;
}
