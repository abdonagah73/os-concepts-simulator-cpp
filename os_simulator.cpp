#include <iostream>
#include <iomanip>
#include <algorithm>
#include <string>
using namespace std;

const int MAX_PROCESSES = 100;
const int MAX_SEGMENTS = 10000;
const int MAX_MEMORY_ITEMS = 100;
const int MAX_RESOURCES = 100;
const int MAX_QUEUE = 100000;

struct Process {
    int id, at, bt, priority;
};

struct Segment {
    int pid, start, end;
};

Process processes[MAX_PROCESSES];
int processCount = 0;

Segment gantt[MAX_SEGMENTS];
int ganttCount = 0;

string currentAlgorithm = "FCFS";

int memoryBlocks[MAX_MEMORY_ITEMS];
int memoryRequests[MAX_MEMORY_ITEMS];
int blockCount = 0;
int requestCount = 0;

// Adds a segment to the Gantt chart. Adjacent segments of the same
// process are combined to keep the chart readable.
void addSegment(int pid, int start, int finish) {
    if (start >= finish) return;

    if (ganttCount > 0 &&
        gantt[ganttCount - 1].pid == pid &&
        gantt[ganttCount - 1].end == start) {
        gantt[ganttCount - 1].end = finish;
        return;
    }

    if (ganttCount < MAX_SEGMENTS) {
        gantt[ganttCount].pid = pid;
        gantt[ganttCount].start = start;
        gantt[ganttCount].end = finish;
        ganttCount++;
    } else {
        cout << "Gantt chart is full.\n";
    }
}

void printGantt() {
    cout << "\n========== GANTT CHART ==========\n";

    if (ganttCount == 0) {
        cout << "No execution segments.\n";
        return;
    }

    cout << "Gantt Chart - " << currentAlgorithm << "\n\n";

    int widths[MAX_SEGMENTS];
    int totalWidth = 0;

    for (int i = 0; i < ganttCount; i++) {
        string label = (gantt[i].pid == -1)
                     ? "IDLE" : "P" + to_string(gantt[i].pid);

        int durationWidth = (gantt[i].end - gantt[i].start) * 4;
        int width = max(durationWidth, (int)label.size() + 2);
        width = max(width, (int)to_string(gantt[i].end).size());

        widths[i] = width;
        totalWidth += width + 1;
    }

    for (int i = 0; i < ganttCount; i++) {
        cout << "+";
        cout << string(widths[i], '-');
    }
    cout << "+\n";

    for (int i = 0; i < ganttCount; i++) {
        string label = (gantt[i].pid == -1)
                     ? "IDLE" : "P" + to_string(gantt[i].pid);

        int spaces = widths[i] - (int)label.size();
        cout << "|"
             << string(spaces / 2, ' ')
             << label
             << string(spaces - spaces / 2, ' ');
    }
    cout << "|\n";

    for (int i = 0; i < ganttCount; i++) {
        cout << "+";
        cout << string(widths[i], '-');
    }
    cout << "+\n";

    string timeLine(totalWidth + (int)to_string(gantt[ganttCount - 1].end).size(), ' ');
    int position = 0;

    auto putTime = [&](int pos, int value) {
        string valueText = to_string(value);
        for (int j = 0; j < (int)valueText.size() &&
                        pos + j < (int)timeLine.size(); j++) {
            timeLine[pos + j] = valueText[j];
        }
    };

    putTime(0, gantt[0].start);

    for (int i = 0; i < ganttCount; i++) {
        position += widths[i] + 1;
        putTime(position, gantt[i].end);
    }

    cout << timeLine << "\n";
}

void printSchedulingResults(const string& algorithm) {
    currentAlgorithm = algorithm;

    int completion[MAX_PROCESSES] = {0};

    for (int i = 0; i < ganttCount; i++) {
        int pid = gantt[i].pid;
        if (pid != -1 && pid >= 1 && pid <= processCount) {
            completion[pid - 1] = gantt[i].end;
        }
    }

    double totalWT = 0, totalTAT = 0;

    cout << "\n========== " << algorithm << " RESULTS ==========\n";
    cout << left << setw(10) << "Process"
         << setw(8) << "AT"
         << setw(8) << "BT"
         << setw(8) << "CT"
         << setw(8) << "WT"
         << setw(8) << "TAT" << "\n";

    for (int i = 0; i < processCount; i++) {
        int ct = completion[processes[i].id - 1];
        int tat = ct - processes[i].at;
        int wt = tat - processes[i].bt;

        totalWT += wt;
        totalTAT += tat;

        cout << left << setw(10) << ("P" + to_string(processes[i].id))
             << setw(8) << processes[i].at
             << setw(8) << processes[i].bt
             << setw(8) << ct
             << setw(8) << wt
             << setw(8) << tat << "\n";
    }

    cout << fixed << setprecision(2);
    if (processCount > 0) {
        cout << "\nAverage Waiting Time = "
             << totalWT / processCount << "\n";
        cout << "Average Turnaround Time = "
             << totalTAT / processCount << "\n";
    }

    printGantt();
}

// mode: 0 = FCFS, 1 = SJF, 2 = Priority
void runNonPreemptive(bool done[], int time, int completed, int mode) {
    while (completed < processCount) {
        int chosen = -1;

        for (int i = 0; i < processCount; i++) {
            if (done[i] || processes[i].at > time) continue;

            if (chosen == -1) {
                chosen = i;
            } else if (mode == 0) {
                if (processes[i].at < processes[chosen].at)
                    chosen = i;
            } else if (mode == 1) {
                if (processes[i].bt < processes[chosen].bt)
                    chosen = i;
            } else {
                if (processes[i].priority < processes[chosen].priority)
                    chosen = i;
            }
        }

        if (chosen == -1) {
            int nextArrival = 1000000000;
            for (int i = 0; i < processCount; i++) {
                if (!done[i])
                    nextArrival = min(nextArrival, processes[i].at);
            }

            addSegment(-1, time, nextArrival);
            time = nextArrival;
            continue;
        }

        int finish = time + processes[chosen].bt;
        addSegment(processes[chosen].id, time, finish);
        done[chosen] = true;
        completed++;
        time = finish;
    }
}

void FCFS() {
    ganttCount = 0;
    bool done[MAX_PROCESSES] = {false};
    runNonPreemptive(done, 0, 0, 0);
    printSchedulingResults("FCFS");
}

void SJF() {
    ganttCount = 0;
    bool done[MAX_PROCESSES] = {false};
    runNonPreemptive(done, 0, 0, 1);
    printSchedulingResults("SJF");
}

void PriorityNonPreemptive() {
    ganttCount = 0;
    bool done[MAX_PROCESSES] = {false};
    runNonPreemptive(done, 0, 0, 2);
    printSchedulingResults("Priority Non-Preemptive");
}

void runPreemptive(int remaining[], bool done[],
                   int time, int completed, bool priorityMode) {
    while (completed < processCount) {
        int chosen = -1;

        for (int i = 0; i < processCount; i++) {
            if (done[i] || processes[i].at > time) continue;

            if (chosen == -1) {
                chosen = i;
            } else if (priorityMode) {
                if (processes[i].priority < processes[chosen].priority)
                    chosen = i;
            } else {
                if (remaining[i] < remaining[chosen])
                    chosen = i;
            }
        }

        if (chosen == -1) {
            int nextArrival = 1000000000;
            for (int i = 0; i < processCount; i++) {
                if (!done[i])
                    nextArrival = min(nextArrival, processes[i].at);
            }

            addSegment(-1, time, nextArrival);
            time = nextArrival;
            continue;
        }

        addSegment(processes[chosen].id, time, time + 1);
        remaining[chosen]--;

        if (remaining[chosen] == 0) {
            done[chosen] = true;
            completed++;
        }

        time++;
    }
}

void SRTF() {
    ganttCount = 0;
    int remaining[MAX_PROCESSES];
    bool done[MAX_PROCESSES] = {false};

    for (int i = 0; i < processCount; i++)
        remaining[i] = processes[i].bt;

    runPreemptive(remaining, done, 0, 0, false);
    printSchedulingResults("SRTF");
}

void PriorityPreemptive() {
    ganttCount = 0;
    int remaining[MAX_PROCESSES];
    bool done[MAX_PROCESSES] = {false};

    for (int i = 0; i < processCount; i++)
        remaining[i] = processes[i].bt;

    runPreemptive(remaining, done, 0, 0, true);
    printSchedulingResults("Priority Preemptive");
}

void addArrivalsToQueue(int ready[], int& rear,
                        bool added[], int time) {
    for (int i = 0; i < processCount; i++) {
        if (!added[i] && processes[i].at <= time) {
            if (rear < MAX_QUEUE) {
                ready[rear++] = i;
                added[i] = true;
            }
        }
    }
}

void runRoundRobin(int ready[], int& front, int& rear,
                   int remaining[], bool added[],
                   int time, int completed, int quantum) {
    while (completed < processCount) {
        if (front == rear) {
            int nextArrival = 1000000000;
            for (int i = 0; i < processCount; i++) {
                if (!added[i])
                    nextArrival = min(nextArrival, processes[i].at);
            }

            addSegment(-1, time, nextArrival);
            time = nextArrival;
            addArrivalsToQueue(ready, rear, added, time);
            continue;
        }

        int i = ready[front++];
        int runTime = min(quantum, remaining[i]);

        addSegment(processes[i].id, time, time + runTime);
        remaining[i] -= runTime;

        int newTime = time + runTime;
        addArrivalsToQueue(ready, rear, added, newTime);

        if (remaining[i] > 0 && rear < MAX_QUEUE)
            ready[rear++] = i;

        if (remaining[i] == 0)
            completed++;

        time = newTime;
    }
}

void RoundRobin() {
    int quantum;
    cout << "Enter Time Quantum: ";
    cin >> quantum;

    if (quantum <= 0) {
        cout << "Time Quantum must be greater than zero.\n";
        return;
    }

    ganttCount = 0;

    int ready[MAX_QUEUE];
    int front = 0, rear = 0;
    int remaining[MAX_PROCESSES];
    bool added[MAX_PROCESSES] = {false};

    for (int i = 0; i < processCount; i++)
        remaining[i] = processes[i].bt;

    addArrivalsToQueue(ready, rear, added, 0);
    runRoundRobin(ready, front, rear, remaining, added, 0, 0, quantum);

    printSchedulingResults("Round Robin");
}

void displayProcesses() {
    cout << "\n========== PROCESS TABLE ==========\n";

    if (processCount == 0) {
        cout << "No processes found.\n";
        return;
    }

    cout << left << setw(10) << "Process"
         << setw(15) << "Arrival Time"
         << setw(15) << "Burst Time"
         << setw(10) << "Priority" << "\n";

    cout << "--------------------------------------------------\n";

    for (int i = 0; i < processCount; i++) {
        cout << left << setw(10) << ("P" + to_string(processes[i].id))
             << setw(15) << processes[i].at
             << setw(15) << processes[i].bt
             << setw(10) << processes[i].priority << "\n";
    }
    cout << "--------------------------------------------------\n";
}

void addProcesses() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    if (n <= 0 || n > MAX_PROCESSES) {
        cout << "Enter a number between 1 and "
             << MAX_PROCESSES << ".\n";
        return;
    }

    processCount = 0;

    for (int i = 0; i < n; i++) {
        Process x;
        x.id = i + 1;

        cout << "\nProcess P" << x.id << "\n";
        cout << "Arrival Time: ";
        cin >> x.at;
        cout << "Burst Time: ";
        cin >> x.bt;
        cout << "Priority (smaller number = higher priority): ";
        cin >> x.priority;

        if (x.at < 0 || x.bt <= 0 || x.priority < 0) {
            cout << "Invalid input. Enter this process again.\n";
            i--;
            continue;
        }

        processes[processCount] = x;
        processCount++;
    }

    cout << "\nProcesses added successfully.\n";
    displayProcesses();
}

void deleteProcess() {
    int id;
    cout << "Enter Process ID to delete (example: 2 for P2): ";
    cin >> id;

    int position = -1;
    for (int i = 0; i < processCount; i++) {
        if (processes[i].id == id) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        cout << "Process not found.\n";
        return;
    }

    for (int i = position; i < processCount - 1; i++)
        processes[i] = processes[i + 1];

    processCount--;

    for (int i = 0; i < processCount; i++)
        processes[i].id = i + 1;

    cout << "Process deleted successfully.\n";
    displayProcesses();
}

void enterMemoryData() {
    int blocks, requests;

    cout << "Enter number of memory blocks: ";
    cin >> blocks;

    if (blocks <= 0 || blocks > MAX_MEMORY_ITEMS) {
        cout << "Invalid number of blocks. Maximum is "
             << MAX_MEMORY_ITEMS << ".\n";
        return;
    }

    blockCount = blocks;

    for (int i = 0; i < blockCount; i++) {
        cout << "Size of Block " << i + 1 << ": ";
        cin >> memoryBlocks[i];

        if (memoryBlocks[i] <= 0) {
            cout << "Block size must be positive. Try again.\n";
            i--;
        }
    }

    cout << "Enter number of process requests: ";
    cin >> requests;

    if (requests <= 0 || requests > MAX_MEMORY_ITEMS) {
        cout << "Invalid number of requests. Maximum is "
             << MAX_MEMORY_ITEMS << ".\n";
        blockCount = 0;
        return;
    }

    requestCount = requests;

    for (int i = 0; i < requestCount; i++) {
        cout << "Memory needed by request " << i + 1 << ": ";
        cin >> memoryRequests[i];

        if (memoryRequests[i] <= 0) {
            cout << "Request size must be positive. Try again.\n";
            i--;
        }
    }

    cout << "\nMemory data saved successfully.\n";
}

void runMemoryAllocation(int method) {
    if (blockCount == 0 || requestCount == 0) {
        cout << "Enter memory blocks and requests first.\n";
        return;
    }

    int remaining[MAX_MEMORY_ITEMS];
    int allocation[MAX_MEMORY_ITEMS];

    for (int i = 0; i < blockCount; i++)
        remaining[i] = memoryBlocks[i];

    for (int i = 0; i < requestCount; i++)
        allocation[i] = -1;

    for (int i = 0; i < requestCount; i++) {
        int chosen = -1;

        for (int j = 0; j < blockCount; j++) {
            if (remaining[j] < memoryRequests[i]) continue;

            if (chosen == -1) {
                chosen = j;
                if (method == 0)
                    break;
            } else if (method == 1) {
                if (remaining[j] < remaining[chosen])
                    chosen = j;
            } else {
                if (remaining[j] > remaining[chosen])
                    chosen = j;
            }
        }

        if (chosen != -1) {
            allocation[i] = chosen;
            remaining[chosen] -= memoryRequests[i];
        }
    }

    string title = (method == 0) ? "FIRST FIT" :
                   (method == 1) ? "BEST FIT" : "WORST FIT";

    cout << "\n========== " << title << " ==========\n";
    cout << left << setw(12) << "Request"
         << setw(18) << "Memory Needed"
         << setw(18) << "Allocated Block"
         << "Status\n";

    for (int i = 0; i < requestCount; i++) {
        cout << left << setw(12) << ("R" + to_string(i + 1))
             << setw(18) << memoryRequests[i];

        if (allocation[i] == -1) {
            cout << setw(18) << "Not allocated"
                 << "Not enough space\n";
        } else {
            cout << setw(18) << ("Block " + to_string(allocation[i] + 1))
                 << "Allocated\n";
        }
    }

    cout << "\nRemaining space in each block:\n";
    for (int i = 0; i < blockCount; i++) {
        cout << "Block " << i + 1 << ": "
             << remaining[i] << "\n";
    }
}

void memoryMenu() {
    int choice;

    cout << "\n========== MEMORY ALLOCATION ==========\n";
    cout << "1. Enter Memory Blocks and Requests\n";
    cout << "2. First Fit\n";
    cout << "3. Best Fit\n";
    cout << "4. Worst Fit\n";
    cout << "5. Back to Main Menu\n";
    cout << "Enter choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            enterMemoryData();
            break;
        case 2:
            runMemoryAllocation(0);
            break;
        case 3:
            runMemoryAllocation(1);
            break;
        case 4:
            runMemoryAllocation(2);
            break;
        case 5:
            return;
        default:
            cout << "Invalid choice.\n";
    }

    memoryMenu();
}

void bankerAlgorithm() {
    int n, m;

    cout << "\n========== BANKER'S ALGORITHM ==========\n";
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter number of resource types: ";
    cin >> m;

    if (n <= 0 || m <= 0 || n > MAX_PROCESSES || m > MAX_RESOURCES) {
        cout << "Invalid dimensions. Maximum is "
             << MAX_PROCESSES << " processes and "
             << MAX_RESOURCES << " resource types.\n";
        return;
    }

    int allocation[MAX_PROCESSES][MAX_RESOURCES] = {};
    int maximum[MAX_PROCESSES][MAX_RESOURCES] = {};
    int need[MAX_PROCESSES][MAX_RESOURCES] = {};
    int available[MAX_RESOURCES] = {};

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> allocation[i][j];
            if (allocation[i][j] < 0) {
                cout << "Values cannot be negative.\n";
                return;
            }
        }
    }

    cout << "\nEnter Maximum Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> maximum[i][j];

            if (maximum[i][j] < allocation[i][j]) {
                cout << "Maximum cannot be less than Allocation.\n";
                return;
            }

            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    cout << "\nEnter Available Resources: ";
    for (int j = 0; j < m; j++) {
        cin >> available[j];
        if (available[j] < 0) {
            cout << "Available values cannot be negative.\n";
            return;
        }
    }

    cout << "\nNeed Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++)
            cout << need[i][j] << " ";
        cout << "\n";
    }

    int work[MAX_RESOURCES];
    bool finish[MAX_PROCESSES] = {false};
    int safeSequence[MAX_PROCESSES];
    int safeCount = 0;

    for (int j = 0; j < m; j++)
        work[j] = available[j];

    bool progress = true;

    while (safeCount < n && progress) {
        progress = false;

        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;

            bool canFinish = true;

            for (int j = 0; j < m; j++) {
                if (need[i][j] > work[j]) {
                    canFinish = false;
                    break;
                }
            }

            if (canFinish) {
                for (int j = 0; j < m; j++)
                    work[j] += allocation[i][j];

                finish[i] = true;
                safeSequence[safeCount] = i;
                safeCount++;
                progress = true;
            }
        }
    }

    if (safeCount == n) {
        cout << "\nSystem is in a SAFE STATE.\n";
        cout << "Safe Sequence: ";

        for (int i = 0; i < safeCount; i++) {
            cout << "P" << safeSequence[i];
            if (i != safeCount - 1) cout << " -> ";
        }
        cout << "\n";
    } else {
        cout << "\nSystem is NOT in a safe state.\n";
        cout << "No complete safe sequence was found.\n";
    }
}

void menu() {
    int choice;

    while (true) {
        cout << "\n\n============================================\n";
        cout << "          CPU SCHEDULING SIMULATOR\n";
        cout << "============================================\n";

        displayProcesses();

        cout << "\n--------------- CPU SCHEDULING -------------\n";
        cout << "1. Add Processes\n";
        cout << "2. Display Processes\n";
        cout << "3. Delete Process\n";
        cout << "4. FCFS\n";
        cout << "5. SJF\n";
        cout << "6. SRTF\n";
        cout << "7. Priority Non-Preemptive\n";
        cout << "8. Priority Preemptive\n";
        cout << "9. Round Robin\n";

        cout << "10. Memory Allocation\n";
        cout << "11. Banker's Algorithm\n";

        cout << "\n12. Exit\n";
        cout << "============================================\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addProcesses();
                break;
            case 2:
                displayProcesses();
                break;
            case 3:
                if (processCount == 0)
                    cout << "No processes to delete.\n";
                else
                    deleteProcess();
                break;
            case 4:
                if (processCount == 0) cout << "Add processes first.\n";
                else FCFS();
                break;
            case 5:
                if (processCount == 0) cout << "Add processes first.\n";
                else SJF();
                break;
            case 6:
                if (processCount == 0) cout << "Add processes first.\n";
                else SRTF();
                break;
            case 7:
                if (processCount == 0) cout << "Add processes first.\n";
                else PriorityNonPreemptive();
                break;
            case 8:
                if (processCount == 0) cout << "Add processes first.\n";
                else PriorityPreemptive();
                break;
            case 9:
                if (processCount == 0) cout << "Add processes first.\n";
                else RoundRobin();
                break;
            case 10:
                memoryMenu();
                break;
            case 11:
                bankerAlgorithm();
                break;
            case 12:
                cout << "Program closed.\n";
                return;
            default:
                cout << "Invalid choice.\n";
        }
    }
}

int main() {
    menu();
    return 0;
}
