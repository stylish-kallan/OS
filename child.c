// Child process
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
// #include <sys/wait.h>

int main() {
    pid_t pid = fork();
    if(pid < 0) {
        printf("Fork failed");
        return -1;
    } else if (pid == 0) {
        printf("Child Process\n");
        printf("Parent PID: %d, Child PID: %d\n", getppid(), getpid());
    } else {
        printf("Parent Process\n");
        printf("Parent PID: %d, Child PID: %d\n", getpid(), pid);
        wait(NULL);
    }
    return 0;
}

// Zombie process
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
// #include <sys/wait.h>

int main() {
    pid_t pid = fork();
    if(pid < 0) {
        printf("Fork failed");
        return -1;
    } else if (pid == 0) {
        printf("Child Process\n");
        printf("Parent PID: %d, Child PID: %d\n", getppid(), getpid());
        exit(0);
    } else {
        printf("Parent Process\n");
        printf("Parent PID: %d, Child PID: %d\n", getpid(), pid);
        sleep(10);
    }
    return 0;
}

// Orphan process
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
// #include <sys/wait.h>

int main() {
    pid_t pid = fork();
    if(pid < 0) {
        printf("Fork failed");
        return -1;
    } else if (pid == 0) {
        printf("Child Process\n");
        printf("Parent PID: %d, Child PID: %d\n", getppid(), getpid());
        sleep(10);
        printf("Child Process\n");
        printf("Parent PID: %d, Child PID: %d\n", getppid(), getpid());
    } else {
        printf("Parent Process\n");
        printf("Parent PID: %d, Child PID: %d\n", getpid(), pid);
        exit(0);
    }
    return 0;
}

//execl()
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
// #include <sys/wait.h>

int main() {
    pid_t pid = fork();
    if(pid < 0) {
        printf("Fork failed");
        return -1;
    } else if (pid == 0) {
        printf("Child Process\n");
        printf("Parent PID: %d, Child PID: %d\n", getppid(), getpid());
        execl("/bin/ls", "ls","-l",(char*)NULL);
    } else {
        printf("Parent Process\n");
        printf("Parent PID: %d, Child PID: %d\n", getpid(), pid);
        wait(NULL);
    }
    return 0;
}