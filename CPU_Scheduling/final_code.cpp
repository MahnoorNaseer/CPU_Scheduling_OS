#include <iostream>
using namespace std;

/*
 ==============================
 TERMINAL COLORS
 ===============================
 */
#define RESET   "\033[0m"
#define BLUE    "\033[44m"   // background blue
#define GREEN   "\033[32m"   // text green
#define RED     "\033[41m"   // background red
#define YELLOW  "\033[33m"   // text yellow
#define CYAN    "\033[36m"   // text cyan

 /*
   ===============================
   PROCESS STRUCTURE
   ===============================
  */

struct Process
{
    int pid, at, bt, pr, wt, tat, rt;
};

/*
  ============================== =
  COLORED GANTT CHART
  ===============================
*/

void printGanttColored(int timeline[], int size)
{
    cout << "\n\n" << YELLOW << "======== GANTT CHART ========" << RESET << "\n\n";

    // Top bar
    for (int i = 0; i < size; i++) cout << "----";
    {
        cout << "-\n|";
    }

    // Process IDs in colored boxes
    for (int i = 0; i < size; i++)
    {
        if (timeline[i] == -1)
        {
            cout << RED << "IDL" << RESET << "|";
        }
        else
        {
            cout << CYAN << GREEN << "P " << timeline[i] << RESET << "|";
        }
    }

    // Bottom bar
    cout << endl;
    for (int i = 0; i < size; i++)cout << "----";
    {
        cout << "-\n";
    }

    // Time labels (0 to end)
    cout << YELLOW << "0";
    for (int i = 1; i <= size; i++)
    {
        cout << "   " << i;
    }
    cout << RESET << "\n\n";
}


/*
   ===============================
   FCFS ALGORITHM
   ===============================
 */
void fcfs(Process p[], int n)
{
    int timeline[200], tIndex = 0;
    int time = 0;

    cout << YELLOW << endl << " ===== FCFS Scheduling ===== " << endl << RESET;

    // Sort by arrival time
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (p[i].at > p[j].at)
            {
                Process t = p[i];
                p[i] = p[j];
                p[j] = t;
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (time < p[i].at)
        {
            while (time < p[i].at)
            {
                timeline[tIndex++] = -1;
                time++;
            }
        }

        p[i].rt = time - p[i].at;
        p[i].wt = p[i].rt;

        for (int b = 0; b < p[i].bt; b++)
        {
            timeline[tIndex++] = p[i].pid;
            time++;
        }
        p[i].tat = p[i].wt + p[i].bt;
    }

    printGanttColored(timeline, tIndex);

    cout << YELLOW << "PID\tWT\tTAT\tRT\n" << RESET;
    for (int i = 0; i < n; i++)
    {
        cout << p[i].pid << "\t" << p[i].wt << "\t" << p[i].tat << "\t" << p[i].rt << "\n";
    }
}

/*
   ===============================
   SJF (Non-preemptive)
   ===============================
*/
void sjf(Process p[], int n)
{
    int visited[20] = { 0 };
    int timeline[200], tIndex = 0;
    int time = 0, completed = 0;

    cout << YELLOW << endl << " ===== SJF Scheduling ===== " << endl << RESET;

    while (completed < n)
    {
        int index = -1, minBT = 9999;

        for (int i = 0; i < n; i++)
        {
            if (p[i].at <= time && !visited[i] && p[i].bt < minBT)
            {
                minBT = p[i].bt;
                index = i;
            }
        }

        if (index == -1)
        {
            timeline[tIndex++] = -1;
            time++;
            continue;
        }

        visited[index] = 1;
        p[index].rt = time - p[index].at;
        p[index].wt = p[index].rt;

        for (int b = 0; b < p[index].bt; b++)
        {
            timeline[tIndex++] = p[index].pid;
            time++;
        }

        p[index].tat = p[index].wt + p[index].bt;
        completed++;
    }

    printGanttColored(timeline, tIndex);

    cout << YELLOW << "PID\tWT\tTAT\tRT\n" << RESET;
    for (int i = 0; i < n; i++)
    {
        cout << p[i].pid << "\t" << p[i].wt << "\t" << p[i].tat << "\t" << p[i].rt << "\n";
    }
}

/*
   ===============================
   SRTF (Preemptive SJF)
   ===============================
*/
void srtf(Process p[], int n)
{
    int rt[20], time = 0, completed = 0;
    int timeline[200], tIndex = 0;

    cout << YELLOW << endl << " ===== SRTF Scheduling ===== " << endl << RESET;

    for (int i = 0; i < n; i++)
    {
        rt[i] = p[i].bt;
    }

    while (completed < n)
    {
        int index = -1, minRT = 9999;

        for (int i = 0; i < n; i++)
        {
            if (p[i].at <= time && rt[i] > 0 && rt[i] < minRT)
            {
                minRT = rt[i];
                index = i;
            }
        }

        if (index == -1)
        {
            timeline[tIndex++] = -1;
            time++;
            continue;
        }

        if (rt[index] == p[index].bt)
        {
            p[index].rt = time - p[index].at;
        }

        timeline[tIndex++] = p[index].pid;
        rt[index]--;
        time++;

        if (rt[index] == 0)
        {
            completed++;
            p[index].tat = time - p[index].at;
            p[index].wt = p[index].tat - p[index].bt;
        }
    }

    printGanttColored(timeline, tIndex);

    cout << YELLOW << "PID\tWT\tTAT\tRT\n" << RESET;
    for (int i = 0; i < n; i++)
    {
        cout << p[i].pid << "\t" << p[i].wt << "\t" << p[i].tat << "\t" << p[i].rt << "\n";
    }
}

/*
   ============================== =
   PRIORITY (Non-preemptive)
   ===============================
*/
void priority(Process p[], int n)
{
    int visited[20] = { 0 };
    int time = 0, completed = 0;
    int timeline[200], tIndex = 0;

    cout << YELLOW << "\n===== Priority Scheduling =====\n" << RESET;

    while (completed < n)
    {
        int index = -1, minPR = 9999;

        for (int i = 0; i < n; i++)
        {
            if (p[i].at <= time && !visited[i] && p[i].pr < minPR)
            {
                minPR = p[i].pr;
                index = i;
            }
        }

        if (index == -1)
        {
            timeline[tIndex++] = -1;
            time++;
            continue;
        }

        visited[index] = 1;
        p[index].rt = time - p[index].at;
        p[index].wt = p[index].rt;

        for (int b = 0; b < p[index].bt; b++)
        {
            timeline[tIndex++] = p[index].pid;
            time++;
        }

        p[index].tat = p[index].wt + p[index].bt;
        completed++;
    }

    printGanttColored(timeline, tIndex);

    cout << YELLOW << "PID\tWT\tTAT\tRT\n" << RESET;
    for (int i = 0; i < n; i++)
    {
        cout << p[i].pid << "\t" << p[i].wt << "\t" << p[i].tat << "\t" << p[i].rt << "\n";
    }
}

/*
   ===============================
   ROUND ROBIN
   ===============================
*/
void roundRobin(Process p[], int n, int quantum)
{
    int rt[20], time = 0, done = 0;
    int timeline[200], tIndex = 0;

    cout << YELLOW << endl << " ===== Round Robin Scheduling ===== " << endl << RESET;

    for (int i = 0; i < n; i++)
    {
        rt[i] = p[i].bt;
    }

    while (done < n)
    {
        bool progress = false;

        for (int i = 0; i < n; i++)
        {
            if (rt[i] > 0 && p[i].at <= time)
            {
                progress = true;

                if (rt[i] == p[i].bt)
                {
                    p[i].rt = time - p[i].at;
                }

                int run = (rt[i] >= quantum) ? quantum : rt[i];

                for (int t = 0; t < run; t++)
                {
                    timeline[tIndex++] = p[i].pid;
                    time++;
                }

                rt[i] -= run;

                if (rt[i] == 0)
                {
                    done++;
                    p[i].tat = time - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                }
            }
        }

        if (!progress)
        {
            timeline[tIndex++] = -1;
            time++;
        }
    }

    printGanttColored(timeline, tIndex);

    cout << YELLOW << "PID\tWT\tTAT\tRT\n" << RESET;
    for (int i = 0; i < n; i++)
    {
        cout << p[i].pid << "\t" << p[i].wt << "\t" << p[i].tat << "\t" << p[i].rt << "\n";
    }
}


int main()
{
    int n, choice, quantum;
    Process p[20];

    cout << "Enter number of processes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nProcess " << i + 1 << ":\n";
        p[i].pid = i + 1;
        cout << "Arrival Time: ";
        cin >> p[i].at;
        cout << "Burst Time: ";
        cin >> p[i].bt;
        cout << "Priority: ";
        cin >> p[i].pr;
    }

    cout << endl;
    cout << "Choose Scheduling Algorithm: " << endl;
    cout << "1. FCFS" << endl << "2. SJF" << endl << "3. SRTF" << endl << "4. Priority" << endl << "5. Round Robin" << endl;
    cout << "Enter choice (1-5): ";
    cin >> choice;

    if (choice == 5)
    {
        cout << "Enter Quantum for Round-Robin: ";
        cin >> quantum;
    }
    system("cls");

    switch (choice)
    {
    case 1:
    {
        fcfs(p, n);
        break;
    }
    case 2:
    {
        sjf(p, n);
        break;
    }
    case 3:
    {
        srtf(p, n);
        break;
    }
    case 4:
    {
        priority(p, n);
        break;
    }
    case 5:
    {
        roundRobin(p, n, quantum);
        break;
    }
    default:
    {
        cout << "Invalid choice!";
    }
    }

    cout << endl;
    cout << endl;
    cout << endl;
    cout << endl;
    return 0;
}