#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t rw_mutex, mutex;
int read_count = 0, shared_data = 0;

void* reader(void* arg) {
    int id = *(int*)arg, j = 2;
    while (j--) {
        sem_wait(&mutex);
        if (++read_count == 1) sem_wait(&rw_mutex);
        sem_post(&mutex);

        printf("Reader %d: reading shared_data = %d\n", id, shared_data);
        sleep(1);

        sem_wait(&mutex);
        if (--read_count == 0) sem_post(&rw_mutex);
        sem_post(&mutex);

        sleep(rand() % 3);
    }
    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg, i = 2;
    while (i--) {
        sem_wait(&rw_mutex);
        shared_data++;
        printf("Writer %d: writing shared_data = %d\n", id, shared_data);
        sleep(2);
        sem_post(&rw_mutex);
        sleep(rand() % 4);
    }
    return NULL;
}

int main() {
    pthread_t rthreads[5], wthreads[2];
    int rids[5], wids[2];
    sem_init(&rw_mutex, 0, 1);
    sem_init(&mutex, 0, 1);
    srand(time(NULL));
    for (int i = 0; i < 5; i++) rids[i] = i + 1, pthread_create(&rthreads[i], NULL, reader, &rids[i]);
    for (int i = 0; i < 2; i++) wids[i] = i + 1, pthread_create(&wthreads[i], NULL, writer, &wids[i]);
    for (int i = 0; i < 5; i++) pthread_join(rthreads[i], NULL);
    for (int i = 0; i < 2; i++) pthread_join(wthreads[i], NULL);
    sem_destroy(&rw_mutex);
    sem_destroy(&mutex);
    printf("\n-- Program completed (Readers-Writers using semaphores) --\n");
    return 0;
}
