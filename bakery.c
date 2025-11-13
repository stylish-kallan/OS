#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#define N 5
sem_t mutex;
void *process(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < 2; i++) {
        sem_wait(&mutex);
        printf("Process %d entering critical section, times %d.\n", id, i + 1);
        sleep(1);
        printf("Process %d leaving critical section.\n", id);
        sem_post(&mutex);
        printf("\n");
        sleep(1);
    }
    return NULL;
}
int main() {
    pthread_t threads[N];
    int ids[N];
    sem_init(&mutex, 0, 1);
    for (int i = 0; i < N; i++) ids[i] = i, pthread_create(&threads[i], NULL, process, &ids[i]);
    for (int i = 0; i < N; i++) pthread_join(threads[i], NULL);
    sem_destroy(&mutex);
    return 0;
}
