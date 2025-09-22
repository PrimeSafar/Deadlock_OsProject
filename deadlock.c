#include <stdio.h>
#include <stdbool.h>

#define PROCESSES 3
#define RESOURCES 3

bool isSafeState(int allocation[PROCESSES][RESOURCES], int max[PROCESSES][RESOURCES], int available[RESOURCES])
{
    int work[RESOURCES];
    bool finish[PROCESSES] = {false};
    int need[PROCESSES][RESOURCES];

    for (int i = 0; i < PROCESSES; i++)
    {
        for (int j = 0; j < RESOURCES; j++)
        {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    for (int i = 0; i < RESOURCES; i++)
    {
        work[i] = available[i];
    }

    bool found;
    do
    {
        found = false;
        for (int i = 0; i < PROCESSES; i++)
        {
            if (!finish[i])
            {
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
                    for (int j = 0; j < RESOURCES; j++)
                    {
                        work[j] += allocation[i][j];
                    }
                    finish[i] = true;
                    found = true;
                }
            }
        }
    } while (found);

    for (int i = 0; i < PROCESSES; i++)
    {
        if (!finish[i])
        {
            return false;
        }
    }
    return true;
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

    if (isSafeState(allocation, max, available))
    {
        printf("No Deadlock: The system is in a safe state.\n");
    }
    else
    {
        printf("Deadlock detected: The system is not in a safe state.\n");
    }

    return 0;
}
