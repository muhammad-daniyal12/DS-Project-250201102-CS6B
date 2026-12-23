#ifndef NETWORK_EVENT_H
#define NETWORK_EVENT_H

#include <string>
using namespace std;

struct NetworkEvent {
    int eventID;
    string sourceIP;
    string destinationIP;
    int nodeID;
    int packetCount;
    double trafficVolume;
    double latency;
    int failureCount;
    int severity;
    string timestamp;
};

#endif
