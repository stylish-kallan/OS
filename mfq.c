#include <stdio.h>
#define MAX 100

struct Process {
    int pid;
    int bt;
    int rt;
    int ct;
    int tat;
    int wt;
    int queue_level;
    int completed;
};

void roundRobin(struct Process p[], int n, int tq, int level, int *time) {
    int done;
    do {
        done = 1;
        for (int i = 0; i < n; i++) {
            if (p[i].queue_level == level && p[i].completed == 0) {
                if (p[i].rt > 0) {
                    done = 0;
                    if (p[i].rt > tq) {
                        *time += tq;
                        p[i].rt -= tq;
                    } else {
                        *time += p[i].rt;
                        p[i].ct = *time;
                        p[i].tat = p[i].ct;
                        p[i].wt = p[i].tat - p[i].bt;
                        p[i].rt = 0;
                        p[i].completed = 1;
                    }
                }
            }
        }
    } while (!done);
}

void fcfs(struct Process p[], int n, int level, int *time) {
    for (int i = 0; i < n; i++) {
        if (p[i].queue_level == level && p[i].completed == 0) {
            *time += p[i].rt;
            p[i].ct = *time;
            p[i].tat = p[i].ct;
            p[i].wt = p[i].tat - p[i].bt;
            p[i].rt = 0;
            p[i].completed = 1;
        }
    }
}

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    struct Process p[MAX];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Burst Time for Process %d: ", p[i].pid);
        scanf("%d", &p[i].bt);
        p[i].rt = p[i].bt;
        p[i].queue_level = 1;
        p[i].completed = 0;
    }
    int time = 0;
    roundRobin(p, n, 4, 1, &time);
    for (int i = 0; i < n; i++)
        if (p[i].completed == 0)
            p[i].queue_level = 2;
    roundRobin(p, n, 8, 2, &time);
    for (int i = 0; i < n; i++)
        if (p[i].completed == 0)
            p[i].queue_level = 3;
    fcfs(p, n, 3, &time);
    printf("\nPID\tBT\tCT\tTAT\tWT\n");
    float total_tat = 0, total_wt = 0;
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
        total_tat += p[i].tat;
        total_wt += p[i].wt;
    }
    printf("\nAverage Turnaround Time: %.2f", total_tat / n);
    printf("\nAverage Waiting Time: %.2f\n", total_wt / n);
    return 0;
}
