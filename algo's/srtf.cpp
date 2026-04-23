// SRTF
#include <iostream>
#include <climits>
using namespace std;
int main()
{
    int n;
    cout << "Enter the number of process: ";
    cin >> n;

    string pid[n];
    int ct[n], at[n], bt[n], tat[n], wt[n];
    bool com[n] = {false};

    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << " Arrival & Burst: ";
        cin >> at[i] >> bt[i];
    }

    int d = 0;
    int time = 0;

    while (d < n)
    {
        int id = -1;
        int min = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (at[i] <= time && com[i] == false && bt[i] < min)
            {
                min = bt[i];
                id = i;
            }
        }
        if (id == -1)
        {
            time++;
        }
        else
        {
            time += bt[id];
            ct[id] = time;
            tat[id] = ct[id] - at[id];
            wt[id] = tat[id] - bt[id];
            com[id] = true;
            d++;
        }
    }

    cout << "\nPID\tAt\tBt\tCt\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
        cout << i + 1 << "\t" << at[i] << "\t" << bt[i] << "\t" << ct[i] << "\t" << tat[i] << "\t" << wt[i] << endl;
}