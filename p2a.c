#include <stdio.h>

int a[10], b[10], no[10], wt[10], ta[10];

int main()
{
    int i, j, sb = 0, n, l, temp;
    float avgw, tw = 0, tt = 0, avgt;

    printf("Enter no of processes:\n");
    scanf("%d", &n);

    // Read arrival time and burst time
    for (i = 0; i < n; i++)
    {
        no[i] = i;

        printf("Enter the Arrival time and Burst time for process %d:\n", i);
        scanf("%d%d", &a[i], &b[i]);
    }

    // Sort processes according to arrival time
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;

                temp = b[j];
                b[j] = b[j + 1];
                b[j + 1] = temp;

                temp = no[j];
                no[j] = no[j + 1];
                no[j + 1] = temp;
            }
        }
    }

    l = a[0];

    // Calculate Waiting Time and Turnaround Time
    for (i = 0; i < n; i++)
    {
        if (i == 0)
        {
            sb = l;
        }
        else
        {
            sb = sb + b[i - 1];
        }

        wt[i] = sb - a[i];
        ta[i] = wt[i] + b[i];
    }

    // Calculate total waiting time and turnaround time
    for (i = 0; i < n; i++)
    {
        tw = tw + wt[i];
        tt = tt + ta[i];
    }

    // Calculate averages
    avgw = tw / n;
    avgt = tt / n;

    // Display results
    printf("\nProcess\t\tAT\tBT\tWT\tTAT\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t\t%d\t%d\t%d\t%d\n",
               no[i], a[i], b[i], wt[i], ta[i]);
    }

    printf("\nAverage WT is %f\n", avgw);
    printf("Average TAT is %f\n", avgt);

    return 0;
}
