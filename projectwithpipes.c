#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/wait.h>
#define PROCESSES 3
#define RESOURCES 3
void calculateNeed(int need[PROCESSES][RESOURCES], int max[PROCESSES][RESOURCES], int allocation[PROCESSES][RESOURCES])
{
    for (int i = 0; i < PROCESSES; i++)
    {
        for (int j = 0; j < RESOURCES; j++)
        {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }
}
int main()
{
    int allocation[PROCESSES][RESOURCES] = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2}};
    int max[PROCESSES][RESOURCES] = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2}};
    int available[RESOURCES] = {3, 3, 2};
    int need[PROCESSES][RESOURCES];
    calculateNeed(need, max, allocation);

    int work[RESOURCES];
    bool finish[PROCESSES] = {false};
    for (int i = 0; i < RESOURCES; i++)
    {
        work[i] = available[i];
    }
    int pipes[PROCESSES][2];

    for (int i = 0; i < PROCESSES; i++)
    {
        if (pipe(pipes[i]) == -1)
        {
            perror("Pipe failed");
            return 1;
        }

        pid_t pid = fork();

        if (pid < 0)
        {
            perror("Fork failed");
            return 1;
        }
        else if (pid == 0)
        {
            close(pipes[i][0]);
            bool canFinish = true;
            for (int j = 0; j < RESOURCES; j++)
            {
                if (need[i][j] > work[j])
                {
                    canFinish = false;
                    break;
                }
            }
            if (canFinish)
            {
                write(pipes[i][1], allocation[i], sizeof(int) * RESOURCES);
            }
            else
            {
                int empty[RESOURCES] = {0};
                write(pipes[i][1], empty, sizeof(int) * RESOURCES);
            }
            close(pipes[i][1]);
            return 0;
        }
    }
    for (int i = 0; i < PROCESSES; i++)
    {
        close(pipes[i][1]);
    }

    bool safe = true;
    for (int i = 0; i < PROCESSES; i++)
    {
        int released[RESOURCES];
        read(pipes[i][0], released, sizeof(int) * RESOURCES);
        for (int j = 0; j < RESOURCES; j++)
        {
            work[j] += released[j];
        }
        close(pipes[i][0]);

        if (released[0] == 0 && released[1] == 0 && released[2] == 0)
        {
            safe = false;
            break;
        }
    }
    for (int i = 0; i < PROCESSES; i++)
    {
        wait(NULL);
    }
    if (safe)
    {
        printf("No Deadlock: The system is in a safe state.\n");
    }
    else
    {
        printf("Deadlock detected: The system is not in a safe state.\n");
    }
    return 0;
}