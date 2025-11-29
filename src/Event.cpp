// src/Event.cpp
#include "Event.h"

// Constructor for PACKET_ARRIVAL and PACKET_DEPARTURE
Event::Event(double _time, Type _type, int _nodeId, const Packet& _packet)
    : time(_time), type(_type), nodeId(_nodeId), packet(_packet), link() {
}

// Constructor for LINK_FAILURE and LINK_RECOVERY
Event::Event(double _time, Type _type, int _nodeId, const Link& _link)
    : time(_time), type(_type), nodeId(_nodeId), packet(), link(_link) {
}

// Constructor for NODE_FAILURE and NODE_RECOVERY
Event::Event(double _time, Type _type, int _nodeId)
    : time(_time), type(_type), nodeId(_nodeId), packet(), link() {
}

// Comparator for priority queue (min-heap based on time)
bool Event::operator<(const Event& other) const {
    return time > other.time; // Earlier events have higher priority
}
