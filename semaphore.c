#include <stdio.h>
 #include <pthread.h>
 #include <unistd.h>
 #include <stdatomic.h>
 typedef struct {
    atomic_int value;
 } Semaphore;
 void semaphore_init(Semaphore *s, int init) {
    atomic_init(&s->value, init);
 }
 void wait(Semaphore *s) {
    int old_val;
    while (1) {
        old_val = atomic_load(&s->value);
        while (old_val <= 0) {
            old_val = atomic_load(&s->value);
        }
        if (atomic_compare_exchange_weak(&s->value, &old_val, old_val - 1)) {
            break;
        }
    }
 }
void signal(Semaphore *s) {
    atomic_fetch_add(&s->value, 1);
 }
 Semaphore sem;
 void *process(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < 3; i++) {
        wait(&sem);
        printf("Process %d: entering critical section\n", id);
        sleep(1); 
        printf("Process %d: leaving critical section\n\n", id);
        signal(&sem);
        sleep(1); 
    }
    return NULL;
 }
 int main() {
    semaphore_init(&sem, 1);
    pthread_t t1, t2;
    int p1 = 1, p2 = 2;
    pthread_create(&t1, NULL, process, &p1);
    pthread_create(&t2, NULL, process, &p2);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
 }
