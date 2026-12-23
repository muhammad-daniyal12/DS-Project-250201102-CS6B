#include <iostream>
#include "NetworkEvent.h"

using namespace std;

int main() {
    cout << "====================================\n";
    cout << "       NetSentinel System\n";
    cout << " Network Congestion Analytics Engine\n";
    cout << "====================================\n";

    NetworkEvent event;

    event.eventID = 1;
    event.sourceIP = "192.168.1.10";
    event.destinationIP = "192.168.1.20";
    event.nodeID = 101;
    event.packetCount = 500;
    event.trafficVolume = 25.5;
    event.latency = 120.5;
    event.failureCount = 2;
    event.severity = 8;
    event.timestamp = "2026-12-23 10:00:00";

    cout << "\nSystem initialized successfully.\n";
    cout << "Sample Event ID: " << event.eventID << endl;
    cout << "Severity: " << event.severity << endl;

    return 0;
}
