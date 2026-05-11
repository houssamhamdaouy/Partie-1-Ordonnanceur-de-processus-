#include <stdio.h>
#include <stdlib.h>
#include "../main.h"

void run_sjf(Process *head) {
    printf("\n--- EXECUTION : SJF (Shortest Job First) ---\n");
    
    int temps_actuel=0;
    int termines=0;
    
 
    int total=0;
    Process *temp= head;
    while(temp){total++;temp = temp->next; }

    int dejà_faits[100]={0};

    while (termines<total){
        int index_min=-1;
        int min_cpu=1000000;
        Process *p_min= NULL;
        Process *curr=head;
        int i=0;

        while(curr!=NULL){
            if (!dejà_faits[i] && curr->ar_date<= temps_actuel) {
                if (curr->cpu_v<min_cpu){
                    min_cpu=curr->cpu_v;
                    p_min =curr;
                    index_min = i;
                }
            }
            curr=curr->next;
            i++;
        }

        if (p_min==NULL) {
            temps_actuel++;
        } else{
            printf("[Temps %d] Execution de %s (CPU: %d)\n",temps_actuel,p_min->name,p_min->cpu_v);
            temps_actuel+=p_min->cpu_v;
            dejà_faits[index_min]=1;
            termines++;
        }
    }
    printf("--- Fin de la simulation SJF ---\n");
}