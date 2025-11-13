// Memory Allocation
#include <stdio.h>

void FirstFit(int blocks[], int b, int process[], int p) {
    int allocated[p], occupied[b];
    for(int i = 0; i < p; i++) allocated[i] = -1;
    for(int i = 0; i < b; i++) occupied[i] = 0;
    for(int i = 0; i < p; i++) {
        for(int j = 0; j < b; j++) {
            if(blocks[j] >= process[i] && !occupied[j]) {
                allocated[i] = j;
                occupied[j] = 1;
                break;
            }
        }
    }
    printf("\nFirst Fit Allocation:\n");
    for(int i = 0; i < p; i++) {
        if(allocated[i] == -1) {
            printf("Process %d(%d) -> Unallocated\n", i + 1, process[i]);
        } else {
            printf("Process %d(%d) -> Block %d(%d)\n", i + 1, process[i], allocated[i] + 1, blocks[allocated[i]]);
        }
    }
}

void BestFit(int blocks[], int b, int process[], int p) {
    int allocated[p], occupied[b];
    for(int i = 0; i < p; i++) allocated[i] = -1;
    for(int i = 0; i < b; i++) occupied[i] = 0;
    for(int i = 0; i < p; i++) {
        int bestFit = -1;
        for(int j = 0; j < b; j++) {
            if(blocks[j] >= process[i] && !occupied[j]) {
                if(bestFit == -1 || blocks[j] < blocks[bestFit]) {
                    bestFit = j;
                }
            }
        }
        if(bestFit != -1) {
            allocated[i] = bestFit;
            occupied[bestFit] = 1;
        }
    }
    printf("\nBest Fit Allocation:\n");
    for(int i = 0; i < p; i++) {
        if(allocated[i] == -1) {
            printf("Process %d(%d) -> Unallocated\n", i + 1, process[i]);
        } else {
            printf("Process %d(%d) -> Block %d(%d)\n", i + 1, process[i], allocated[i] + 1, blocks[allocated[i]]);
        }
    }
}

void WorstFit(int blocks[], int b, int process[], int p) {
    int allocated[p], occupied[b];
    for(int i = 0; i < p; i++) allocated[i] = -1;
    for(int i = 0; i < b; i++) occupied[i] = 0;
    for(int i = 0; i < p; i++) {
        int worstFit = -1;
        for(int j = 0; j < b; j++) {
            if(blocks[j] >= process[i] && !occupied[j]) {
                if(worstFit == -1 || blocks[j] > blocks[worstFit]) {
                    worstFit = j;
                }
            }
        }
        if(worstFit != -1) {
            allocated[i] = worstFit;
            occupied[worstFit] = 1;
        }
    }
    printf("\nWorst Fit Allocation:\n");
    for(int i = 0; i < p; i++) {
        if(allocated[i] == -1) {
            printf("Process %d(%d) -> Unallocated\n", i + 1, process[i]);
        } else {
            printf("Process %d(%d) -> Block %d(%d)\n", i + 1, process[i], allocated[i] + 1, blocks[allocated[i]]);
        }
    }
}

int main() {
    int b, p;
    printf("Enter number of blocks: ");
    scanf("%d", &b);
    printf("Enter number of processes: ");
    scanf("%d", &p);
    int blocks[b], process[p];
    printf("Enter memory block sizes: ");
    for(int i = 0; i < b; i++)
        scanf("%d", &blocks[i]);
    printf("Enter process sizes: ");
    for(int i = 0; i < p; i++)
        scanf("%d", &process[i]);
    printf("\n");
    FirstFit(blocks, b, process, p);
    BestFit(blocks, b, process, p);
    WorstFit(blocks, b, process, p);
    return 0;    
}