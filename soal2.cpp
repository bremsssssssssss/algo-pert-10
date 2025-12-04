#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Process {
    string name;
    int arrival, burst, priority;
    int remaining;
    int completion, turnaround, waiting, response;
    bool started = false;
    int waitCounter = 0; 
};

int main() {
    int n;
    cout << "Masukkan jumlah proses: ";
    cin >> n;

    vector<Process> p(n);

    for(int i = 0; i < n; i++){
        cout << "\nMasukkan nama proses: ";
        cin >> p[i].name;
        cout << "Arrival Time: ";
        cin >> p[i].arrival;
        cout << "Burst Time: ";
        cin >> p[i].burst;
        cout << "Priority (lebih kecil = lebih tinggi): ";
        cin >> p[i].priority;

        p[i].remaining = p[i].burst;
        p[i].response = -1;
    }

    int currentTime = 0, completed = 0;
    vector<pair<int,string>> gantt;
    int priorityChanges = 0;
    string lastProcess = "-";

    while(completed < n){
        int idx = -1;
        int bestPriority = 1e9;

        // Pilih proses dengan prioritas tertinggi
        for(int i = 0; i < n; i++){
            if(p[i].arrival <= currentTime && p[i].remaining > 0){
                if(p[i].priority < bestPriority){
                    bestPriority = p[i].priority;
                    idx = i;
                }
            }
        }

        // Aging rule
        for(int i = 0; i < n; i++){
            if(i != idx && p[i].remaining > 0 && p[i].arrival <= currentTime){
                p[i].waitCounter++;
                if(p[i].waitCounter >= 5){
                    p[i].priority--;
                    priorityChanges++;
                    p[i].waitCounter = 0;
                }
            }
        }

        if(idx != -1){
            if(p[idx].response == -1)
                p[idx].response = currentTime - p[idx].arrival;

            p[idx].remaining--;
            p[idx].waitCounter = 0;
            gantt.push_back({currentTime, p[idx].name});
            lastProcess = p[idx].name;

            if(p[idx].remaining == 0){
                p[idx].completion = currentTime + 1;
                completed++;
            }
        } 
        else {
            gantt.push_back({currentTime, "Idle"});
        }

        currentTime++;
    }

    // Perhitungan hasil
    for(int i = 0; i < n; i++){
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }

    // Output tabel
    cout << "\n===== HASIL SIMULASI SCHEDULING =====\n";
    cout << left << setw(10) << "Proses" 
         << setw(10) << "AT" 
         << setw(10) << "BT" 
         << setw(10) << "CT" 
         << setw(10) << "TAT" 
         << setw(10) << "WT" 
         << setw(10) << "RT" 
         << setw(10) << "Final Pri" << endl;

    for(auto &x : p){
        cout << left << setw(10) << x.name
             << setw(10) << x.arrival
             << setw(10) << x.burst
             << setw(10) << x.completion
             << setw(10) << x.turnaround
             << setw(10) << x.waiting
             << setw(10) << x.response
             << setw(10) << x.priority << endl;
    }

    // Gantt Chart
    cout << "\n===== Gantt Chart =====\n";
    for(auto &g : gantt)
        cout << "|" << g.second;
    cout << "|\n0 ";

    for(int i = 1; i <= gantt.size(); i++)
        cout << i << " ";

    cout << "\n\nTotal perubahan prioritas (aging): " << priorityChanges << endl;

    return 0;
}