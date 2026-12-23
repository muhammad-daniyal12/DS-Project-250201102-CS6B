
#include <iostream>
#include "NetworkEvent.h"
#include "MaxHeap.h"

using namespace std;

int main() {
    MaxHeap heap;

    NetworkEvent e1 = {1, "192.168.1.10", "192.168.1.20",
        101, 500, 25.5, 120.5, 2, 8, "2026-12-23"};

    NetworkEvent e2 = {2, "192.168.1.11", "192.168.1.21",
        102, 700, 35.5, 150.5, 3, 9, "2026-12-23"};

    NetworkEvent e3 = {3, "192.168.1.12", "192.168.1.22",
        103, 800, 40.5, 160.5, 1, 7, "2026-12-23"};

    heap.insert(e1);
    heap.insert(e2);
    heap.insert(e3);

    NetworkEvent result;

    cout << "Search event 2: "
         << heap.search(2, result) << endl;

    heap.getHighestPriority(result);
    cout << "Highest priority event: "
         << result.eventID << endl;

    heap.updateSeverity(1, 10);
    heap.getHighestPriority(result);
    cout << "After update, highest event: "
         << result.eventID << endl;

    heap.getTopK(2);

    heap.remove(2);
    cout << "Events after deletion: "
         << heap.getSize() << endl;

    cout << "Comparisons: " << heap.getComparisons() << endl;
    cout << "Swaps: " << heap.getSwaps() << endl;

    return 0;
}
