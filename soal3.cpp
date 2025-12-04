#include <iostream>
#include <queue>
#include <vector>
#include <iomanip>
using namespace std;

struct Process {
    string name;
    int arrival, burst, queueType;
    int remaining;
    int completion, turnaround, waiting, response;
};

int main() {
    int n;
    cout << "Masukkan jumlah proses: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        cout << "\nNama proses: ";
        cin >> p[i].name;
        cout << "Arrival Time: ";
        cin >> p[i].arrival;
        cout << "Burst Time: ";
        cin >> p[i].burst;
        cout << "Queue (1=RR, 2=FCFS): ";
        cin >> p[i].queueType;

        p[i].remaining = p[i].burst;
        p[i].response = -1;
    }

    int currentTime = 0, completed = 0;
    const int quantum = 2;

    queue<int> q1;  // RR
    queue<int> q2;  // FCFS
    vector<pair<int, string>> gantt;  // timestamp + label

    vector<bool> added(n, false);

    while (completed < n) {

        // Masukkan proses yang sudah arrival
        for (int i = 0; i < n; i++) {
            if (!added[i] && p[i].arrival <= currentTime) {
                if (p[i].queueType == 1)
                    q1.push(i);
                else
                    q2.push(i);
                added[i] = true;
            }
        }

        int idx = -1;

        // Eksekusi Queue 1 (RR)
        if (!q1.empty()) {
            idx = q1.front();
            q1.pop();

            int runTime = min(quantum, p[idx].remaining);

            for (int t = 0; t < runTime; t++) {

                if (p[idx].response == -1)
                    p[idx].response = currentTime - p[idx].arrival;

                gantt.push_back({currentTime, p[idx].name + "(Q1)"});
                currentTime--;
                p[idx].remaining--;
                currentTime++;

                // Cek kedatangan proses baru
                for (int i = 0; i < n; i++) {
                    if (!added[i] && p[i].arrival <= currentTime) {
                        if (p[i].queueType == 1) q1.push(i);
                        else q2.push(i);
                        added[i] = true;
                    }
                }

                if (p[idx].remaining == 0) break;
            }

            if (p[idx].remaining > 0)
                q1.push(idx);
            else {
                p[idx].completion = currentTime;
                completed++;
            }
        }

        // Eksekusi Queue 2 (FCFS)
        else if (!q2.empty()) {
            idx = q2.front();
            q2.pop();

            if (p[idx].response == -1)
                p[idx].response = currentTime - p[idx].arrival;

            while (p[idx].remaining > 0) {

                gantt.push_back({currentTime, p[idx].name + "(Q2)"});
                p[idx].remaining--;
                currentTime++;

                // Jika queue 1 tiba-tiba terisi → preempt
                for (int i = 0; i < n; i++) {
                    if (!added[i] && p[i].arrival <= currentTime) {
                        if (p[i].queueType == 1) q1.push(i);
                        else q2.push(i);
                        added[i] = true;
                    }
                }

                if (!q1.empty()) break;
            }

            if (p[idx].remaining == 0) {
                p[idx].completion = currentTime;
                completed++;
            } else
                q2.push(idx);
        }

        else {
            gantt.push_back({currentTime, "Idle"});
            currentTime++;
        }
    }

    // Perhitungan
    for (int i = 0; i < n; i++) {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }

    // Output tabel
    cout << "\n===== HASIL SCHEDULING =====\n";
    cout << left << setw(10) << "Proses"
         << setw(10) << "AT"
         << setw(10) << "BT"
         << setw(10) << "CT"
         << setw(10) << "TAT"
         << setw(10) << "WT"
         << setw(10) << "RT"
         << setw(10) << "Queue" << endl;

    double sumRR_WT=0, sumRR_TAT=0, cntRR=0;
    double sumFCFS_WT=0, sumFCFS_TAT=0, cntFCFS=0;

    for (auto &x : p) {
        cout << left << setw(10) << x.name
             << setw(10) << x.arrival
             << setw(10) << x.burst
             << setw(10) << x.completion
             << setw(10) << x.turnaround
             << setw(10) << x.waiting
             << setw(10) << x.response
             << setw(10) << x.queueType << endl;

        if (x.queueType == 1) {
            sumRR_WT += x.waiting;
            sumRR_TAT += x.turnaround;
            cntRR++;
        } else {
            sumFCFS_WT += x.waiting;
            sumFCFS_TAT += x.turnaround;
            cntFCFS++;
        }
    }

    cout << "/n===== GANTT CHART =====/n";
    for (auto &g : gantt)
        cout << "|" << g.second;
    cout << "|\n";

    cout << gantt[0].first << " ";

    for (size_t i = 0; i < gantt.size(); i++)
        cout << gantt[i].first + 1 << " ";

    cout << "\n\n===== PERBANDINGAN (RR vs FCFS) =====\n";
    cout << "Rata-rata WT Queue 1 (RR): " << (sumRR_WT/cntRR) << endl;
    cout << "Rata-rata WT Queue 2 (FCFS): " << (sumFCFS_WT/cntFCFS) << endl;
    cout << "Rata-rata TAT Queue 1 (RR): " << (sumRR_TAT/cntRR) << endl;
    cout << "Rata-rata TAT Queue 2 (FCFS): " << (sumFCFS_TAT/cntFCFS) << endl;

    return 0;
}