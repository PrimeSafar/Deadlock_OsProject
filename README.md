# Banker's Algorithm with Processes

This program implements the Banker's Algorithm for deadlock avoidance using Unix processes and pipes for inter-process communication.

## Overview

The program simulates the Banker's Algorithm, which is used in operating systems to avoid deadlocks by ensuring that resource allocation requests don't lead the system into an unsafe state. The implementation uses multiple processes (one for each process in the system) and pipes for communication between the parent and child processes.

## Algorithm Description

The Banker's Algorithm works by:
1. Calculating the **need** matrix (maximum resources needed minus currently allocated resources)
2. Checking if processes can be satisfied with available resources
3. Releasing resources back to the system when processes finish
4. Determining if the system is in a **safe state** (no deadlock) or **unsafe state** (potential deadlock)

## Code Structure

### Key Components

- **Allocation Matrix**: Resources currently allocated to each process
- **Max Matrix**: Maximum resources each process may need
- **Available Array**: Resources currently available in the system
- **Need Matrix**: Calculated as `Max - Allocation` for each process

### Functions

- `calculateNeed()`: Computes the need matrix from max and allocation matrices
- `main()`: Implements the core algorithm using processes and pipes

### Process Communication

- Each child process represents one process in the system
- Pipes are used to communicate resource allocation information
- Child processes determine if they can finish with current resources
- Parent process collects results and determines system safety

## Compilation and Execution

```bash
gcc -o banker banker.c
./banker
```

## Expected Output

The program will output one of two messages:
- `"No Deadlock: The system is in a safe state."`
- `"Deadlock detected: The system is not in a safe state."`

## Configuration

You can modify the constants at the top of the file:
- `PROCESSES`: Number of processes in the system
- `RESOURCES`: Number of resource types

The allocation, max, and available arrays can be modified to test different scenarios.

## Error Handling

The program includes error handling for:
- Pipe creation failures
- Fork failures

## Safety Check

The algorithm ensures that resource allocation follows the safety criteria:
1. **Safety Check**: Verifies if the system can allocate resources to each process in some sequence
2. **Resource Allocation**: Only allocates if it leads to a safe state
3. **Deadlock Detection**: Identifies if the system is in a deadlock state
