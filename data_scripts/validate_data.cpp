
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <set>
#include <cstdlib>

using namespace std;

int main() {
    ifstream file("data/network_events.csv");

    if (!file) {
        cout << "ERROR: Dataset file not found.\n";
        return 1;
    }

    string line;
    string expectedHeader =
        "eventID,sourceIP,destinationIP,nodeID,packetCount,"
        "trafficVolume,latency,failureCount,severity,timestamp";

    if (!getline(file, line) || line != expectedHeader) {
        cout << "ERROR: Invalid CSV header.\n";
        return 1;
    }

    set<int> eventIDs;
    int totalRecords = 0;
    int invalidRecords = 0;

    while (getline(file, line)) {
        if (line.empty())
            continue;

        stringstream ss(line);
        string fields[10];
        string field;
        int count = 0;

        while (getline(ss, field, ',') && count < 10) {
            fields[count++] = field;
        }

        if (count != 10) {
            invalidRecords++;
            continue;
        }

        try {
            int id = stoi(fields[0]);
            int nodeID = stoi(fields[3]);
            int packets = stoi(fields[4]);
            double traffic = stod(fields[5]);
            double latency = stod(fields[6]);
            int failures = stoi(fields[7]);
            int severity = stoi(fields[8]);

            bool valid =
                id > 0 &&
                nodeID >= 1 && nodeID <= 500 &&
                packets >= 100 && packets <= 10000 &&
                traffic >= 1.0 && traffic <= 500.0 &&
                latency >= 1.0 && latency <= 1000.0 &&
                failures >= 0 && failures <= 20 &&
                severity >= 1 && severity <= 10 &&
                !fields[1].empty() &&
                !fields[2].empty() &&
                !fields[9].empty();

            if (!valid || !eventIDs.insert(id).second) {
                invalidRecords++;
            }

        } catch (...) {
            invalidRecords++;
        }

        totalRecords++;
    }

    cout << "====================================\n";
    cout << "      NetSentinel Dataset Validator\n";
    cout << "====================================\n";

    cout << "Total records: " << totalRecords << "\n";
    cout << "Unique event IDs: " << eventIDs.size() << "\n";
    cout << "Invalid records: " << invalidRecords << "\n";

    if (totalRecords == 100000 && invalidRecords == 0) {
        cout << "\nVALIDATION PASSED\n";
        return 0;
    }

    cout << "\nVALIDATION FAILED\n";
    return 1;
}
