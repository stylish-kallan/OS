#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#define N 5
#define MAX_EAT 3
#define LEFT (phnum + 4) % N
#define RIGHT (phnum + 1) % N
#define THINKING 0
#define HUNGRY 1
#define EATING 2

int state[N], phil[N] = {0, 1, 2, 3, 4}, eat_count[N] = {0};
sem_t mutex, S[N];

void test(int phnum) {
    if (state[phnum] == HUNGRY && state[LEFT] != EATING && state[RIGHT] != EATING) {
        state[phnum] = EATING;
        printf("Philosopher %d takes fork %d and %d\n", phnum + 1, LEFT + 1, phnum + 1);
        printf("Philosopher %d is Eating (count = %d)\n", phnum + 1, eat_count[phnum] + 1);
        sem_post(&S[phnum]);
    }
}

void take_fork(int phnum) {
    sem_wait(&mutex);
    state[phnum] = HUNGRY;
    printf("Philosopher %d is Hungry\n", phnum + 1);
    test(phnum);
    sem_post(&mutex);
    sem_wait(&S[phnum]);
    sleep(1);
}

void put_fork(int phnum) {
    sem_wait(&mutex);
    eat_count[phnum]++;
    state[phnum] = THINKING;
    printf("Philosopher %d putting fork %d and %d down\n", phnum + 1, LEFT + 1, phnum + 1);
    printf("Philosopher %d is Thinking\n", phnum + 1);
    test(LEFT);
    test(RIGHT);
    sem_post(&mutex);
}

void* philosopher(void* num) {
    int i = *(int*)num;
    while (eat_count[i] < MAX_EAT) {
        sleep(1);
        take_fork(i);
        put_fork(i);
    }
    printf("Philosopher %d has finished eating %d times and leaves the table.\n", i + 1, MAX_EAT);
    return NULL;
}

int main() {
    pthread_t thread_id[N];
    sem_init(&mutex, 0, 1);
    for (int i = 0; i < N; i++) sem_init(&S[i], 0, 0);
    for (int i = 0; i < N; i++) {
        pthread_create(&thread_id[i], NULL, philosopher, &phil[i]);
        printf("Philosopher %d is Thinking\n", i + 1);
    }
    for (int i = 0; i < N; i++) pthread_join(thread_id[i], NULL);
    printf("\nAll philosophers have finished eating %d times. Simulation ends.\n", MAX_EAT);
    return 0;
}
