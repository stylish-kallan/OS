#include <stdio.h>
#include <stdbool.h>

bool isSafe(int n, int m, int alloc[n][m], int need[n][m], int avail[m]) {
    int work[m], finished[n], safeSeq[n], count = 0;
    for (int i = 0; i < m; i++) work[i] = avail[i];
    for (int i = 0; i < n; i++) finished[i] = 0;
    while (count < n) {
        bool found = false;
        for (int p = 0; p < n; p++) {
            if (!finished[p]) {
                bool canAllocate = true;
                for (int j = 0; j < m; j++) {
                    if (need[p][j] > work[j]) { 
                        canAllocate = false; 
                        break; 
                    }
                }
                if (canAllocate) {
                    for (int j = 0; j < m; j++) 
                        work[j] += alloc[p][j];
                    safeSeq[count++] = p;
                    finished[p] = true;
                    found = true;
                }
            }
        }
        if (!found) return false; 
    }
    printf("Safe Sequence: ");
    for (int i = 0; i < n; i++)
        printf("P%d%s", safeSeq[i], (i == n - 1) ? "\n" : " -> ");
    return true;
}

int main() {
    int n, m;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);
    int alloc[n][m], max[n][m], need[n][m], avail[m];
    printf("\nEnter Allocation matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) scanf("%d", &alloc[i][j]);
    printf("\nEnter Max matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) scanf("%d", &max[i][j]);
    printf("\nEnter Available resources (%d):\n", m);
    for (int i = 0; i < m; i++) scanf("%d", &avail[i]);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];
    int p, request[m];
    printf("\nEnter process number making request (0–%d): ", n - 1);
    scanf("%d", &p);
    printf("Enter request vector (%d values):\n", m);
    for (int i = 0; i < m; i++) scanf("%d", &request[i]);
    for (int i = 0; i < m; i++) {
        if (request[i] > need[p][i]) {
            printf("Error: Request exceeds process maximum claim.\n");
            return 0;
        }
    }
    for (int i = 0; i < m; i++) {
        if (request[i] > avail[i]) {
            printf("Process must wait: resources not available.\n");
            return 0;
        }
    }
    for (int i = 0; i < m; i++) {
        avail[i] -= request[i];
        alloc[p][i] += request[i];
        need[p][i] -= request[i];
    }
    if (isSafe(n, m, alloc, need, avail))
        printf("Request can be granted safely.\n");
    else {
        for (int i = 0; i < m; i++) {
            avail[i] += request[i];
            alloc[p][i] -= request[i];
            need[p][i] += request[i];
        }
        printf("Request denied: system would become unsafe.\n");
    }
    return 0;
}
