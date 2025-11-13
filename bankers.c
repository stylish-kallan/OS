#include <stdio.h>

int main() {
    int n, m;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);
    int allocated[n][m], max[n][m], need[n][m], available[m];
    int work[m], safeSequence[n], finished[n];
    for(int i = 0; i < n; i++) finished[i] = 0;
    printf("Enter Allocated Matrix:\n");
    for(int i = 0; i < n; i++) {
        printf("Process %d: ", i);
        for(int j = 0; j < m; j++) {
            scanf("%d", &allocated[i][j]);
        }
    }
    printf("Enter Max Matrix:\n");
    for(int i = 0; i < n; i++) {
        printf("Process %d: ", i);
        for(int j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }
    printf("Enter Available Matrix:\n");
    for(int i = 0; i < m; i++) {
        scanf("%d", &available[i]);
        work[i] = available[i];
    }
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - allocated[i][j];
        }
    }
    int count = 0;
    while(count < n) {
        int found = 0;
        for(int i = 0; i < n; i++) {
            if(!finished[i]) {
                int canAllocate = 1;
                for(int j = 0; j < m; j++) {
                    if(need[i][j] > work[j]) {
                        canAllocate = 0;
                        break;
                    }
                }
                if(canAllocate) {
                    for(int k = 0; k < m; k++) {
                        work[k] += allocated[i][k];
                    }
                    safeSequence[count++] = i;
                    finished[i] = 1; 
                    found = 1;
                }
            }
        }
        if(!found) break;
    }
    if(count == n) {
        printf("System is safe\n");
        for(int i = 0; i < n; i++) printf("%d ", safeSequence[i]);
        printf("\n");
    } else {
        printf("System not in safe sequence\n");
    }
    for(int i = 0; i < n; i++) {
        printf("Process %d:\t", i);
        for(int j = 0; j < m; j++) {
            printf("%d ", allocated[i][j]);
        }
        printf("\t");
        for(int j = 0; j < m; j++) {
            printf("%d ", max[i][j]);
        }
        printf("\t");
        for(int j = 0; j < m; j++) {
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }
    return 0;
}