
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <cstdlib>

#include <windows.h>

#include "../src/NetworkEvent.h"
#include "../src/DynamicArray.h"
#include "../src/AVLTree.h"
#include "../src/MaxHeap.h"

using namespace std;

const int REPETITIONS = 5;
const int OPERATIONS = 1000;
const int PRIORITY_OPERATIONS = 100;

volatile long long benchmarkSink = 0;

LARGE_INTEGER timerFrequency;

struct Results {
    double insertion;
    double search;
    double update;
    double deletion;
    double priority;
    int rotations;
    long long comparisons;
    long long swaps;
};

// High-resolution Windows timer

double getTimeMicroseconds() {
    LARGE_INTEGER counter;

    if (!QueryPerformanceCounter(&counter)) {
        cout << "ERROR: High-resolution timer failed.\n";
        exit(1);
    }

    return (double)counter.QuadPart * 1000000.0 /
           (double)timerFrequency.QuadPart;
}

// Load CSV dataset

vector<NetworkEvent> loadEvents() {
    vector<NetworkEvent> events;
    ifstream file("data/network_events.csv");

    if (!file.is_open()) {
        cout << "ERROR: Dataset not found.\n";
        return events;
    }

    string line;
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string field;
        NetworkEvent e;

        getline(ss, field, ',');
        e.eventID = stoi(field);

        getline(ss, e.sourceIP, ',');
        getline(ss, e.destinationIP, ',');

        getline(ss, field, ',');
        e.nodeID = stoi(field);

        getline(ss, field, ',');
        e.packetCount = stoi(field);

        getline(ss, field, ',');
        e.trafficVolume = stod(field);

        getline(ss, field, ',');
        e.latency = stod(field);

        getline(ss, field, ',');
        e.failureCount = stoi(field);

        getline(ss, field, ',');
        e.severity = stoi(field);

        getline(ss, e.timestamp);

        events.push_back(e);
    }

    return events;
}

int queryID(int i, int n) {
    return (i * 7919) % n + 1;
}

int newSeverity(int i) {
    return (i % 10) + 1;
}

// Search interfaces

bool searchEvent(DynamicArray& s, int id,
                 volatile long long& sum) {
    int index = s.search(id);

    if (index == -1)
        return false;

    sum += index;
    return true;
}

bool searchEvent(AVLTree& s, int id,
                 volatile long long& sum) {
    NetworkEvent e;

    if (!s.search(id, e))
        return false;

    sum += e.eventID;
    return true;
}

bool searchEvent(MaxHeap& s, int id,
                 volatile long long& sum) {
    NetworkEvent e;

    if (!s.search(id, e))
        return false;

    sum += e.eventID;
    return true;
}

// Update operations

bool updateEvent(DynamicArray& s, int id, int severity) {
    return s.updateSeverity(id, severity);
}

bool updateEvent(AVLTree& s, int id, int severity) {
    return s.updateSeverity(id, severity);
}

bool updateEvent(MaxHeap& s, int id, int severity) {
    return s.updateSeverity(id, severity);
}

// Delete operations

bool deleteEvent(DynamicArray& s, int id) {
    return s.remove(id);
}

bool deleteEvent(AVLTree& s, int id) {
    return s.remove(id);
}

bool deleteEvent(MaxHeap& s, int id) {
    return s.remove(id);
}

// Verification

bool verifyUpdated(DynamicArray& s, int id, int severity) {
    return s.search(id) != -1;
}

bool verifyUpdated(AVLTree& s, int id, int severity) {
    NetworkEvent e;
    return s.search(id, e) && e.severity == severity;
}

bool verifyUpdated(MaxHeap& s, int id, int severity) {
    NetworkEvent e;
    return s.search(id, e) && e.severity == severity;
}

bool verifyDeleted(DynamicArray& s, int id) {
    return s.search(id) == -1;
}

bool verifyDeleted(AVLTree& s, int id) {
    NetworkEvent e;
    return !s.search(id, e);
}

bool verifyDeleted(MaxHeap& s, int id) {
    NetworkEvent e;
    return !s.search(id, e);
}

// Priority retrieval

__attribute__((noinline))
bool priorityEvent(DynamicArray& s,
                   volatile long long& sum) {
    NetworkEvent e;

    if (!s.getHighestPriority(e))
        return false;

    sum += e.eventID;
    return true;
}

__attribute__((noinline))
bool priorityEvent(AVLTree& s,
                   volatile long long& sum) {
    NetworkEvent e;

    if (!s.getHighestPriority(e))
        return false;

    sum += e.eventID;
    return true;
}

__attribute__((noinline))
bool priorityEvent(MaxHeap& s,
                   volatile long long& sum) {
    NetworkEvent e;

    if (!s.getHighestPriority(e))
        return false;

    sum += e.eventID;
    return true;
}

// Structure statistics

int getRotations(DynamicArray& s) {
    return 0;
}

int getRotations(AVLTree& s) {
    return s.getRotationCount();
}

int getRotations(MaxHeap& s) {
    return 0;
}

long long getComparisons(DynamicArray& s) {
    return 0;
}

long long getComparisons(AVLTree& s) {
    return 0;
}

long long getComparisons(MaxHeap& s) {
    return s.getComparisons();
}

long long getSwaps(DynamicArray& s) {
    return 0;
}

long long getSwaps(AVLTree& s) {
    return 0;
}

long long getSwaps(MaxHeap& s) {
    return s.getSwaps();
}

// Build a fresh structure

template <class T>
void buildStructure(T& structure,
                    const vector<NetworkEvent>& events,
                    int n) {
    for (int i = 0; i < n; i++) {
        structure.insertUnique(events[i]);
    }
}

// Benchmark one structure

template <class T>
Results benchmarkStructure(const vector<NetworkEvent>& events,
                           int n) {
    Results r = {};

    // INSERTION

    for (int run = 0; run < REPETITIONS; run++) {
        T structure;

        double start = getTimeMicroseconds();

        buildStructure(structure, events, n);

        double stop = getTimeMicroseconds();

        r.insertion += stop - start;

        volatile long long check = 0;

        if (!searchEvent(structure, 1, check) ||
            !searchEvent(structure, n, check)) {
            cout << "Insertion verification failed.\n";
            exit(1);
        }

        r.rotations = getRotations(structure);
        r.comparisons = getComparisons(structure);
        r.swaps = getSwaps(structure);
    }

    // SEARCH

    for (int run = 0; run < REPETITIONS; run++) {
        T structure;
        buildStructure(structure, events, n);

        volatile long long sum = 0;
        int found = 0;

        double start = getTimeMicroseconds();

        for (int i = 0; i < OPERATIONS; i++) {
            if (searchEvent(structure, queryID(i, n), sum))
                found++;
        }

        double stop = getTimeMicroseconds();

        r.search += stop - start;

        if (found != OPERATIONS) {
            cout << "Search verification failed.\n";
            exit(1);
        }

        benchmarkSink = benchmarkSink + sum;
    }

    // UPDATE

    for (int run = 0; run < REPETITIONS; run++) {
        T structure;
        buildStructure(structure, events, n);

        int updated = 0;

        double start = getTimeMicroseconds();

        for (int i = 0; i < OPERATIONS; i++) {
            if (updateEvent(structure, queryID(i, n),
                            newSeverity(i)))
                updated++;
        }

        double stop = getTimeMicroseconds();

        r.update += stop - start;

        if (updated != OPERATIONS) {
            cout << "Update operation failed.\n";
            exit(1);
        }

        for (int i = 0; i < OPERATIONS; i++) {
            if (!verifyUpdated(structure, queryID(i, n),
                               newSeverity(i))) {
                cout << "Update verification failed.\n";
                exit(1);
            }
        }

        benchmarkSink = benchmarkSink + updated;
    }

    // DELETION

    for (int run = 0; run < REPETITIONS; run++) {
        T structure;
        buildStructure(structure, events, n);

        int deleted = 0;

        double start = getTimeMicroseconds();

        for (int i = 0; i < OPERATIONS; i++) {
            if (deleteEvent(structure, queryID(i, n)))
                deleted++;
        }

        double stop = getTimeMicroseconds();

        r.deletion += stop - start;

        if (deleted != OPERATIONS) {
            cout << "Deletion operation failed.\n";
            exit(1);
        }

        for (int i = 0; i < OPERATIONS; i++) {
            if (!verifyDeleted(structure, queryID(i, n))) {
                cout << "Deletion verification failed.\n";
                exit(1);
            }
        }

        benchmarkSink = benchmarkSink + deleted;
    }

    // HIGHEST PRIORITY RETRIEVAL

    for (int run = 0; run < REPETITIONS; run++) {
        T structure;
        buildStructure(structure, events, n);

        volatile long long sum = 0;
        int found = 0;

        double start = getTimeMicroseconds();

        for (int i = 0; i < PRIORITY_OPERATIONS; i++) {
            if (priorityEvent(structure, sum))
                found++;
        }

        double stop = getTimeMicroseconds();

        r.priority += stop - start;

        if (found != PRIORITY_OPERATIONS) {
            cout << "Priority retrieval failed.\n";
            exit(1);
        }

        benchmarkSink = benchmarkSink + sum;
    }

    // Calculate average time

    r.insertion /= REPETITIONS;
    r.search /= REPETITIONS;
    r.update /= REPETITIONS;
    r.deletion /= REPETITIONS;
    r.priority /= REPETITIONS;

    return r;
}

// Write CSV result

template <class T>
void writeResult(ofstream& out,
                 const char* name,
                 int n,
                 const vector<NetworkEvent>& events) {
    Results r = benchmarkStructure<T>(events, n);

    out << name << "," << n << ","
        << r.insertion << ","
        << r.search << ","
        << r.update << ","
        << r.deletion << ","
        << r.priority << ","
        << OPERATIONS << ","
        << OPERATIONS << ","
        << OPERATIONS << ","
        << PRIORITY_OPERATIONS << ","
        << r.rotations << ","
        << r.comparisons << ","
        << r.swaps << "\n";
}

int main() {
    cout << "========================================\n";
    cout << "       NetSentinel Final Benchmark\n";
    cout << "========================================\n";

    if (!QueryPerformanceFrequency(&timerFrequency)) {
        cout << "ERROR: High-resolution timer unavailable.\n";
        return 1;
    }

    vector<NetworkEvent> events = loadEvents();

    if (events.size() < 100000) {
        cout << "ERROR: Expected 100000 dataset records.\n";
        return 1;
    }

    ofstream out("benchmarks/results.csv");

    if (!out.is_open()) {
        cout << "Cannot create results.csv\n";
        return 1;
    }

    out << fixed << setprecision(3);

    out << "Structure,DatasetSize,Insertion_us,"
        << "Search1000_us,Update1000_us,"
        << "Delete1000_us,Priority100_us,"
        << "SearchSuccesses,UpdateSuccesses,"
        << "DeleteSuccesses,PrioritySuccesses,"
        << "Rotations,Comparisons,Swaps\n";

    int sizes[] = {10000, 25000, 50000, 100000};

    for (int i = 0; i < 4; i++) {
        int n = sizes[i];

        cout << "\nDataset size: " << n << "\n";

        writeResult<DynamicArray>(
            out, "DynamicArray", n, events);
        cout << "Dynamic Array completed.\n";

        writeResult<AVLTree>(
            out, "AVLTree", n, events);
        cout << "AVL Tree completed.\n";

        writeResult<MaxHeap>(
            out, "MaxHeap", n, events);
        cout << "Max Heap completed.\n";

        out.flush();
    }

    out.close();

    cout << "\nBenchmark completed successfully.\n";
    cout << "Results saved to benchmarks/results.csv\n";
    cout << "Sink: " << benchmarkSink << "\n";

    return 0;
}
