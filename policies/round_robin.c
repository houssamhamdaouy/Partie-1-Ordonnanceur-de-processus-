#include <stdio.h>
#include "../main.h"

void run_rr(Process *head,int quantum) {
    printf("\n--- EXECUTION : Round-Robin (Quantum: %d) ---\n",quantum);
    

    int temps_actuel=0;
    int fini=0;

    while(!fini) {
        fini=1;
        Process *curr=head;
        while (curr!=NULL){
            if (curr->cpu_v>0  && curr->ar_date<=temps_actuel){
                fini=0;
                int execution=(curr->cpu_v > quantum) ? quantum : curr->cpu_v;
                
                printf("[Temps %d] %s s'execute pendant %d\n",temps_actuel,curr->name, execution);
                
                temps_actuel+=execution;
                curr->cpu_v -=execution;
            }
            curr =curr->next;
        }
    }
    printf("--- Fin de la simulation RR ---\n");
}