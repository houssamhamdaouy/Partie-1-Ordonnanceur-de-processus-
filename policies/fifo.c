#include <stdio.h>
#include "../main.h"

void run_fifo(Process *head) {
    printf("\n--- EXECUTION : FIFO (First In First Out) ---\n");
    
    Process *current=head;
    int temps_actuel=0;

    while (current!=NULL){
        if(temps_actuel<current->ar_date){
            temps_actuel=current->ar_date;
        }

        printf("[Temps %d] Execution de %s (Duree: %d)\n", 
                temps_actuel,current->name,current->cpu_v);
        
        temps_actuel+=current->cpu_v;
        current=current->next;
    }
    printf("--- Fin de la simulation ---\n");
}