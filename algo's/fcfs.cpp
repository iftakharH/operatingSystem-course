// FCFS
#include <iostream>
using namespace std;
int main()
{
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int a[n], b[n], ct[n], tat[n], wt[n];
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << " Arrival & Burst: ";
        cin >> a[i] >> b[i];
    }

    // FCFS Logic
    int currentTime = 0;
    for (int i = 0; i < n; i++)
    {
        if (currentTime < a[i])
            currentTime = a[i];
        ct[i] = currentTime + b[i];
        currentTime = ct[i];
        tat[i] = ct[i] - a[i];
        wt[i] = tat[i] - b[i];
    }

    cout << "\nPID\tAt\tBt\tCt\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
        cout << i + 1 << "\t" << a[i] << "\t" << b[i] << "\t" << ct[i] << "\t" << tat[i] << "\t" << wt[i] << endl;
    return 0;
}