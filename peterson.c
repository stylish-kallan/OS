#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#define TRUE 1
sem_t mutex;
void *process(void *arg) {
    int self = *(int *)arg;
    for (int i = 0; i < 3; i++) {
        sem_wait(&mutex);
        printf("Process %d entering critical section, time %d.\n", self, i + 1);
        sleep(1);
        printf("Process %d leaving critical section\n\n", self);
        sem_post(&mutex);
        sleep(1);
    }
    return NULL;
}
int main() {
    pthread_t t0, t1;
    int p0 = 0, p1 = 1;
    sem_init(&mutex, 0, 1);
    pthread_create(&t0, NULL, process, &p0);
    pthread_create(&t1, NULL, process, &p1);
    pthread_join(t0, NULL);
    pthread_join(t1, NULL);
    sem_destroy(&mutex);
    return 0;
}