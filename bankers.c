
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, m; // n = number of processes, m = number of resource types
    int i, j, k;

    printf("Enter the number of processes: ");
    scanf("%d", &n);
    printf("Enter the number of resource types: ");
    scanf("%d", &m);

    int alloc[n][m];   // Allocation Matrix
    int max[n][m];     // Maximum Demand Matrix
    int avail[m];      // Available Resources
    int need[n][m];    // Need Matrix

    printf("\nEnter the Allocation Matrix (current allocation for each process):\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    printf("\nEnter the Maximum Demand Matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    printf("\nEnter the Available Resources (for each type):\n");
    for (i = 0; i < m; i++)
        scanf("%d", &avail[i]);

    // Calculate Need Matrix = Max - Alloc
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    // Display Need Matrix
    printf("\nNeed Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }

    // Safety Algorithm
    int finish[n], safeSeq[n];
    for (i = 0; i < n; i++)
        finish[i] = 0; // initially, no process is finished

    int work[m];
    for (i = 0; i < m; i++)
        work[i] = avail[i]; // Work = Available initially

    int count = 0;
    while (count < n) {
        int found = 0;
        for (i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int flag = 0;
                for (j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0) {
                    // If all needs of process i can be satisfied
                    for (k = 0; k < m; k++)
                        work[k] += alloc[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (found == 0) {
            printf("\nSystem is NOT in a safe state (deadlock may occur).\n");
            return 0;
        }
    }

    printf("\nSystem is in a SAFE state.\nSafe sequence is: ");
    for (i = 0; i < n; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");

    return 0;
}
