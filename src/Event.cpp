// src/Event.cpp
#include "Event.h"

// Constructor for PACKET_ARRIVAL, PACKET_DEPARTURE, PACKET_TIMEOUT, ACK_RECEIVED
Event::Event(double time, Type type, int nodeId, const Packet& packet)
    : time_(time), type_(type), nodeId_(nodeId), packet_(packet), link_() {
    // Backward compatibility
    this->time = time;
    this->type = type;
    this->nodeId = nodeId;
    this->packet = packet;
}

// Constructor for LINK_FAILURE and LINK_RECOVERY
Event::Event(double time, Type type, int nodeId, const Link& link)
    : time_(time), type_(type), nodeId_(nodeId), packet_(), link_(link) {
    // Backward compatibility
    this->time = time;
    this->type = type;
    this->nodeId = nodeId;
    this->link = link;
}

// Constructor for NODE_FAILURE, NODE_RECOVERY, CONGESTION_CHECK
Event::Event(double time, Type type, int nodeId)
    : time_(time), type_(type), nodeId_(nodeId), packet_(), link_() {
    // Backward compatibility
    this->time = time;
    this->type = type;
    this->nodeId = nodeId;
}

// Comparator for priority queue (min-heap based on time)
bool Event::operator<(const Event& other) const {
    return time_ > other.time_; // Earlier events have higher priority
}

// Get event type as string
const char* Event::typeToString(Type type) {
    switch (type) {
        case PACKET_ARRIVAL: return "PACKET_ARRIVAL";
        case PACKET_DEPARTURE: return "PACKET_DEPARTURE";
        case LINK_FAILURE: return "LINK_FAILURE";
        case LINK_RECOVERY: return "LINK_RECOVERY";
        case NODE_FAILURE: return "NODE_FAILURE";
        case NODE_RECOVERY: return "NODE_RECOVERY";
        case PACKET_TIMEOUT: return "PACKET_TIMEOUT";
        case ACK_RECEIVED: return "ACK_RECEIVED";
        case CONGESTION_CHECK: return "CONGESTION_CHECK";
        default: return "UNKNOWN";
    }
}
