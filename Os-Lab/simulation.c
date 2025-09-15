#include <stdio.h>
#include <stdlib.h>


/*
pid → Process ID
arrival → Arrival time of the process
burst → Burst time (execution time needed)
priority → Priority level (for priority scheduling)
wait → Waiting time 
turnaround → Turnaround time 
remaining → Remaining time (for Round Robin and SJF)*/

//to store information of each process
struct Process {
    int pid, arrival, burst, priority, wait, turnaround, remaining;
};

void sortByArrival(struct Process p[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].arrival > p[j + 1].arrival) {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

void fcfs(struct Process p[], int n) {
    sortByArrival(p, n);
    int time = 0;
    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival)
            time = p[i].arrival;
        p[i].wait = time - p[i].arrival;
        time += p[i].burst;
        p[i].turnaround = p[i].wait + p[i].burst;
    }
}

void sjf(struct Process p[], int n) {
    int completed = 0, time = 0;
    while (completed < n) {
        int shortest = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0) {
                if (shortest == -1 || p[i].burst < p[shortest].burst)
                    shortest = i;
            }
        }
        if (shortest == -1) {
            time++;
        } else {
            p[shortest].wait = time - p[shortest].arrival;
            time += p[shortest].burst;
            p[shortest].turnaround = p[shortest].wait + p[shortest].burst;
            p[shortest].remaining = 0;
            completed++;
        }
    }
}

void priorityScheduling(struct Process p[], int n) {
    int completed = 0, time = 0;
    while (completed < n) {
        int highest = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0) {
                if (highest == -1 || p[i].priority < p[highest].priority)
                    highest = i;
            }
        }
        if (highest == -1) {
            time++;
        } else {
            p[highest].wait = time - p[highest].arrival;
            time += p[highest].burst;
            p[highest].turnaround = p[highest].wait + p[highest].burst;
            p[highest].remaining = 0;
            completed++;
        }
    }
}

void roundRobin(struct Process p[], int n, int quantum) {
    int time = 0, completed = 0;
    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0) {
                if (p[i].remaining > quantum) {
                    time += quantum;
                    p[i].remaining -= quantum;
                } else {
                    time += p[i].remaining;
                    p[i].turnaround = time - p[i].arrival;
                    p[i].wait = p[i].turnaround - p[i].burst;
                    p[i].remaining = 0;
                    completed++;
                }
            }
        }
    }
}

void printResults(struct Process p[], int n, char *name) {
    int totalWait = 0, totalTurnaround = 0;
    printf("\n%s Scheduling:\n", name);
    printf("%-5s %-10s %-10s %-10s %-10s %-10s\n", "PID", "Arrival", "Burst", "Priority", "Waiting", "Turnaround");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-10d %-10d %-10d %-10d %-10d\n", p[i].pid, p[i].arrival, p[i].burst, p[i].priority, p[i].wait, p[i].turnaround);
        totalWait += p[i].wait;
        totalTurnaround += p[i].turnaround;
    }
    printf("\nAverage Waiting Time: %.2f\n", (float)totalWait / n);
    printf("Average Turnaround Time: %.2f\n", (float)totalTurnaround / n);
}

int main() {
    int n, quantum, choice;
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid input!\n");
        return 1;
    }
    
    struct Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter arrival time for Process %d: ", p[i].pid);
        scanf("%d", &p[i].arrival);
        printf("Enter burst time for Process %d: ", p[i].pid);
        scanf("%d", &p[i].burst);
        printf("Enter priority for Process %d: ", p[i].pid);
        scanf("%d", &p[i].priority);
        p[i].remaining = p[i].burst;
    }
    
    printf("Enter time quantum for Round Robin: ");
    scanf("%d", &quantum);
    
    do {
        printf("\nChoose scheduling algorithm:\n1. FCFS\n2. SJF\n3. Priority\n4. Round Robin\n5. Exit\nEnter choice: ");
        if (scanf("%d", &choice) != 1 || choice < 1 || choice > 5) {
            printf("Invalid choice!\n");
            return 1;
        }
        
        struct Process temp[n];
        for (int i = 0; i < n; i++) {
            temp[i] = p[i];
        }
        
        switch (choice) {
            case 1: fcfs(temp, n); printResults(temp, n, "FCFS"); break;
            case 2: sjf(temp, n); printResults(temp, n, "SJF"); break;
            case 3: priorityScheduling(temp, n); printResults(temp, n, "Priority"); break;
            case 4: roundRobin(temp, n, quantum); printResults(temp, n, "Round Robin"); break;
            case 5: printf("Exiting...\n"); break;
        }
    } while (choice != 5);
    
    return 0;
}
