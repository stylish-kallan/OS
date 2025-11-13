#include <stdio.h>

struct Process {
    int pid, at, bt, rem_bt, priority, ct, tat, wt, done;
};

int main() {
    int n, i;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    struct Process p[n];
    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time, Burst Time and Priority for Process %d: ", p[i].pid);
        scanf("%d %d %d", &p[i].at, &p[i].bt, &p[i].priority);
        p[i].rem_bt = p[i].bt;
        p[i].done = 0;
    }
    int completed = 0, time = 0;
    while (completed < n) {
        int idx = -1, highest_priority = 99999;
        for (i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].done == 0 && p[i].rem_bt > 0) {
                if (p[i].priority < highest_priority || 
                   (p[i].priority == highest_priority && idx != -1 && p[i].at < p[idx].at)) {
                    highest_priority = p[i].priority;
                    idx = i;
                }
            }
        }
        if (idx == -1) {
            time++;
            continue;
        }
        p[idx].rem_bt--;
        time++;
        if (p[idx].rem_bt == 0) {
            p[idx].done = 1;
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            completed++;
        }
    }
    printf("\nPID\tAT\tBT\tPri\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++)
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].priority, p[i].ct, p[i].tat, p[i].wt);
    float avg_tat = 0, avg_wt = 0;
    for (i = 0; i < n; i++) avg_tat += p[i].tat, avg_wt += p[i].wt;
    printf("\nAverage Turnaround Time: %.2f", avg_tat / n);
    printf("\nAverage Waiting Time: %.2f\n", avg_wt / n);
    return 0;
}
