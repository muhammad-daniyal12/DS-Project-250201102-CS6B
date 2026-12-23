
#include <iostream>
#include <string>

#include "../src/NetworkEvent.h"
#include "../src/DynamicArray.h"
#include "../src/AVLTree.h"
#include "../src/MaxHeap.h"

using namespace std;

int passed = 0;
int failed = 0;

void check(bool condition, string testName) {
    if (condition) {
        cout << "[PASS] " << testName << endl;
        passed++;
    }
    else {
        cout << "[FAIL] " << testName << endl;
        failed++;
    }
}

NetworkEvent makeEvent(int id, int severity) {
    NetworkEvent event;
    event.eventID = id;
    event.sourceIP = "10.0.0.1";
    event.destinationIP = "192.168.0.1";
    event.nodeID = 1;
    event.packetCount = 100;
    event.trafficVolume = 50.0;
    event.latency = 10.0;
    event.failureCount = 0;
    event.severity = severity;
    event.timestamp = "2026-12-23 10:00:00";
    return event;
}

void testDynamicArray() {
    cout << "\n--- Dynamic Array Tests ---\n";

    DynamicArray array;
    NetworkEvent result;

    check(!array.getHighestPriority(result),
          "Empty array has no highest priority");

    check(array.insert(makeEvent(1, 4)),
          "Insert first event");

    check(array.insert(makeEvent(2, 9)),
          "Insert second event");

    check(!array.insert(makeEvent(2, 5)),
          "Reject duplicate ID");

    check(array.search(1) != -1,
          "Find existing event");

    check(array.search(99) == -1,
          "Reject missing event search");

    check(array.updateSeverity(1, 10),
          "Update event severity");

    check(array.getHighestPriority(result) &&
          result.eventID == 1 && result.severity == 10,
          "Highest priority reflects updated severity");

    check(!array.updateSeverity(1, 11),
          "Reject invalid severity");

    check(array.remove(2),
          "Remove existing event");

    check(!array.remove(99),
          "Reject removal of missing event");

    check(array.getSize() == 1,
          "Correct size after removal");
}

void testAVLTree() {
    cout << "\n--- AVL Tree Tests ---\n";

    AVLTree tree;
    NetworkEvent result;

    check(!tree.getHighestPriority(result),
          "Empty AVL tree has no highest priority");

    check(tree.insert(makeEvent(30, 5)),
          "Insert AVL root");

    check(tree.insert(makeEvent(20, 7)),
          "Insert AVL left child");

    check(tree.insert(makeEvent(10, 9)),
          "Insert AVL node requiring rotation");

    check(!tree.insert(makeEvent(20, 4)),
          "Reject duplicate AVL ID");

    check(tree.search(10, result) && result.severity == 9,
          "Search AVL event");

    check(!tree.search(99, result),
          "Reject missing AVL search");

    check(tree.updateSeverity(20, 10),
          "Update AVL event severity");

    check(tree.getHighestPriority(result) &&
          result.eventID == 20 && result.severity == 10,
          "Find highest-priority AVL event");

    check(!tree.updateSeverity(20, 11),
          "Reject invalid AVL severity");

    check(tree.remove(20),
          "Remove AVL node");

    check(!tree.remove(99),
          "Reject missing AVL removal");

    check(tree.search(10, result),
          "Remaining AVL node is searchable");

    check(tree.remove(30),
          "Remove AVL root");

    check(tree.remove(10),
          "Remove final AVL node");

    check(!tree.getHighestPriority(result),
          "AVL tree is empty after deletions");
}

void testMaxHeap() {
    cout << "\n--- Max Heap Tests ---\n";

    MaxHeap heap;
    NetworkEvent result;

    check(!heap.getHighestPriority(result),
          "Empty heap has no highest priority");

    check(heap.insert(makeEvent(1, 4)),
          "Insert first heap event");

    check(heap.insert(makeEvent(2, 9)),
          "Insert second heap event");

    check(heap.insert(makeEvent(3, 6)),
          "Insert third heap event");

    check(!heap.insert(makeEvent(2, 5)),
          "Reject duplicate heap ID");

    check(heap.getHighestPriority(result) &&
          result.eventID == 2 && result.severity == 9,
          "Maximum severity is at heap root");

    check(heap.search(3, result) && result.severity == 6,
          "Search heap event");

    check(!heap.search(99, result),
          "Reject missing heap search");

    check(heap.updateSeverity(1, 10),
          "Increase heap event severity");

    check(heap.getHighestPriority(result) &&
          result.eventID == 1 && result.severity == 10,
          "Heap restores order after severity increase");

    check(heap.updateSeverity(1, 2),
          "Decrease heap event severity");

    check(heap.getHighestPriority(result) &&
          result.eventID == 2 && result.severity == 9,
          "Heap restores order after severity decrease");

    check(!heap.updateSeverity(1, 11),
          "Reject invalid heap severity");

    check(heap.remove(2),
          "Remove heap root");

    check(!heap.remove(99),
          "Reject missing heap removal");

    check(heap.getHighestPriority(result) &&
          result.eventID == 3 && result.severity == 6,
          "Heap root is correct after removal");

    check(heap.getSize() == 2,
          "Correct heap size after removal");
}

int main() {
    cout << "====================================\n";
    cout << "   NetSentinel Data Structure Tests\n";
    cout << "====================================\n";

    testDynamicArray();
    testAVLTree();
    testMaxHeap();

    cout << "\n====================================\n";
    cout << "Tests passed: " << passed << endl;
    cout << "Tests failed: " << failed << endl;
    cout << "====================================\n";

    if (failed == 0) {
        cout << "ALL TESTS PASSED\n";
        return 0;
    }

    cout << "SOME TESTS FAILED\n";
    return 1;
}