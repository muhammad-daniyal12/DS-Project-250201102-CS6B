#ifndef MAX_HEAP_H
#define MAX_HEAP_H

#include "NetworkEvent.h"
#include <iostream>

class MaxHeap {
private:
    NetworkEvent* heap;
    int size;
    int capacity;
    long long comparisons;
    long long swaps;

    void resize() {
        capacity *= 2;
        NetworkEvent* temp = new NetworkEvent[capacity];

        for (int i = 0; i < size; i++)
            temp[i] = heap[i];

        delete[] heap;
        heap = temp;
    }

    void swapEvents(int a, int b) {
        NetworkEvent temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
        swaps++;
    }

    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            comparisons++;

            if (heap[index].severity <= heap[parent].severity)
                break;

            swapEvents(index, parent);
            index = parent;
        }
    }

    void siftDown(NetworkEvent arr[], int count, int index) {
        while (true) {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < count) {
                comparisons++;
                if (arr[left].severity > arr[largest].severity)
                    largest = left;
            }

            if (right < count) {
                comparisons++;
                if (arr[right].severity > arr[largest].severity)
                    largest = right;
            }

            if (largest == index)
                break;

            NetworkEvent temp = arr[index];
            arr[index] = arr[largest];
            arr[largest] = temp;
            swaps++;

            index = largest;
        }
    }

    int findIndex(int id) {
        for (int i = 0; i < size; i++) {
            comparisons++;
            if (heap[i].eventID == id)
                return i;
        }

        return -1;
    }

public:
    MaxHeap() {
        size = 0;
        capacity = 10;
        heap = new NetworkEvent[capacity];
        comparisons = 0;
        swaps = 0;
    }

    ~MaxHeap() {
        delete[] heap;
    }

    bool insert(NetworkEvent event) {
        if (findIndex(event.eventID) != -1)
            return false;

        if (size == capacity)
            resize();

        heap[size] = event;
        siftUp(size);
        size++;

        return true;
    }
    bool insertUnique(NetworkEvent event) {
    if (size == capacity)
        resize();

    heap[size] = event;
    siftUp(size);
    size++;

    return true;
    }
    bool search(int id, NetworkEvent& result) {
        int index = findIndex(id);

        if (index == -1)
            return false;

        result = heap[index];
        return true;
    }

    bool updateSeverity(int id, int severity) {
        if (severity < 0 || severity > 10)
            return false;

        int index = findIndex(id);

        if (index == -1)
            return false;

        int oldSeverity = heap[index].severity;
        heap[index].severity = severity;

        if (severity > oldSeverity)
            siftUp(index);
        else
            siftDown(heap, size, index);

        return true;
    }

    bool remove(int id) {
        int index = findIndex(id);

        if (index == -1)
            return false;

        size--;

        if (index == size)
            return true;

        heap[index] = heap[size];

        if (index > 0 &&
            heap[index].severity >
            heap[(index - 1) / 2].severity) {
            siftUp(index);
        }
        else {
            siftDown(heap, size, index);
        }

        return true;
    }

    bool getHighestPriority(NetworkEvent& result) {
        if (size == 0)
            return false;

        result = heap[0];
        return true;
    }

    void getTopK(int k) {
        if (k <= 0 || size == 0) {
            std::cout << "No events available.\n";
            return;
        }

        if (k > size)
            k = size;

        NetworkEvent* temp = new NetworkEvent[size];

        for (int i = 0; i < size; i++)
            temp[i] = heap[i];

        int tempSize = size;

        std::cout << "\nTop " << k << " critical events:\n";

        for (int i = 0; i < k; i++) {
            std::cout << "Event ID: " << temp[0].eventID
                      << " | Severity: " << temp[0].severity
                      << std::endl;

            temp[0] = temp[tempSize - 1];
            tempSize--;

            if (tempSize > 0)
                siftDown(temp, tempSize, 0);
        }

        delete[] temp;
    }

    int getSize() {
        return size;
    }

    long long getComparisons() {
        return comparisons;
    }

    long long getSwaps() {
        return swaps;
    }
};

#endif
