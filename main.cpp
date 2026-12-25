#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <stack>
#include <string>
#include <vector>
using namespace std;

// Module 1: Vehicle Management
struct Vehicle {
    int id;
    int priority;
    int battery;
    string connector;
    int energy;
    bool reserved;
    int departure;
    int stationId;
    bool completed;
};

// Module 2: Charging Station Management
struct Station {
    int id;
    int speed;
    string connector;
    bool maintenance;
    int vehicleId;
};

void merge(vector<Station>& stations, int low, int mid, int high) {
    vector<Station> temp;
    int i = low, j = mid + 1;
    while (i <= mid && j <= high) {
        if (stations[i].id <= stations[j].id)
            temp.push_back(stations[i++]);
        else
            temp.push_back(stations[j++]);
    }
    while (i <= mid) temp.push_back(stations[i++]);
    while (j <= high) temp.push_back(stations[j++]);
    for (int k = 0; k < (int)temp.size(); k++) stations[low + k] = temp[k];
}
void mergeSort(vector<Station>& stations, int low, int high) {
    if (low >= high) return;
    int mid = low + (high - low) / 2;
    mergeSort(stations, low, mid);
    mergeSort(stations, mid + 1, high);
    merge(stations, low, mid, high);
}
int binarySearch(const vector<Station>& stations, int id) {
    int low = 0, high = (int)stations.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (stations[mid].id == id) return mid;
        if (stations[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}
int findVehicle(const vector<Vehicle>& vehicles, int id) {
    for (int i = 0; i < (int)vehicles.size(); i++)
        if (vehicles[i].id == id) return i;
    return -1;
}
int priorityScore(const Vehicle& v) {
    return v.priority * 1000000 + (v.reserved ? 100000 : 0) + (100 - v.battery) * 100 +
           (23 - v.departure);
}
bool compatible(const Vehicle& v, const Station& s) {
    return !s.maintenance && s.vehicleId == -1 && v.connector == s.connector;
}
int bestStation(const Vehicle& v, const vector<Station>& stations) {
    int best = -1;
    for (int i = 0; i < (int)stations.size(); i++)
        if (compatible(v, stations[i]) &&
            (best == -1 || stations[i].speed > stations[best].speed))
            best = i;
    return best;
}
void assignWaiting(vector<Vehicle>& vehicles, vector<Station>& stations,
                   stack<string>& history) {
    priority_queue<pair<int, int>> waiting;
    for (int i = 0; i < (int)vehicles.size(); i++)
        if (!vehicles[i].completed && vehicles[i].stationId == -1)
            waiting.push({priorityScore(vehicles[i]), -i});
    if (waiting.empty()) {
        cout << "No vehicles waiting for assignment.\n";
        return;
    }
    while (!waiting.empty()) {
        int i = -waiting.top().second;
        waiting.pop();
        int j = bestStation(vehicles[i], stations);
        if (j == -1) {
            cout << "EV" << vehicles[i].id
                 << " is waiting: no free compatible charger.\n";
            continue;
        }
        vehicles[i].stationId = stations[j].id;
        stations[j].vehicleId = vehicles[i].id;
        history.push("EV" + to_string(vehicles[i].id) + " assigned to S" +
                     to_string(stations[j].id));
        double minutes = 60.0 * vehicles[i].energy / stations[j].speed;
        cout << "EV" << vehicles[i].id << " assigned to S" << stations[j].id
             << " | Estimated time: " << fixed << setprecision(1) << minutes
             << " minutes\n";
    }
}
void showVehicles(const vector<Vehicle>& vehicles) {
    cout << "\n--- ALL VEHICLES ---\n";
    for (const Vehicle& v : vehicles) {
        cout << "EV" << v.id << " | Priority: " << v.priority
             << " | Battery: " << v.battery << "%"
             << " | Connector: " << v.connector << " | ";
        if (v.completed)
            cout << "COMPLETED";
        else if (v.stationId == -1)
            cout << "WAITING";
        else
            cout << "CHARGING at S" << v.stationId;
        cout << "\n";
    }
}
void showStations(const vector<Station>& stations) {
    cout << "\n--- CHARGING STATIONS (SORTED BY ID) ---\n";
    for (const Station& s : stations) {
        cout << "S" << s.id << " | " << s.connector << " | " << s.speed << " kW | ";
        if (s.maintenance)
            cout << "UNDER MAINTENANCE";
        else if (s.vehicleId != -1)
            cout << "Charging EV" << s.vehicleId;
        else
            cout << "AVAILABLE";
        cout << "\n";
    }
}
void showWaitingQueue(const vector<Vehicle>& vehicles) {
    priority_queue<pair<int, int>> waiting;
    for (int i = 0; i < (int)vehicles.size(); i++)
        if (!vehicles[i].completed && vehicles[i].stationId == -1)
            waiting.push({priorityScore(vehicles[i]), -i});
    cout << "\n--- WAITING QUEUE (HIGHEST PRIORITY FIRST) ---\n";
    if (waiting.empty()) cout << "No vehicles waiting.\n";
    while (!waiting.empty()) {
        const Vehicle& v = vehicles[-waiting.top().second];
        cout << "EV" << v.id << " | Priority: " << v.priority
             << " | Battery: " << v.battery << "% | " << v.connector << "\n";
        waiting.pop();
    }
}
void addVehicle(vector<Vehicle>& vehicles, vector<Station>& stations,
                stack<string>& history) {
    Vehicle v;
    int reservation;
    cout << "Enter EV ID, priority(0 normal/1 high/2 emergency),\n"
         << "battery(0-100), connector(CCS/Type2), energy(kWh),\n"
         << "reserved(0/1), departure hour(0-23):\n";
    if (!(cin >> v.id >> v.priority >> v.battery >> v.connector >> v.energy >>
          reservation >> v.departure)) {
        if (cin.eof()) return;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input.\n";
        return;
    }
    if (v.id <= 0 || v.priority < 0 || v.priority > 2 || v.battery < 0 ||
        v.battery > 100 || v.energy <= 0 ||
        (v.connector != "CCS" && v.connector != "Type2") ||
        (reservation != 0 && reservation != 1) || v.departure < 0 || v.departure > 23) {
        cout << "Invalid vehicle details. Use CCS or Type2 connector.\n";
        return;
    }
    if (findVehicle(vehicles, v.id) != -1) {
        cout << "Vehicle ID already exists.\n";
        return;
    }
    v.reserved = (reservation == 1);
    v.stationId = -1;
    v.completed = false;
    vehicles.push_back(v);
    cout << "EV" << v.id << " added. Checking charging availability...\n";
    assignWaiting(vehicles, stations, history);
}
void completeCharging(vector<Vehicle>& vehicles, vector<Station>& stations,
                      stack<string>& history) {
    int id;
    cout << "Enter station ID where charging has finished: ";
    if (!(cin >> id)) {
        if (cin.eof()) return;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid station ID.\n";
        return;
    }
    int j = binarySearch(stations, id);
    if (j == -1) {
        cout << "Station not found.\n";
        return;
    }
    if (stations[j].vehicleId == -1) {
        cout << "No vehicle charging at S" << id << ".\n";
        return;
    }
    int evId = stations[j].vehicleId;
    int i = findVehicle(vehicles, evId);
    if (i != -1) {
        vehicles[i].stationId = -1;
        vehicles[i].completed = true;
    }
    stations[j].vehicleId = -1;
    history.push("EV" + to_string(evId) + " completed charging at S" + to_string(id));
    cout << "EV" << evId << " completed charging. S" << id << " is free.\n";
    assignWaiting(vehicles, stations, history);
}
void changeStation(vector<Vehicle>& vehicles, vector<Station>& stations,
                   stack<string>& history, bool fault) {
    int id;
    cout << "Enter station ID: ";
    if (!(cin >> id)) {
        if (cin.eof()) return;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid station ID.\n";
        return;
    }
    int j = binarySearch(stations, id);
    if (j == -1) {
        cout << "Station not found.\n";
        return;
    }
    if (fault) {
        if (stations[j].maintenance) {
            cout << "Station is already under maintenance.\n";
            return;
        }
        int affectedEV = stations[j].vehicleId;
        stations[j].maintenance = true;
        stations[j].vehicleId = -1;
        if (affectedEV != -1) {
            int i = findVehicle(vehicles, affectedEV);
            if (i != -1) vehicles[i].stationId = -1;
        }
        history.push("Station S" + to_string(id) + " reported faulty");
        cout << "S" << id << " is under maintenance. Reassigning...\n";
    } else {
        if (!stations[j].maintenance) {
            cout << "Station is already operational.\n";
            return;
        }
        stations[j].maintenance = false;
        history.push("Station S" + to_string(id) + " repaired");
        cout << "S" << id << " repaired. Rechecking waiting EVs...\n";
    }
    assignWaiting(vehicles, stations, history);
}
void showHistory(stack<string> history) {
    cout << "\n--- EVENT HISTORY (NEWEST FIRST) ---\n";
    if (history.empty()) cout << "No events recorded.\n";
    while (!history.empty()) {
        cout << history.top() << "\n";
        history.pop();
    }
}
void performanceReport(const vector<Vehicle>& vehicles, const vector<Station>& stations) {
    int operational = 0, busy = 0, waiting = 0, completed = 0;
    for (const Station& s : stations) {
        if (!s.maintenance) {
            operational++;
            if (s.vehicleId != -1) busy++;
        }
    }
    for (const Vehicle& v : vehicles) {
        if (v.completed)
            completed++;
        else if (v.stationId == -1)
            waiting++;
    }
    cout << "\n--- PERFORMANCE REPORT ---\n";
    cout << "Total stations: " << stations.size() << "\n";
    cout << "Operational stations: " << operational << "\n";
    cout << "Busy stations: " << busy << "\n";
    cout << "Waiting EVs: " << waiting << "\n";
    cout << "Completed EVs: " << completed << "\n";
    cout << "Operational station utilization: " << fixed << setprecision(1)
         << (operational ? 100.0 * busy / operational : 0.0) << "%\n";
}
int main() {
    vector<Station> stations = {{30, 60, "CCS", false, -1},
                                {10, 22, "Type2", false, -1},
                                {40, 40, "CCS", false, -1},
                                {20, 50, "CCS", false, -1}};
    mergeSort(stations, 0, (int)stations.size() - 1);
    vector<Vehicle> vehicles = {{101, 0, 50, "CCS", 20, false, 20, -1, false},
                                {102, 2, 15, "CCS", 30, false, 12, -1, false},
                                {103, 0, 40, "Type2", 11, true, 18, -1, false}};
    stack<string> history;
    cout << "===== DYNAMIC EV CHARGING SLOT ASSIGNMENT SYSTEM =====\n";
    cout << "Sorting stations using Merge Sort... Done.\n";
    cout << "\nInitial automatic assignment:\n";
    assignWaiting(vehicles, stations, history);
    int choice;
    while (true) {
        cout << "\n========== MAIN MENU ==========\n"
             << "1. Add New Electric Vehicle\n"
             << "2. View All Vehicles\n"
             << "3. View Charging Stations\n"
             << "4. Assign Waiting Vehicles\n"
             << "5. View Waiting Queue\n"
             << "6. Complete Charging Session\n"
             << "7. Report Station Fault\n"
             << "8. Repair Charging Station\n"
             << "9. View Charging History\n"
             << "10. Performance Analysis\n"
             << "11. Exit\n"
             << "Enter choice: ";
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid menu number.\n";
            continue;
        }
        switch (choice) {
            case 1:
                addVehicle(vehicles, stations, history);
                break;
            case 2:
                showVehicles(vehicles);
                break;
            case 3:
                showStations(stations);
                break;
            case 4:
                assignWaiting(vehicles, stations, history);
                break;
            case 5:
                showWaitingQueue(vehicles);
                break;
            case 6:
                completeCharging(vehicles, stations, history);
                break;
            case 7:
                changeStation(vehicles, stations, history, true);
                break;
            case 8:
                changeStation(vehicles, stations, history, false);
                break;
            case 9:
                showHistory(history);
                break;
            case 10:
                performanceReport(vehicles, stations);
                break;
            case 11:
                cout << "Exiting system. Thank you!\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
    return 0;
}
