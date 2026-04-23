#include <iostream>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

void runRoundRobin(int n, vector<int> arrival, vector<int> burst, bool isDynamic, int fixedQ)
{
    //Initialization
    vector<int> remaining = burst;
    vector<int> completion(n), waiting(n), tat(n);
    queue<int> readyQ;

    int currentTime = 0, completed = 0, contextSwitches = 0, lastPid = -1;

    while (completed < n)
    {
        // 1. Add arrived processes to the ready queue
        for (int i = 0; i < n; i++)
        {
            bool inQueue = false;
            queue<int> temp = readyQ;
            while(!temp.empty())
            {
                if(temp.front() == i)
                    inQueue = true;
                temp.pop();
            }

            if (arrival[i] <= currentTime && remaining[i] > 0 && !inQueue)
            {
                readyQ.push(i);
            }
        }

        // 2. Handle Idle CPU
        if (readyQ.empty())
        {
            currentTime++;
            continue;
        }

        // 3. Recalculate Quantum if Dynamic
        int quantum;
        if (isDynamic)
        {
            double sum = 0;
            int count = 0;
            queue<int> temp = readyQ;
            while (!temp.empty())
            {
                sum += remaining[temp.front()];
                temp.pop();
                count++;
            }
            quantum = ceil(sum / count);
        }
        else
        {
            quantum = fixedQ;
        }

        // 4. Execution
        int idx = readyQ.front();
        readyQ.pop();

        if (lastPid != -1 && lastPid != idx)
            contextSwitches++;
        lastPid = idx;

        int runTime = min(quantum, remaining[idx]);
        remaining[idx] -= runTime;
        currentTime += runTime;

        // 5. Check for arrivals during execution
        for (int i = 0; i < n; i++)
        {
            bool inQueue = false;
            queue<int> temp = readyQ;
            while(!temp.empty())
            {
                if(temp.front() == i)
                    inQueue = true;
                temp.pop();
            }

            if (arrival[i] > (currentTime - runTime) && arrival[i] <= currentTime &&
                    remaining[i] > 0 && i != idx && !inQueue)
            {
                readyQ.push(i);
            }
        }

        // 6. Finish or Re-queue
        if (remaining[idx] == 0)
        {
            completion[idx] = currentTime;
            tat[idx] = completion[idx] - arrival[idx];
            waiting[idx] = tat[idx] - burst[idx];
            completed++;
        }
        else
        {
            readyQ.push(idx);
        }
    }

    // Output Table
    cout << "\nPID\tArrival\tBurst\tCT\tTAT\tWT" << endl;
    double totalW = 0, totalT = 0;
    for (int i = 0; i < n; i++)
    {
        cout << i + 1 << "\t" << arrival[i] << "\t" << burst[i] << "\t"
            << completion[i] << "\t" << tat[i] << "\t" << waiting[i] << endl;
        totalW += waiting[i];
        totalT += tat[i];
    }
    cout << "Avg Waiting: " << totalW / n << "  | Avg TAT: " << totalT / n
        << "  | Switches: " << contextSwitches << endl;
}

int main()
{
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<int> arrival(n), burst(n);
    double totalB = 0;
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i+1 << " Arrival & Burst: ";
        cin >> arrival[i] >> burst[i];
        totalB += burst[i];
    }

    int fixedQ = ceil(totalB / n);

    cout << "\n--- DYNAMIC QUANTUM RR ---";
    runRoundRobin(n, arrival, burst, true, 0);

    cout << "\n--- FIXED QUANTUM RR (Q=" << fixedQ << ") ---";
    runRoundRobin(n, arrival, burst, false, fixedQ);

    return 0;
}
