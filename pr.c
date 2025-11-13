// Page Replacement Algorithm - FIFO
#include <stdio.h>

void FIFOReplacement(int frames[], int frameSize, int rfString[], int rfStringSize) {
    int front = 0, count = 0, pageFault = 0;
    for(int i = 0; i < rfStringSize; i++) {
        int page = rfString[i], idx = -1;
        for(int j = 0; j < frameSize; j++) {
            if(frames[j] == page) {
                idx = j;
                break;
            }
        }
        
        if(idx == -1) {
            pageFault++;
            if(count < frameSize) {
                frames[count++] = page;
            } else {
                frames[front] = page;
                front = (front + 1) % frameSize;
            }
        }
        
        printf("Current Frame: ");
        for(int j = 0; j < frameSize; j++) {
            if(frames[j] == -1) printf(" _ ");
            else printf(" %d ", frames[j]);
        }
        printf("\n");
    }
    printf("Total Page Fault: %d", pageFault);
}

int main() {
    int frameSize, rfSize;
    printf("Enter Frame Size: ");
    scanf("%d", &frameSize);
    printf("Enter length of reference string: ");
    scanf("%d", &rfSize);
    int frames[frameSize], rfString[rfSize];
    printf("Enter reference string: ");
    for(int i = 0; i < rfSize; i++)
        scanf("%d", &rfString[i]);
    for(int i = 0; i < frameSize; i++) 
        frames[i] = -1;
    FIFOReplacement(frames, frameSize, rfString, rfSize);
    return 0;
}
// Page Replacement Algorithm - LRU
#include <stdio.h>

void LRUReplacement(int frames[], int frameSize, int rfString[], int rfStringSize) {
    int time = 0, count = 0, pageFault = 0;
    int recent[frameSize];
    for(int i = 0; i < frameSize; i++) recent[i] = -1;
    
    for(int i = 0; i < rfStringSize; i++) {
        int page = rfString[i], idx = -1;
        time++;
        for(int j = 0; j < frameSize; j++) {
            if(frames[j] == page) {
                idx = j;
                recent[j] = time;
                break;
            }
        }
        
        if(idx == -1) {
            pageFault++;
            if(count < frameSize) {
                frames[count] = page;
                recent[count] = time;
                count++;
            } else {
                int lru = 0;
                for(int k = 0; k < frameSize; k++) {
                    if(recent[k] < recent[lru]) {
                        lru = k;
                    }
                }
                frames[lru] = page;
                recent[lru] = time;
            }
        }
        
        printf("Current Frame: ");
        for(int j = 0; j < frameSize; j++) {
            if(frames[j] == -1) printf(" _ ");
            else printf(" %d ", frames[j]);
        }
        printf("\n");
    }
    printf("Total Page Faults for LRU: %d", pageFault);
}

int main() {
    int frameSize, rfSize;
    printf("Enter Frame Size: ");
    scanf("%d", &frameSize);
    printf("Enter length of reference string: ");
    scanf("%d", &rfSize);
    int frames[frameSize], rfString[rfSize];
    printf("Enter reference string: ");
    for(int i = 0; i < rfSize; i++)
        scanf("%d", &rfString[i]);
    for(int i = 0; i < frameSize; i++) 
        frames[i] = -1;
    LRUReplacement(frames, frameSize, rfString, rfSize);
    return 0;
}
// Page Replacement Algorithm - Optimal
#include <stdio.h>

void OptimalReplacement(int frames[], int frameSize, int rfString[], int rfStringSize) {
    int count = 0, pageFault = 0;
    for(int i = 0; i < rfStringSize; i++) {
        int page = rfString[i], idx = -1;
        for(int j = 0; j < frameSize; j++) {
            if(frames[j] == page) {
                idx = j;
                break;
            }
        }

        if(idx == -1) { 
            pageFault++;
            if(count < frameSize) {
                frames[count++] = page;
            } else {
                int farthest = -1, replaceIdx = -1;
                for(int j = 0; j < frameSize; j++) {
                    int k;
                    for(k = i + 1; k < rfStringSize; k++) {
                        if(frames[j] == rfString[k]) {
                            break;
                        }
                    }
                    if(k == rfStringSize) {
                        replaceIdx = j; break;
                    }
                    if(k > farthest) {
                        farthest = k;
                        replaceIdx = j;
                    }
                }
                frames[replaceIdx] = page;
            }
        }
        
        printf("Current Frame: ");
        for(int j = 0; j < frameSize; j++) {
            if(frames[j] == -1) printf(" _ ");
            else printf(" %d ", frames[j]);
        }
        printf("\n");
    }
    printf("Total Page Faults for Optimal: %d\n", pageFault);
}

int main() {
    int frameSize, rfSize;
    printf("Enter Frame Size: ");
    scanf("%d", &frameSize);
    printf("Enter length of reference string: ");
    scanf("%d", &rfSize);
    int frames[frameSize], rfString[rfSize];
    printf("Enter reference string: ");
    for(int i = 0; i < rfSize; i++)
        scanf("%d", &rfString[i]);
    for(int i = 0; i < frameSize; i++) 
        frames[i] = -1;
    OptimalReplacement(frames, frameSize, rfString, rfSize);
    return 0;
}