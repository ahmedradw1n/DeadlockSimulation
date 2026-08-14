#ifndef UE2_NEW_EVENTQUEUE_H
#define UE2_NEW_EVENTQUEUE_H

#include <vector>
#include <queue>
#include "event.h"

struct CompareNode {
    bool operator()(const Event* lhs, const Event* rhs) const {
        return lhs->getTimestamp() > rhs->getTimestamp();
    }
};

class EventQueue {
private:
    bool pause = false;
    bool stopped = false;
    std::priority_queue<Event*, std::vector<Event*>, CompareNode> eq;

public:
    EventQueue() {}

    void AddEvent(Event *e) {
        eq.push(e);
    }

    bool supervisorStopped() {
        return stopped;
    }

    bool isPaused() {
        return pause;
    }

    void step() {
        if (!isPaused() && !eq.empty()) {
            Event *n = eq.top();
            n->processEvent();
            eq.pop();
        }
    }

    void run() {
        while (!isPaused() && !eq.empty()) {
            Event *n = eq.top();
            n->processEvent();
            eq.pop();
        }
    }

    long getSize() {
        return eq.size();
    }
};

#endif //UE2_NEW_EVENTQUEUE_H
