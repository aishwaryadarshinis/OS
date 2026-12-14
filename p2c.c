#include <stdio.h>

struct process
{
    char name;
    int at, bt, wt, tt, rt;
    int completed;
    float ntt;
} p[10];

int n;
int q[10];              // Queue
int front = -1, rear = -1;

// Function to insert process into queue
void enqueue(int i)
{
    if (rear == 9)
    {
        printf("Overflow");
        return;
    }

    rear++;
    q[rear] = i;

    if (front == -1)
    {
        front = 0;
    }
}

// Function to remove process from queue
int dequeue()
{
    if (front == -1)
    {
        printf("Underflow");
        return -1;
    }

    int temp = q[front];

    if (front == rear)
    {
        front = rear = -1;
    }
    else
    {
        front++;
    }

    return temp;
}

// Check whether process is already in queue
int isInQueue(int i)
{
    int k;

    for (k = front; k <= rear; k++)
    {
        if (q[k] == i)
        {
            return 1;
        }
    }

    return 0;
}

// Sort processes according to arrival time
void sortByArrival()
{
    struct process temp;
    int i, j;

    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (p[i].at > p[j].at)
            {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
}

int main()
{
    int i, j, time = 0, sum_bt = 0, tq;
    char c;

    float avgwt = 0, avgtt = 0;

    printf("Enter no of processes: ");
    scanf("%d", &n);

    // Read process details
    for (i = 0, c = 'A'; i < n; i++, c++)
    {
        p[i].name = c;

        printf("\nEnter the arrival time and burst time of process %c: ",
               p[i].name);

        scanf("%d%d", &p[i].at, &p[i].bt);

        p[i].rt = p[i].bt;
        p[i].completed = 0;

        sum_bt += p[i].bt;
    }

    printf("\nEnter the time quantum: ");
    scanf("%d", &tq);

    sortByArrival();

    enqueue(0);          // Enqueue the first process

    printf("\nProcess execution order: ");

    // Execute processes using Round Robin
    for (time = p[0].at; time < sum_bt;)
    {
        i = dequeue();

        if (p[i].rt <= tq)
        {
            // Process completes within time quantum
            time += p[i].rt;

            p[i].rt = 0;
            p[i].completed = 1;

            printf(" %c ", p[i].name);

            p[i].wt = time - p[i].at - p[i].bt;
            p[i].tt = time - p[i].at;

            p[i].ntt = (float)p[i].tt / p[i].bt;

            // Enqueue newly arrived processes
            for (j = 0; j < n; j++)
            {
                if (p[j].at <= time &&
                    p[j].completed != 1 &&
                    isInQueue(j) != 1)
                {
                    enqueue(j);
                }
            }
        }
        else
        {
            // Process requires more than one time quantum
            time += tq;

            p[i].rt -= tq;

            printf(" %c ", p[i].name);

            // Enqueue newly arrived processes
            for (j = 0; j < n; j++)
            {
                if (p[j].at <= time &&
                    p[j].completed != 1 &&
                    i != j &&
                    isInQueue(j) != 1)
                {
                    enqueue(j);
                }
            }

            enqueue(i);      // Re-enqueue unfinished process
        }
    }

    // Display process details
    printf("\n\nName\tArrival Time\tBurst Time\tWaiting Time\tTurnAround Time");

    for (i = 0; i < n; i++)
    {
        avgwt += p[i].wt;
        avgtt += p[i].tt;

        printf("\n%c\t%d\t\t%d\t\t%d\t\t%d",
               p[i].name, p[i].at, p[i].bt,
               p[i].wt, p[i].tt);
    }

    // Display averages
    printf("\n\nAverage waiting time: %f", avgwt / n);

    printf("\nAverage turnaround time: %f\n", avgtt / n);

    return 0;
}
