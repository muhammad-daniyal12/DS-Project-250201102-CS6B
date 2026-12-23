#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "NetworkEvent.h"
#include <iostream>

class DynamicArray {
private:
    NetworkEvent* events;
    int size;
    int capacity;

    void resize() {
        capacity *= 2;
        NetworkEvent* temp = new NetworkEvent[capacity];

        for (int i = 0; i < size; i++) {
            temp[i] = events[i];
        }

        delete[] events;
        events = temp;
    }

public:
    DynamicArray() {
        size = 0;
        capacity = 10;
        events = new NetworkEvent[capacity];
    }

    ~DynamicArray() {
        delete[] events;
    }

    bool insert(NetworkEvent event) {
        if (search(event.eventID) != -1)
            return false;

        if (size == capacity)
            resize();

        events[size++] = event;
        return true;
    }
    bool insertUnique(NetworkEvent event) {
    if (size == capacity)
        resize();

    events[size++] = event;
    return true;
    }

    int search(int id) {
        for (int i = 0; i < size; i++) {
            if (events[i].eventID == id)
                return i;
        }
        return -1;
    }

    bool updateSeverity(int id, int severity) {
        int index = search(id);

        if (index == -1 || severity < 0 || severity > 10)
            return false;

        events[index].severity = severity;
        return true;
    }

    bool remove(int id) {
        int index = search(id);

        if (index == -1)
            return false;

        for (int i = index; i < size - 1; i++) {
            events[i] = events[i + 1];
        }

        size--;
        return true;
    }

    bool getHighestPriority(NetworkEvent& result) {
        if (size == 0)
            return false;

        int highest = 0;

        for (int i = 1; i < size; i++) {
            if (events[i].severity > events[highest].severity)
                highest = i;
        }

        result = events[highest];
        return true;
    }

    int getSize() {
        return size;
    }
};

#endif
