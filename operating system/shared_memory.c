#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

#define SHM_SIZE 1024

int main()
{
    int shmid;
    char *shared_memory;

    shmid = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);

    if(shmid < 0)
    {
        perror("shmget failed");
        exit(1);
    }

    pid_t pid = fork();

    if(pid < 0)
    {
        perror("fork failed");
        exit(1);
    }

    if(pid == 0)
    {
        shared_memory = (char *)shmat(shmid, NULL, 0);

        printf("Child reads: %s\n", shared_memory);

        shmdt(shared_memory);
    }
    else
    {
        shared_memory = (char *)shmat(shmid, NULL, 0);

        strcpy(shared_memory,
               "Hello from Parent Process using Shared Memory!");

        wait(NULL);

        shmdt(shared_memory);

        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}