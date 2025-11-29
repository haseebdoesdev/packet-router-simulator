// include/Event.h
#ifndef EVENT_H
#define EVENT_H

#include <memory>
#include "Packet.h"
#include "Link.h"

class Event {
public:
    enum Type { 
        PACKET_ARRIVAL, 
        PACKET_DEPARTURE, 
        LINK_FAILURE, 
        LINK_RECOVERY, 
        NODE_FAILURE, 
        NODE_RECOVERY,
        PACKET_TIMEOUT,      // New: for retransmission
        ACK_RECEIVED,        // New: acknowledgment received
        CONGESTION_CHECK     // New: periodic congestion check
    };

private:
    double time_; // Scheduled time for the event
    Type type_;
    int nodeId_;
    Packet packet_;
    Link link_;

public:
    // Constructors for different event types
    Event(double time, Type type, int nodeId, const Packet& packet);
    Event(double time, Type type, int nodeId, const Link& link);
    Event(double time, Type type, int nodeId);

    // Getters
    double getTime() const { return time_; }
    Type getType() const { return type_; }
    int getNodeId() const { return nodeId_; }
    const Packet& getPacket() const { return packet_; }
    Packet& getPacket() { return packet_; }
    const Link& getLink() const { return link_; }
    Link& getLink() { return link_; }

    // Setters
    void setTime(double time) { time_ = time; }
    void setType(Type type) { type_ = type; }
    void setNodeId(int nodeId) { nodeId_ = nodeId; }

    // For priority queue (min-heap by time)
    bool operator<(const Event& other) const;

    // Get event type as string (for debugging)
    static const char* typeToString(Type type);

    // Backward compatibility
    double time = 0.0;
    Type type = PACKET_ARRIVAL;
    int nodeId = -1;
    Packet packet;
    Link link;
};

#endif // EVENT_H
