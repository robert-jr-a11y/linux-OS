// priority_scheduling.c
#include <stdio.h>

// Define a structure for process
struct Process {
    int pid;             // Process ID
    int burst_time;      // Burst time
    int priority;        // Priority (lower number = higher priority)
    int waiting_time;    // Waiting time
    int turnaround_time; // Turnaround time
};

int main() {
    int n, i, j;
    float avg_wt = 0, avg_tat = 0;
    struct Process p[20], temp;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    // Input burst time and priority
    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nEnter Burst Time for Process P%d: ", p[i].pid);
        scanf("%d", &p[i].burst_time);
        printf("Enter Priority for Process P%d (lower = higher priority): ", p[i].pid);
        scanf("%d", &p[i].priority);
    }

    // Sort processes based on priority (ascending)
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (p[i].priority > p[j].priority) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Calculate Waiting Time
    p[0].waiting_time = 0; // first process has no waiting time
    for (i = 1; i < n; i++) {
        p[i].waiting_time = 0;
        for (j = 0; j < i; j++)
            p[i].waiting_time += p[j].burst_time;
    }

    // Calculate Turnaround Time
    for (i = 0; i < n; i++)
        p[i].turnaround_time = p[i].burst_time + p[i].waiting_time;

    // Calculate Averages
    for (i = 0; i < n; i++) {
        avg_wt += p[i].waiting_time;
        avg_tat += p[i].turnaround_time;
    }
    avg_wt /= n;
    avg_tat /= n;

    // Display Results
    
    printf("Process\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n");
    
    for (i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\t\t%d\n",
               p[i].pid, p[i].priority, p[i].burst_time,
               p[i].waiting_time, p[i].turnaround_time);
    }
    
    printf("Average Waiting Time: %.2f\n", avg_wt);
    printf("Average Turnaround Time: %.2f\n", avg_tat);

    return 0;
}
