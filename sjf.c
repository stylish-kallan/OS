#include <stdio.h>
#include <stdbool.h>
struct Process {
    int pid, at, bt, ct, tat, wt;
    bool completed;
};
int main() {
    int n, i;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    struct Process p[n];
    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time and Burst Time for Process %d: ", p[i].pid);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].completed = false;
    }
    int completedCount = 0, currentTime = 0;
    float totalTAT = 0, totalWT = 0;
    while (completedCount < n) {
        int idx = -1, minBT = 1e9;
        for (i = 0; i < n; i++)
            if (p[i].at <= currentTime && !p[i].completed && p[i].bt < minBT)
                minBT = p[i].bt, idx = i;
        if (idx != -1) {
            p[idx].ct = currentTime + p[idx].bt;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            p[idx].completed = true;
            currentTime = p[idx].ct;
            completedCount++;
            totalTAT += p[idx].tat;
            totalWT += p[idx].wt;
        } else currentTime++;
    }
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    printf("\nAverage Turnaround Time: %.2f", totalTAT / n);
    printf("\nAverage Waiting Time: %.2f\n", totalWT / n);
    return 0;
}
