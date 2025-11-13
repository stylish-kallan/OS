 #include <stdio.h>
 struct Process {
    int pid;
    int at;
    int bt;
    int rem_bt;
    int ct;
    int tat;
    int wt;
    int completed;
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
        p[i].rem_bt = p[i].bt;
        p[i].completed = 0;
    }
    int time_quantum;
    printf("Enter Time Quantum: ");
    scanf("%d", &time_quantum);
    int time = 0, completed = 0;
    int queue[1000], front = 0, rear = 0; 
    int visited[1000] = {0};
    for (i = 0; i < n; i++) {
        if (p[i].at <= time) {
            queue[rear++] = i;
            visited[i] = 1;
        }
    }
    if (front == rear) { 
        int earliest = p[0].at;
        for (i = 1; i < n; i++) {
            if (p[i].at < earliest)
                earliest = p[i].at;
        }
        time = earliest;
        for (i = 0; i < n; i++) {
            if (p[i].at <= time && !visited[i]) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }
    while (completed < n) {
        if (front == rear) {
            int min_at = 1e9, idx = -1;
            for (i = 0; i < n; i++) {
                if (!visited[i] && p[i].at < min_at) {
                    min_at = p[i].at;
                    idx = i;
                }
            }
            time = min_at;
            queue[rear++] = idx;
            visited[idx] = 1;
        }
        int current = queue[front++];

        int exec_time = (p[current].rem_bt > time_quantum) ? time_quantum : p[current].rem_bt;
        time += exec_time;
        p[current].rem_bt -= exec_time;
        for (i = 0; i < n; i++) {
            if (!visited[i] && p[i].at <= time) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
        if (p[current].rem_bt == 0) {
            p[current].completed = 1;
            completed++;
            p[current].ct = time;
            p[current].tat = p[current].ct - p[current].at;
            p[current].wt = p[current].tat - p[current].bt;
        } else {
            queue[rear++] = current;
        }
    }
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }
    float avg_tat = 0, avg_wt = 0;
    for (i = 0; i < n; i++) {
        avg_tat += p[i].tat;
        avg_wt += p[i].wt;
    }
    avg_tat /= n;
    avg_wt /= n;
    printf("\nAverage Turnaround Time: %.2f\n", avg_tat);
    printf("Average Waiting Time: %.2f\n", avg_wt);
    return 0;
 }