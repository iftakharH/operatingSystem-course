// Priority Non-Preemptive
#include <iostream>
#include <climits>
using namespace std;
int main()
{
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    int pid[n], arrival[n], burst[n], priority[n];
    int completion[n], waiting[n], turnaround[n];
    bool done[n];

    for (int i = 0; i < n; i++)
    {
        cout << "\nProcess " << i << endl;
        pid[i] = i;
        cout << "Arrival Time: ";
        cin >> arrival[i];
        cout << "Burst Time: ";
        cin >> burst[i];
        cout << "Priority (smaller number = higher priority): ";
        cin >> priority[i];
        done[i] = false;
    }

    int completed = 0, time = 0;

    while (completed < n)
    {
        int idx = -1;
        int highest_priority = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (arrival[i] <= time && done[i] == false)
            {
                if (priority[i] < highest_priority)
                {
                    highest_priority = priority[i];
                    idx = i;
                }
            }
        }

        if (idx != -1)
        {
            time += burst[idx];
            completion[idx] = time;
            turnaround[idx] = completion[idx] - arrival[idx];
            waiting[idx] = turnaround[idx] - burst[idx];
            done[idx] = true;
            completed++;
        }
        else
        {
            time++;
        }
    }

    cout << "\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
    {
        cout << pid[i] << "\t" << arrival[i] << "\t" << burst[i] << "\t" << priority[i] << "\t" << completion[i] << "\t" << turnaround[i] << "\t" << waiting[i] << endl;
    }

    return 0;
}