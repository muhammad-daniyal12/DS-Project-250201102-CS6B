
#include <iostream>
#include "NetworkEvent.h"
#include "AVLTree.h"

using namespace std;

int main() {
    AVLTree tree;

    NetworkEvent e1 = {1, "192.168.1.10", "192.168.1.20",
        101, 500, 25.5, 120.5, 2, 8, "2026-12-23"};

    NetworkEvent e2 = {2, "192.168.1.11", "192.168.1.21",
        102, 700, 35.5, 150.5, 3, 9, "2026-12-23"};

    NetworkEvent e3 = {3, "192.168.1.12", "192.168.1.22",
        103, 800, 40.5, 160.5, 1, 7, "2026-12-23"};

    tree.insert(e1);
    tree.insert(e2);
    tree.insert(e3);

    NetworkEvent result;

    cout << "Search event 2: "
         << tree.search(2, result) << endl;

    tree.getHighestPriority(result);
    cout << "Highest priority event: "
         << result.eventID << endl;

    tree.updateSeverity(1, 10);
    tree.getHighestPriority(result);
    cout << "After update, highest event: "
         << result.eventID << endl;

    tree.remove(2);

    cout << "Search deleted event 2: "
         << tree.search(2, result) << endl;

    cout << "Total rotations: "
         << tree.getRotationCount() << endl;

    return 0;
}
