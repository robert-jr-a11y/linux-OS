// multilevel_queue.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int pid, at, bt;
    char type; // 'S' = system, 'U' = user
    int ct, tat, wt;
} P;

int comp_at(const void *a, const void *b){
    P *p1=(P*)a, *p2=(P*)b;
    if(p1->at != p2->at) return p1->at - p2->at;
    return p1->pid - p2->pid;
}

void schedule(P arr[], int n){
    // Separate into two arrays preserving arrival order, but FCFS uses arrival times
    P sys[n], usr[n];
    int sn=0, un=0;
    for(int i=0;i<n;i++){
        if(arr[i].type=='S') sys[sn++]=arr[i];
        else usr[un++]=arr[i];
    }
    // sort by arrival within each
    qsort(sys, sn, sizeof(P), comp_at);
    qsort(usr, un, sizeof(P), comp_at);

    int time = 0;
    int idxs=0, idxu=0;
    // Serve system queue fully in FCFS order, but if a system process arrives later,
    // we still give system queue overall priority over users. A common simple policy:
    // Always serve ready system processes first; if none ready, serve user processes.
    // If none ready at all, advance time to next arrival.
    P result[n]; int r=0;
    for(int i=0;i<n;i++) { /* init */ }
    while(idxs < sn || idxu < un){
        // find ready system
        int sidx = -1;
        for(int i=idxs;i<sn;i++){
            if(sys[i].at <= time){ sidx = i; break; }
        }
        if(sidx != -1){
            // serve this system process
            if(time < sys[sidx].at) time = sys[sidx].at;
            time += sys[sidx].bt;
            sys[sidx].ct = time;
            result[r++] = sys[sidx];
            // mark it removed by increasing idxs
            // shift left
            for(int k=sidx;k+1<sn;k++) sys[k]=sys[k+1];
            sn--; continue;
        }
        // else try user ready
        int uidx = -1;
        for(int i=idxu;i<un;i++){
            if(usr[i].at <= time){ uidx = i; break; }
        }
        if(uidx != -1){
            if(time < usr[uidx].at) time = usr[uidx].at;
            time += usr[uidx].bt;
            usr[uidx].ct = time;
            result[r++] = usr[uidx];
            for(int k=uidx;k+1<un;k++) usr[k]=usr[k+1];
            un--; continue;
        }
        // nothing ready — advance to earliest arrival among remaining
        int next_at = 1<<30;
        if(idxs < sn && sys[idxs].at < next_at) next_at = sys[idxs].at;
        if(idxu < un && usr[idxu].at < next_at) next_at = usr[idxu].at;
        time = next_at;
    }
    // print results
    double awt=0, atat=0;
    printf("PID\tType\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i=0;i<r;i++){
        result[i].tat = result[i].ct - result[i].at;
        result[i].wt = result[i].tat - result[i].bt;
        printf("%d\t%c\t%d\t%d\t%d\t%d\t%d\n", result[i].pid, result[i].type, result[i].at, result[i].bt, result[i].ct, result[i].tat, result[i].wt);
        awt += result[i].wt; atat += result[i].tat;
    }
    printf("Average TAT = %.2lf\nAverage WT = %.2lf\n", atat/r, awt/r);
}

int main(){
    int n;
    printf("Enter number of processes: "); scanf("%d",&n);
    P arr[n];
    for(int i=0;i<n;i++){
        arr[i].pid = i+1;
        printf("Proc %d: enter AT BT Type(S/U): ", i+1);
        scanf("%d %d %s", &arr[i].at, &arr[i].bt, (char[]){arr[i].type, '\0'});
        // The above scanf for type is tricky; let's do robust:
        char tmp[10];
        if(arr[i].type==0){
            // fallback if previous method didn't fill; read again
            scanf("%s", tmp); arr[i].type = tmp[0];
        }
    }
    // But to ensure type properly read, let's re-prompt properly:
    for(int i=0;i<n;i++){
        // if type not 'S'/'U' ask again
        while(arr[i].type!='S' && arr[i].type!='U'){
            printf("Enter type for process %d (S for system, U for user): ", arr[i].pid);
            scanf(" %c", &arr[i].type);
        }
    }
    schedule(arr, n);
    return 0;
}
