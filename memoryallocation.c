// contiguous_fit.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_alloc(int alloc[], int n){
    printf("Process\tSize\tBlockAssigned\n");
    for(int i=0;i<n;i++){
        printf("%d\t%d\t%d\n", i+1, alloc[i]==-2?0:alloc[i], alloc[i]);
    }
}

void first_fit(int blocks[], int nb, int procs[], int np){
    int alloc[np]; for(int i=0;i<np;i++) alloc[i] = -1;
    int bcopy[nb]; for(int i=0;i<nb;i++) bcopy[i]=blocks[i];
    for(int i=0;i<np;i++){
        for(int j=0;j<nb;j++){
            if(bcopy[j] >= procs[i]){ alloc[i]=j; bcopy[j]-=procs[i]; break;}
        }
    }
    printf("First-fit results (block index or -1 if not allocated):\n");
    for(int i=0;i<np;i++) printf("P%d -> %d\n", i+1, alloc[i]);
}

void best_fit(int blocks[], int nb, int procs[], int np){
    int alloc[np]; for(int i=0;i<np;i++) alloc[i] = -1;
    int bcopy[nb]; for(int i=0;i<nb;i++) bcopy[i]=blocks[i];
    for(int i=0;i<np;i++){
        int best=-1;
        for(int j=0;j<nb;j++){
            if(bcopy[j] >= procs[i]){
                if(best==-1 || bcopy[j] < bcopy[best]) best = j;
            }
        }
        if(best!=-1){ alloc[i]=best; bcopy[best]-=procs[i]; }
    }
    printf("Best-fit results:\n");
    for(int i=0;i<np;i++) printf("P%d -> %d\n", i+1, alloc[i]);
}

void worst_fit(int blocks[], int nb, int procs[], int np){
    int alloc[np]; for(int i=0;i<np;i++) alloc[i] = -1;
    int bcopy[nb]; for(int i=0;i<nb;i++) bcopy[i]=blocks[i];
    for(int i=0;i<np;i++){
        int worst=-1;
        for(int j=0;j<nb;j++){
            if(bcopy[j] >= procs[i]){
                if(worst==-1 || bcopy[j] > bcopy[worst]) worst = j;
            }
        }
        if(worst!=-1){ alloc[i]=worst; bcopy[worst]-=procs[i]; }
    }
    printf("Worst-fit results:\n");
    for(int i=0;i<np;i++) printf("P%d -> %d\n", i+1, alloc[i]);
}

int main(){
    int nb; printf("Enter number of memory blocks: "); scanf("%d",&nb);
    int blocks[nb];
    for(int i=0;i<nb;i++){ printf("Size of block %d: ", i); scanf("%d",&blocks[i]); }
    int np; printf("Enter number of processes: "); scanf("%d",&np);
    int procs[np];
    for(int i=0;i<np;i++){ printf("Size of process %d: ", i+1); scanf("%d",&procs[i]); }
    printf("Choose fit:\n1. First-fit\n2. Best-fit\n3. Worst-fit\nChoice: ");
    int ch; scanf("%d",&ch);
    if(ch==1) first_fit(blocks, nb, procs, np);
    else if(ch==2) best_fit(blocks, nb, procs, np);
    else if(ch==3) worst_fit(blocks, nb, procs, np);
    else printf("Invalid choice\n");
    return 0;
}
