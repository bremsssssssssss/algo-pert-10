#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Process {
    string name;
    int arrival, burst;
    int remaining;
    int completion, turnaround, waiting, response;
    bool started = false;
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
        p[i].remaining = p[i].burst;
        p[i].response = -1;
    }

    int currentTime = 0, completed = 0;
    vector<pair<int,string>> gantt;
    int preemptions = 0;
    string lastProcess = "-";

    while(completed < n) {
        int idx = -1;
        int mn = 1e9;

        for(int i = 0; i < n; i++){
            if(p[i].arrival <= currentTime && p[i].remaining > 0){
                if(p[i].remaining < mn){
                    mn = p[i].remaining;
                    idx = i;
                }
            }
        }

        if(idx != -1){
            // response time dihitung saat pertama kali dijalankan
            if(p[idx].response == -1) 
                p[idx].response = currentTime - p[idx].arrival;

            // Hitung preemption
            if(lastProcess != p[idx].name && lastProcess != "-") 
                preemptions++;

            gantt.push_back({currentTime, p[idx].name});
            lastProcess = p[idx].name;

            p[idx].remaining--;
            currentTime++;

            if(p[idx].remaining == 0){
                p[idx].completion = currentTime;
                completed++;
            }

        } else {
            gantt.push_back({currentTime, "Idle"});
            currentTime++;
        }
    }

    // Hitung nilai tabel
    for(int i = 0; i < n; i++){
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }

    // Output Tabel
    cout << "\n\n===== Hasil Perhitungan SRTF =====\n";
    cout << left << setw(10) << "Proses" << setw(10) << "AT" << setw(10) << "BT" 
         << setw(10) << "CT" << setw(10) << "TAT" << setw(10) << "WT" << setw(10) << "RT" << endl;

    for(auto &x : p){
        cout << left << setw(10) << x.name
             << setw(10) << x.arrival
             << setw(10) << x.burst
             << setw(10) << x.completion
             << setw(10) << x.turnaround
             << setw(10) << x.waiting
             << setw(10) << x.response << endl;
    }

    // Gantt Chart
    cout << "\n===== Gantt Chart =====\n";
    for(auto &g : gantt)
        cout << "|" << g.second << " ";
    cout << "|\n0 ";

    for(int i = 1; i <= gantt.size(); i++)
        cout << i << " ";
    
    // Preemption count
    cout << "\n\nJumlah Preemption: " << preemptions << endl;

    return 0;
}