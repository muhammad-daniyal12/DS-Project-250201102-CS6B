// #include <iostream>
// #include "NetworkEvent.h"

// using namespace std;

// int main() {
//     cout << "====================================\n";
//     cout << "       NetSentinel System\n";
//     cout << " Network Congestion Analytics Engine\n";
//     cout << "====================================\n";

//     NetworkEvent event;

//     event.eventID = 1;
//     event.sourceIP = "192.168.1.10";
//     event.destinationIP = "192.168.1.20";
//     event.nodeID = 101;
//     event.packetCount = 500;
//     event.trafficVolume = 25.5;
//     event.latency = 120.5;
//     event.failureCount = 2;
//     event.severity = 8;
//     event.timestamp = "2026-12-23 10:00:00";

//     cout << "\nSystem initialized successfully.\n";
//     cout << "Sample Event ID: " << event.eventID << endl;
//     cout << "Severity: " << event.severity << endl;

//     return 0;
// }

#include <iostream>
#include "NetworkEvent.h"
#include "DynamicArray.h"

using namespace std;

int main() {
    DynamicArray array;

    NetworkEvent e1 = {1, "192.168.1.10", "192.168.1.20",
        101, 500, 25.5, 120.5, 2, 8, "2026-12-23"};

    NetworkEvent e2 = {2, "192.168.1.11", "192.168.1.21",
        102, 700, 35.5, 150.5, 3, 9, "2026-12-23"};

    array.insert(e1);
    array.insert(e2);

    cout << "Total events: " << array.getSize() << endl;
    cout << "Search event 1: " << array.search(1) << endl;

    NetworkEvent highest;

    if (array.getHighestPriority(highest)) {
        cout << "Highest priority event: "
             << highest.eventID << endl;
    }

    array.updateSeverity(1, 10);
    array.getHighestPriority(highest);

    cout << "After update, highest event: "
         << highest.eventID << endl;

    array.remove(2);

    cout << "Events after deletion: "
         << array.getSize() << endl;

    return 0;
}
