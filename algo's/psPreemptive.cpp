// Priority Preemptive
#include <iostream>
using namespace std;
int main()
{
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int pid[n], at[n], bt[n], pt[n], remain[n], ct[n], tat[n], wt[n];

    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;
        cout << "\nProcess " << pid[i] << endl;
        cout << "Arrival Time: ";
        cin >> at[i];
        cout << "Burst Time: ";
        cin >> bt[i];
        cout << "Priority: ";
        cin >> pt[i];

        remain[i] = bt[i];
    }

    int completed = 0, time = 0;

    while (completed < n)
    {
        int highest = -1;
        int minPriority = 9999;

        for (int i = 0; i < n; i++)
        {
            if (at[i] <= time && remain[i] > 0)
            {
                if (pt[i] < minPriority)
                {
                    minPriority = pt[i];
                    highest = i;
                }
            }
        }
        if (highest != -1)
        {
            remain[highest]--;
            time++;

            if (remain[highest] == 0)
            {
                completed++;
                ct[highest] = time;
                tat[highest] = ct[highest] - at[highest];
                wt[highest] = tat[highest] - bt[highest];
            }
        }
        else
        {
            time++;
        }
    }

    cout << "pid\tat\tbt\tpt\tct\ttat\twt\n";
    for (int i = 0; i < n; i++)
    {
        cout << pid[i] << "\t" << at[i] << "\t" << bt[i] << "\t" << pt[i] << "\t" << ct[i] << "\t" << tat[i] << "\t" << wt[i] << endl;
    }
    return 0;
}