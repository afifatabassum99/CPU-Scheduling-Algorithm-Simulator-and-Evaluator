#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int id;             // Process ID
    int burst_time;     // Burst time
    int arrival_time;   // Arrival time (default is 0)
    int waiting_time;   // Waiting time
    int priority;       // Priority
    int remaining_time; // For Round Robin
} Process;

// Function to initialize processes
void initialize_processes(Process processes[], int n) {
    for (int i = 0; i < n; i++) {
        processes[i].id = i + 1;
        printf("\nEnter burst time for process P%d: ", processes[i].id);
        scanf("%d", &processes[i].burst_time);
        printf("Enter arrival time for process P%d: ", processes[i].id);
        scanf("%d", &processes[i].arrival_time);
        printf("Enter priority for process P%d: ", processes[i].id);
        scanf("%d", &processes[i].priority);
        processes[i].waiting_time = 0;
        processes[i].remaining_time = processes[i].burst_time; // For Round Robin
    }
}

// Function to calculate average waiting time
void calculate_average_waiting_time(Process processes[], int n, float *avg_waiting_time) {
    int total_waiting_time = 0;

    for (int i = 0; i < n; i++) {
        total_waiting_time += processes[i].waiting_time;
    }

    *avg_waiting_time = (float)total_waiting_time / n;
}

// Function to print Gantt chart
void print_gantt_chart(Process processes[], int n) {
    printf("\nGantt Chart:\n");
    for (int i = 0; i < n; i++) {
        printf("| P%d ", processes[i].id);
    }
    printf("|\n");
}

// First-Come, First-Served (FCFS) Scheduling
void fcfs(Process processes[], int n) {
    processes[0].waiting_time = 0;

    for (int i = 1; i < n; i++) {
        processes[i].waiting_time = processes[i - 1].waiting_time + processes[i - 1].burst_time;
    }

    print_gantt_chart(processes, n);

    float avg_waiting_time;
    calculate_average_waiting_time(processes, n, &avg_waiting_time);

    printf("\nAverage Waiting Time: %.2f\n", avg_waiting_time);
}

// Shortest Job First (SJF) Scheduling
void sjf(Process processes[], int n) {
    // Sort processes by burst time
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (processes[j].burst_time < processes[i].burst_time) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }

    fcfs(processes, n); // Use FCFS logic after sorting
}

// Round Robin (RR) Scheduling
void round_robin(Process processes[], int n, int quantum) {
    int time = 0, completed = 0;
    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (processes[i].remaining_time > 0) {
                printf("| P%d ", processes[i].id);
                if (processes[i].remaining_time <= quantum) {
                    time += processes[i].remaining_time;
                    processes[i].waiting_time = time - processes[i].burst_time;
                    processes[i].remaining_time = 0;
                    completed++;
                } else {
                    time += quantum;
                    processes[i].remaining_time -= quantum;
                }
            }
        }
    }
    printf("|\n");

    float avg_waiting_time;
    calculate_average_waiting_time(processes, n, &avg_waiting_time);

    printf("\nAverage Waiting Time: %.2f\n", avg_waiting_time);
}

// Priority Scheduling
void priority_scheduling(Process processes[], int n) {
    // Sort processes by priority
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (processes[j].priority < processes[i].priority) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }

    fcfs(processes, n); // Use FCFS logic after sorting
}

// Comparison module for determining the best algorithm
void compare_algorithms(Process processes[], int n, int quantum) {
    printf("\nComparison Module:\n");

    Process temp_fcfs[MAX_PROCESSES], temp_sjf[MAX_PROCESSES], temp_rr[MAX_PROCESSES], temp_priority[MAX_PROCESSES];

    // Make copies of the processes to preserve original data
    for (int i = 0; i < n; i++) {
        temp_fcfs[i] = processes[i];
        temp_sjf[i] = processes[i];
        temp_rr[i] = processes[i];
        temp_priority[i] = processes[i];
    }

    // FCFS Algorithm
    printf("\nFCFS:");
    fcfs(temp_fcfs, n);

    // SJF Algorithm
    printf("\nSJF:");
    sjf(temp_sjf, n);

    // Round Robin Algorithm
    printf("\nRound Robin:");
    round_robin(temp_rr, n, quantum);

    // Priority Scheduling Algorithm
    printf("\nPriority Scheduling:");
    priority_scheduling(temp_priority, n);
}

// Main menu
void menu(Process processes[], int n) {
    int choice, quantum;

    while (true) {
        printf("\nCPU Scheduling Simulator\n");
        printf("1. First-Come, First-Served (FCFS)\n");
        printf("2. Shortest Job First (SJF)\n");
        printf("3. Round Robin (RR)\n");
        printf("4. Priority Scheduling\n");
        printf("5. Compare All Algorithms\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fcfs(processes, n);
                break;
            case 2:
                sjf(processes, n);
                break;
            case 3:
                printf("Enter time quantum: ");
                scanf("%d", &quantum);
                round_robin(processes, n, quantum);
                break;
            case 4:
                priority_scheduling(processes, n);
                break;
            case 5:
                printf("Enter time quantum for Round Robin: ");
                scanf("%d", &quantum);
                compare_algorithms(processes, n, quantum);
                break;
            case 6:
                printf("Exit\n");
                return;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

// Main function
int main() {
    Process processes[MAX_PROCESSES];
    int n;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    initialize_processes(processes, n);
    menu(processes, n);

    return 0;
}
