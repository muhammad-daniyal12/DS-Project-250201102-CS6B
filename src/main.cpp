#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include "NetworkEvent.h"
#include "DynamicArray.h"
#include "AVLTree.h"
#include "MaxHeap.h"

using namespace std;

bool loadDataset(const string& path, vector<NetworkEvent>& events) {
    ifstream file(path.c_str());
    if (!file.is_open()) return false;
    string line;
    getline(file, line); // CSV header
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string field;
        NetworkEvent e;
        try {
            getline(ss, field, ','); e.eventID = stoi(field);
            getline(ss, e.sourceIP, ',');
            getline(ss, e.destinationIP, ',');
            getline(ss, field, ','); e.nodeID = stoi(field);
            getline(ss, field, ','); e.packetCount = stoi(field);
            getline(ss, field, ','); e.trafficVolume = stod(field);
            getline(ss, field, ','); e.latency = stod(field);
            getline(ss, field, ','); e.failureCount = stoi(field);
            getline(ss, field, ','); e.severity = stoi(field);
            getline(ss, e.timestamp);
            events.push_back(e);
        } catch (...) {
            cerr << "Skipping malformed CSV row.\n";
        }
    }
    return true;
}

void printEvent(const NetworkEvent& e) {
    cout << "Event ID: " << e.eventID
         << " | Node: " << e.nodeID
         << " | Severity: " << e.severity
         << " | Source: " << e.sourceIP
         << " | Destination: " << e.destinationIP
         << " | Latency: " << e.latency << " ms\n";
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        cout << "Invalid input. Enter an integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    vector<NetworkEvent> events;
    DynamicArray array;
    AVLTree tree;
    MaxHeap heap;
    bool loaded = false;

    cout << "==============================================\n";
    cout << " NetSentinel - Network Event Analytics Engine\n";
    cout << " Dynamic Array | AVL Tree | Binary Max Heap\n";
    cout << "==============================================\n";

    while (true) {
        cout << "\n1. Load dataset into all structures\n"
             << "2. Search event by ID\n"
             << "3. Update event severity\n"
             << "4. Delete resolved event\n"
             << "5. Show highest-priority event (all structures)\n"
             << "6. Show Top-K events (Max Heap)\n"
             << "7. Show structure sizes\n"
             << "0. Exit\n";
        int choice = readInt("Select option: ");

        if (choice == 0) break;
        if (choice == 1) {
            if (loaded) {
                cout << "Dataset is already loaded in this session.\n";
                continue;
            }
            string path;
            cout << "CSV path [data/network_events.csv]: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, path);
            if (path.empty()) path = "data/network_events.csv";
            if (!loadDataset(path, events)) {
                cout << "Could not open dataset: " << path << "\n";
                continue;
            }
            for (size_t i = 0; i < events.size(); ++i) {
                array.insertUnique(events[i]);
                tree.insertUnique(events[i]);
                heap.insertUnique(events[i]);
            }
            loaded = true;
            cout << "Loaded " << events.size() << " records into all three structures.\n";
        } else if (!loaded) {
            cout << "Load the dataset first (option 1).\n";
        } else if (choice == 2) {
            int id = readInt("Event ID: ");
            int index = array.search(id);
            NetworkEvent a, t, h;
            bool inTree = tree.search(id, t);
            bool inHeap = heap.search(id, h);
            if (index < 0) cout << "Dynamic Array: not found\n";
            else cout << "Dynamic Array: found at array index " << index << "\n";
            cout << "AVL Tree: " << (inTree ? "found" : "not found") << "\n";
            if (inTree) printEvent(t);
            cout << "Max Heap: " << (inHeap ? "found" : "not found") << "\n";
            if (inHeap) printEvent(h);
        } else if (choice == 3) {
            int id = readInt("Event ID: ");
            int severity = readInt("New severity (0-10): ");
            bool a = array.updateSeverity(id, severity);
            bool t = tree.updateSeverity(id, severity);
            bool h = heap.updateSeverity(id, severity);
            cout << "Dynamic Array: " << (a ? "updated" : "not updated") << "\n"
                 << "AVL Tree: " << (t ? "updated" : "not updated") << "\n"
                 << "Max Heap: " << (h ? "updated" : "not updated") << "\n";
        } else if (choice == 4) {
            int id = readInt("Resolved event ID: ");
            bool a = array.remove(id), t = tree.remove(id), h = heap.remove(id);
            cout << "Dynamic Array: " << (a ? "deleted" : "not found") << "\n"
                 << "AVL Tree: " << (t ? "deleted" : "not found") << "\n"
                 << "Max Heap: " << (h ? "deleted" : "not found") << "\n";
        } else if (choice == 5) {
            NetworkEvent e;
            cout << "Dynamic Array: ";
            if (array.getHighestPriority(e)) printEvent(e); else cout << "Empty\n";
            cout << "AVL Tree: ";
            if (tree.getHighestPriority(e)) printEvent(e); else cout << "Empty\n";
            cout << "Max Heap: ";
            if (heap.getHighestPriority(e)) printEvent(e); else cout << "Empty\n";
        } else if (choice == 6) {
            int k = readInt("How many top events? ");
            heap.getTopK(k);
        } else if (choice == 7) {
            cout << "Dynamic Array records: " << array.getSize() << "\n"
                 << "AVL Tree records: " << tree.getSize() << "\n"
                 << "Max Heap records: " << heap.getSize() << "\n";
        } else {
            cout << "Unknown option.\n";
        }
    }
    cout << "NetSentinel closed.\n";
    return 0;
}
