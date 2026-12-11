#ifndef PROCESS_H
#define PROCESS_H
typedef struct {
    int Identity;
    char Pname[256];
    char state;
    unsigned long ResidentMem;
    
} process;

int read_proc(int pid, process *PROCESS);

#endif
