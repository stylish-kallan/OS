#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <pthread.h>

void* fun(void* args) {
    printf("Thread fun\n");
    return NULL;
}

int main() {
    pthread_t thread_id;
    if(pthread_create(&thread_id, NULL, fun, NULL) != 0) return -1;
    pthread_join(thread_id, NULL);
    return 0;
}