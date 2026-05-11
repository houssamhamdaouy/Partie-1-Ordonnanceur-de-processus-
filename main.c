#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "main.h"

void run_fifo(Process *head);

void run_sjf(Process *head);
void run_rr(Process *head, int quantum);

Process* create_process(char *name,int arrival,int cpu,int io){
    Process *new_p =(Process*)malloc(sizeof(Process));
    if (!new_p) exit(1);
    strcpy(new_p->name,name);
    new_p->ar_date=arrival;
    new_p->cpu_v=cpu;
    new_p->io_v=io;
    new_p->next=NULL;
    return new_p;
}

void add_process(Process **head,Process *new_p) {
    if (*head== NULL) {
        *head=new_p;
    } else{
        Process *temp = *head;
        while (temp->next!=NULL) temp=temp->next;
        temp->next=new_p;
    }
}

void read_config(char *filename,Process **head) {
    FILE *file =fopen(filename,"r");
    if (!file) { perror("Erreur fichier");exit(1); }
    char line[256],name[50];
    int arr,cpu,io;
    while(fgets(line,sizeof(line), file)) {
        if(line[0] =='\n' || line[0] == '#' || line[0] == '\r')continue;
        if(sscanf(line,"%s %d %d %d",name,&arr,&cpu,&io)==4){
            add_process(head,create_process(name, arr, cpu, io));
        }
    }
    fclose(file);
}

void list_policies_dynamically(){
    struct dirent *de;
    DIR *dr=opendir("policies");
    if (dr==NULL) return;
    printf("--- Politiques detectees dans le dossier policies/ ---\n");
    while((de=readdir(dr))!=NULL){
        if(strstr(de->d_name,".c")) printf("- %s\n",de->d_name);
    }
    closedir(dr);

}

void free_list(Process *head){
    while(head) {
        Process *t= head;
        head=head->next;
        free(t);
    }
}

int main(int argc,char *argv[]) {
    if (argc < 2) {
        printf("Usage : %s <config.txt>\n", argv[0]);
        return 1;
    }

    Process *process_list=NULL;
    read_config(argv[1],&process_list);

    list_policies_dynamically();

    int choix;
    int q_val; 

    printf("\nMenu d'ordonnancement :\n1. FIFO\n2. SJF\n3. Round-Robin\nChoix : ");


    scanf("%d",&choix);

    switch(choix){
        case 1: 
            run_fifo(process_list); 
            break;
        case 2: 
            run_sjf(process_list); 
            break;
        case 3: 
            printf("Entrez la valeur du quantum : ");
            scanf("%d",&q_val);
            run_rr(process_list, q_val); 
            break;
        default: 
            printf("Choix invalide, execution de FIFO par defaut.\n");
            run_fifo(process_list); 
            break;
    }

    free_list(process_list);
    return 0;
}