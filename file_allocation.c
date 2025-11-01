// file_allocation.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 1000

void print_blocks(int disk[], int nb) {
    printf("Disk blocks (0-free, 1-used):\n");
    for(int i=0;i<nb;i++){
        printf("%d", disk[i]);
    }
    printf("\n");
}

void sequential_alloc(int disk[], int nb, int filesize) {
    int start;
    printf("Enter starting block index (0 to %d): ", nb-1);
    scanf("%d",&start);
    if(start <0 || start >= nb || start+filesize > nb){
        printf("Not enough space sequentially from %d.\n", start);
        return;
    }
    for(int i=start;i<start+filesize;i++){
        if(disk[i]==1){ printf("Block %d already used. Allocation failed.\n",i); return; }
    }
    for(int i=start;i<start+filesize;i++) disk[i]=1;
    printf("File allocated sequentially blocks %d to %d\n", start, start+filesize-1);
}

void indexed_alloc(int disk[], int nb, int filesize) {
    int idx;
    printf("Enter index block (0 to %d): ", nb-1);
    scanf("%d",&idx);
    if(idx<0 || idx>=nb || disk[idx]==1){ printf("Index block invalid/used.\n"); return;}
    int freecount=0;
    for(int i=0;i<nb;i++) if(disk[i]==0 && i!=idx) freecount++;
    if(freecount < filesize){ printf("Not enough free blocks.\n"); return;}
    disk[idx]=1;
    printf("Index block %d assigned. Enter %d free block indices:\n", idx, filesize);
    for(int k=0;k<filesize;k++){
        int b; scanf("%d",&b);
        if(b<0 || b>=nb || disk[b]==1 || b==idx){ printf("Block %d invalid/used.\n",b); k--; continue; }
        disk[b]=1;
        printf("Assigned block %d\n", b);
    }
    printf("Indexed allocation done.\n");
}

void linked_alloc(int disk[], int nb, int filesize) {
    int freecount=0;
    for(int i=0;i<nb;i++) if(disk[i]==0) freecount++;
    if(freecount < filesize){ printf("Not enough free blocks.\n"); return;}
    printf("Allocating %d blocks linked. Enter sequence of free block indices:\n", filesize);
    int last=-1, start=-1;
    for(int k=0;k<filesize;k++){
        int b; scanf("%d",&b);
        if(b<0 || b>=nb || disk[b]==1){ printf("Block %d invalid/used.\n",b); k--; continue; }
        disk[b]=1;
        if(start==-1) start=b;
        last=b;
    }
    printf("Linked allocation done. Start block %d, last block %d\n", start, last);
}

int main(){
    int nb;
    printf("Enter total number of disk blocks: ");
    scanf("%d",&nb);
    int disk[nb];
    for(int i=0;i<nb;i++) disk[i]=0;
    while(1){
        printf("\n1. Sequential\n2. Indexed\n3. Linked\n4. Print disk map\n5. Exit\nChoice: ");
        int ch; scanf("%d",&ch);
        if(ch==1){
            int filesize; printf("Enter file size (in blocks): "); scanf("%d",&filesize);
            sequential_alloc(disk, nb, filesize);
        } else if(ch==2){
            int filesize; printf("Enter file size (in blocks): "); scanf("%d",&filesize);
            indexed_alloc(disk, nb, filesize);
        } else if(ch==3){
            int filesize; printf("Enter file size (in blocks): "); scanf("%d",&filesize);
            linked_alloc(disk, nb, filesize);
        } else if(ch==4) print_blocks(disk, nb);
        else break;
    }
    return 0;
}
