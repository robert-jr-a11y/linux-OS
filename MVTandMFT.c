// memory_mvt_mft.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void mft(){
    int memsize, pcount;
    printf("MFT - Enter total memory size: "); scanf("%d",&memsize);
    int nparts;
    printf("Enter number of fixed partitions: "); scanf("%d",&nparts);
    int part[nparts];
    for(int i=0;i<nparts;i++){
        printf("Enter size of partition %d: ", i); scanf("%d",&part[i]);
    }
    int used[nparts]; memset(used,0,sizeof(used));
    printf("Enter number of processes to allocate: "); scanf("%d",&pcount);
    for(int i=0;i<pcount;i++){
        int ps; printf("Process %d size: ", i+1); scanf("%d",&ps);
        int found=-1;
        for(int j=0;j<nparts;j++){
            if(!used[j] && part[j] >= ps){ found = j; break; } // first-fit among partitions
        }
        if(found==-1) printf("Process %d cannot be allocated (no partition big enough/free).\n", i+1);
        else { used[found]=1; printf("Process %d allocated to partition %d (partition size %d)\n", i+1, found, part[found]); }
    }
    printf("MFT allocation complete.\n");
}

void mvt(){
    int memsize;
    printf("MVT - Enter total memory size: "); scanf("%d",&memsize);
    int holes;
    printf("Enter number of initial holes: "); scanf("%d",&holes);
    int start[holes], size[holes];
    for(int i=0;i<holes;i++){
        printf("Hole %d - start address and size: ", i);
        scanf("%d %d", &start[i], &size[i]);
    }
    int nch;
    printf("Enter number of processes to allocate: "); scanf("%d",&nch);
    for(int i=0;i<nch;i++){
        int ps; printf("Process %d size: ", i+1); scanf("%d",&ps);
        // We'll use first-fit on holes
        int found = -1;
        for(int h=0; h<holes; h++){
            if(size[h] >= ps){ found = h; break; }
        }
        if(found == -1) printf("Process %d cannot be allocated (no hole big enough).\n", i+1);
        else {
            printf("Process %d allocated in hole starting at %d (hole size %d).\n", i+1, start[found], size[found]);
            // shrink or remove hole
            if(size[found] == ps){
                // remove hole
                for(int k=found;k+1<holes;k++){ start[k]=start[k+1]; size[k]=size[k+1]; }
                holes--;
            } else {
                start[found] += ps;
                size[found] -= ps;
            }
        }
    }
    printf("MVT simulation complete.\n");
}

int main(){
    printf("Choose:\n1. MFT (Multiple Fixed Partitions)\n2. MVT (Variable Partitions)\nChoice: ");
    int ch; scanf("%d",&ch);
    if(ch==1) mft();
    else if(ch==2) mvt();
    else printf("Invalid choice\n");
    return 0;
}
