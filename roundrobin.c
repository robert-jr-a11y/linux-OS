// round_robin.c
#include <stdio.h>

struct Process {
    int pid;              
    int burst_time;       
    int remaining_time;   
    int waiting_time;     
    int turnaround_time;  
};

int main() {
    int n, i, time = 0, tq; // tq = time quantum
    float avg_wt = 0, avg_tat = 0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Burst Time for Process P%d: ", p[i].pid);
        scanf("%d", &p[i].burst_time);
        p[i].remaining_time = p[i].burst_time;
        p[i].waiting_time = 0;
        p[i].turnaround_time = 0;
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    int completed = 0;
    int flag;

    // Round Robin Scheduling
    while (completed < n) {
        flag = 0;
        for (i = 0; i < n; i++) {
            if (p[i].remaining_time > 0) {
                flag = 1;

                if (p[i].remaining_time > tq) {
                    time += tq;
                    p[i].remaining_time -= tq;
                } else {
                    time += p[i].remaining_time;
                    p[i].waiting_time = time - p[i].burst_time;
                    p[i].remaining_time = 0;
                    completed++;
                }
            }
        }
        if (flag == 0)
            break;
    }

    // Calculate Turnaround Time
    for (i = 0; i < n; i++) {
        p[i].turnaround_time = p[i].burst_time + p[i].waiting_time;
        avg_wt += p[i].waiting_time;
        avg_tat += p[i].turnaround_time;
    }

    avg_wt /= n;
    avg_tat /= n;

    // Display Results
    
    printf("Process\tBurst Time\tWaiting Time\tTurnaround Time\n");
    
    for (i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\n",
               p[i].pid, p[i].burst_time, p[i].waiting_time, p[i].turnaround_time);
    }
    
    printf("Average Waiting Time: %.2f\n", avg_wt);
    printf("Average Turnaround Time: %.2f\n", avg_tat);

    return 0;
}
