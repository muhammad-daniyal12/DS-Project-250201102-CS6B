#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "../src/NetworkEvent.h"
#include "../src/DynamicArray.h"
#include "../src/AVLTree.h"
#include "../src/MaxHeap.h"
using namespace std;

bool loadEvents(vector<NetworkEvent>& events) {
    ifstream file("data/network_events.csv");
    if (!file) return false;
    string line, field;
    getline(file, line);
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line); NetworkEvent e;
        try {
            getline(ss, field, ','); e.eventID=stoi(field);
            getline(ss,e.sourceIP,','); getline(ss,e.destinationIP,',');
            getline(ss,field,','); e.nodeID=stoi(field);
            getline(ss,field,','); e.packetCount=stoi(field);
            getline(ss,field,','); e.trafficVolume=stod(field);
            getline(ss,field,','); e.latency=stod(field);
            getline(ss,field,','); e.failureCount=stoi(field);
            getline(ss,field,','); e.severity=stoi(field);
            getline(ss,e.timestamp); events.push_back(e);
        } catch (...) { cerr << "Malformed row skipped.\n"; }
    }
    return true;
}

bool searchById(DynamicArray& ds, int id, NetworkEvent&) {
    return ds.search(id) != -1;
}

bool searchById(AVLTree& ds, int id, NetworkEvent& result) {
    return ds.search(id, result);
}

bool searchById(MaxHeap& ds, int id, NetworkEvent& result) {
    return ds.search(id, result);
}

template <typename Structure>
void runWorkload(const char* name, Structure& ds, const vector<NetworkEvent>& events) {
    const int total = 10000;
    int searches=0, updates=0, deletions=0, insertions=0, priorities=0;
    NetworkEvent result;
    for (int i=0; i<total; ++i) {
        int id = (i * 7919) % 90000 + 1; // stable IDs from the original dataset
        switch (i % 5) {
            case 0: {
                // Search
                bool found = searchById(ds, id, result);
                (void)found; ++searches; break;
            }
            case 1: ds.updateSeverity(id, (i % 11)); ++updates; break;
            case 2: ds.remove(id); ++deletions; break;
            case 3: {
                NetworkEvent e = events[(i * 3571) % events.size()];
                e.eventID = 100001 + i; // unique synthetic event ID
                ds.insertUnique(e); ++insertions; break;
            }
            case 4: ds.getHighestPriority(result); ++priorities; break;
        }
    }
    cout << name << ": operations=" << total
         << ", searches=" << searches << ", updates=" << updates
         << ", deletions=" << deletions << ", insertions=" << insertions
         << ", priority_queries=" << priorities << "\n";
}

int main() {
    vector<NetworkEvent> events;
    if (!loadEvents(events)) {
        cerr << "Cannot open data/network_events.csv. Run from project root.\n";
        return 1;
    }
    if (events.size() < 50000) {
        cerr << "Dataset has fewer than 50,000 records.\n";
        return 1;
    }
    DynamicArray array; AVLTree tree; MaxHeap heap;
    for (size_t i=0; i<events.size(); ++i) {
        array.insertUnique(events[i]);
        tree.insertUnique(events[i]);
        heap.insertUnique(events[i]);
    }
    cout << "Loaded " << events.size() << " records into each structure.\n";
    cout << "Running the same 10,000-operation sequence per structure...\n";
    runWorkload("DynamicArray", array, events);
    runWorkload("AVLTree", tree, events);
    runWorkload("MaxHeap", heap, events);
    cout << "Stress workload completed. This run reports operation counts, not timing or RAM.\n";
    return 0;
}
