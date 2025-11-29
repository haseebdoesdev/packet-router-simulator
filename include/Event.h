// include/Event.h
#ifndef EVENT_H
#define EVENT_H

#include "Packet.h"
#include "Link.h"

struct Event {
    double time; // Scheduled time for the event
    enum Type { PACKET_ARRIVAL, PACKET_DEPARTURE, LINK_FAILURE, LINK_RECOVERY, NODE_FAILURE, NODE_RECOVERY } type;
    int nodeId;
    Packet packet;
    Link link;

    // Constructors for different event types
    Event(double _time, Type _type, int _nodeId, const Packet& _packet);
    Event(double _time, Type _type, int _nodeId, const Link& _link);
    Event(double _time, Type _type, int _nodeId);

    // For priority queue (min-heap by time)
    bool operator<(const Event& other) const;
};

#endif // EVENT_H
