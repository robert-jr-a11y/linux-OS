// sjf_non_preemptive.c
#include <stdio.h>

// Define a structure to represent a process
struct Process {
    int pid;            // Process ID
    int burst_time;     // Burst time
    int waiting_time;   // Waiting time
    int turnaround_time; // Turnaround time
};

int main() {
    int n, i, j;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    struct Process p[n], temp;

    // Input burst time for each process
    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Burst Time for Process P%d: ", p[i].pid);
        scanf("%d", &p[i].burst_time);
    }

    // Sort processes according to burst time (Shortest Job First)
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (p[i].burst_time > p[j].burst_time) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Waiting time for first process is 0
    p[0].waiting_time = 0;

    // Calculate waiting time for each process
    for (i = 1; i < n; i++) {
        p[i].waiting_time = 0;
        for (j = 0; j < i; j++)
            p[i].waiting_time += p[j].burst_time;
    }

    // Calculate turnaround time for each process
    for (i = 0; i < n; i++)
        p[i].turnaround_time = p[i].burst_time + p[i].waiting_time;

    // Calculate total and average waiting & turnaround times
    for (i = 0; i < n; i++) {
        avg_wt += p[i].waiting_time;
        avg_tat += p[i].turnaround_time;
    }

    avg_wt /= n;
    avg_tat /= n;

    // Display the results
    
    printf("Process\tBurst Time\tWaiting Time\tTurnaround Time\n");
    
    for (i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\n",
               p[i].pid, p[i].burst_time, p[i].waiting_time, p[i].turnaround_time);
    }
   

    printf("Average Waiting Time: %.2f\n", avg_wt);
    printf("Average Turnaround Time: %.2f\n", avg_tat);

    return 0;
}
