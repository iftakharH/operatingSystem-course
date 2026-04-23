// SJF
#include <iostream>
using namespace std;
int main()
{
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    int a[n], b[n], ct[n], tat[n], wt[n], is_done[n] = {0};
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << " Arrival & Burst: ";
        cin >> a[i] >> b[i];
    }

    // SJF Logic
    int time = 0, done_count = 0;
    while (done_count < n)
    {
        int idx = -1, min_burst = 9999;
        for (int i = 0; i < n; i++)
        {
            if (a[i] <= time && !is_done[i] && b[i] < min_burst)
            {
                min_burst = b[i];
                idx = i;
            }
        }
        if (idx == -1)
        {
            time++;
            continue;
        } // Idle

        time += b[idx];
        ct[idx] = time;
        tat[idx] = ct[idx] - a[idx];
        wt[idx] = tat[idx] - b[idx];
        is_done[idx] = 1;
        done_count++;
    }

    cout << "\nPID\tAt\tBt\tCt\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
        cout << i + 1 << "\t" << a[i] << "\t" << b[i] << "\t" << ct[i] << "\t" << tat[i] << "\t" << wt[i] << endl;
    return 0;
}