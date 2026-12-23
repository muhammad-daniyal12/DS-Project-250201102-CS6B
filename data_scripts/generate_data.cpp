
#include <iostream>
#include <fstream>
#include <random>
#include <string>
#include <cstdlib>

using namespace std;

int main(int argc, char* argv[]) {
    int count = 100000;

    if (argc > 1)
        count = atoi(argv[1]);

    if (count <= 0) {
        cout << "Invalid record count.\n";
        return 1;
    }

    ofstream file("data/network_events.csv");

    if (!file) {
        cout << "Could not create dataset file.\n";
        return 1;
    }

    file << "eventID,sourceIP,destinationIP,nodeID,packetCount,"
         << "trafficVolume,latency,failureCount,severity,timestamp\n";

    mt19937 rng(42);

    uniform_int_distribution<int> ipPart(1, 254);
    uniform_int_distribution<int> node(1, 500);
    uniform_int_distribution<int> packets(100, 10000);
    uniform_real_distribution<double> traffic(1.0, 500.0);
    uniform_real_distribution<double> latency(1.0, 1000.0);
    uniform_int_distribution<int> failures(0, 20);
    uniform_int_distribution<int> severity(1, 10);

    for (int i = 1; i <= count; i++) {
        string source = "10.0." + to_string(ipPart(rng))
                        + "." + to_string(ipPart(rng));

        string destination = "192.168." + to_string(ipPart(rng))
                             + "." + to_string(ipPart(rng));

        file << i << ","
             << source << ","
             << destination << ","
             << node(rng) << ","
             << packets(rng) << ","
             << traffic(rng) << ","
             << latency(rng) << ","
             << failures(rng) << ","
             << severity(rng) << ","
             << "2026-12-23 10:00:00\n";
    }

    file.close();

    cout << count << " network events generated successfully.\n";
    cout << "File: data/network_events.csv\n";

    return 0;
}
