#ifndef UE2_NEW_EVENT_H
#define UE2_NEW_EVENT_H

#include <iostream>
#include <ctime>
#include <functional>

class Event {
private:
    int timestamp;
    std::function<void()> function;

public:
    Event(std::function<void()> called_function, int time) {
        timestamp = time;
        function = called_function;
    }

    int getTimestamp() const {
        return timestamp;
    }

    void processEvent() {
        function();
    }
};

#endif //UE2_NEW_EVENT_H
