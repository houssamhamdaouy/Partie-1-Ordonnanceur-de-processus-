#ifndef MAIN_H
#define MAIN_H

typedef struct Process{
    char name[50];
    int ar_date;
    int cpu_v;
    int io_v;
    struct Process *next;
} Process;




#endif