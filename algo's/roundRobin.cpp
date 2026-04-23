// Round Robin
#include <iostream>
#include <queue>
using namespace std;
int main()
{
    int n, q_time;
    queue<int> q;
    cout << "Enter number of processes and Quantum: ";
    cin >> n >> q_time;
    int a[n], b[n], rt[n], ct[n], tat[n], wt[n];
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << " Arrival & Burst: ";
        cin >> a[i] >> b[i];
        rt[i] = b[i];
    }

    // Round Robin Logic
    int time = 0, done = 0;
    bool visited[10] = {false};

    // Find who is here at time 0
    for (int i = 0; i < n; i++)
    {
        if (a[i] <= time)
        {
            q.push(i);
            visited[i] = true;
        }
    }

    while (done < n)
    {
        if (q.empty())
        {
            time++;
            continue;
        }
        int idx = q.front();
        q.pop();

        int run = min(rt[idx], q_time);
        rt[idx] -= run;
        time += run;

        // Check for NEW arrivals during the time the process was running
        for (int i = 0; i < n; i++)
        {
            if (a[i] <= time && !visited[i])
            {
                q.push(i);
                visited[i] = true;
            }
        }

        if (rt[idx] == 0)
        {
            done++;
            ct[idx] = time;
            tat[idx] = ct[idx] - a[idx];
            wt[idx] = tat[idx] - b[idx];
        }
        else
        {
            q.push(idx); // Still has work? Back of the line!
        }
    }

    cout << "\nPID\tAt\tBt\tCt\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
        cout << i + 1 << "\t" << a[i] << "\t" << b[i] << "\t" << ct[i] << "\t" << tat[i] << "\t" << wt[i] << endl;
    return 0;
}