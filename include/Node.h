// include/Node.h
#ifndef NODE_H
#define NODE_H

#include <queue>
#include <vector>
#include <unordered_map>
#include "Packet.h"
#include "ComparePacket.h"
#include "Constants.h"

class Node {
private:
    int id_;
    bool active_;
    std::size_t maxQueueSize_;
    
    // Statistics
    int packetsDroppedDueToOverflow_;
    int totalPacketsProcessed_;

public:
    // Priority queue of packets waiting to be sent
    std::priority_queue<Packet, std::vector<Packet>, ComparePacket> packetQueue;
    
    // Routing table: destination -> vector of possible next-hops
    // for multi-path routing. We will load balance among these next-hops.
    std::unordered_map<int, std::vector<int>> routingTable;
    std::vector<int> neighbors;
    std::unordered_map<int, std::vector<Packet>> fragmentBuffer;

    // For load balancing: remember the last used next-hop index for each destination
    std::unordered_map<int, int> nextHopIndex;

    // Pending acknowledgments: packet id -> timeout time
    std::unordered_map<int, double> pendingAcks;

    // Constructor
    explicit Node(int id);

    // Getters
    int getId() const { return id_; }
    bool isActive() const { return active_; }
    std::size_t getMaxQueueSize() const { return maxQueueSize_; }
    std::size_t getCurrentQueueSize() const { return packetQueue.size(); }
    int getPacketsDroppedDueToOverflow() const { return packetsDroppedDueToOverflow_; }
    int getTotalPacketsProcessed() const { return totalPacketsProcessed_; }

    // Setters
    void setActive(bool active) { active_ = active; }
    void setMaxQueueSize(std::size_t size) { maxQueueSize_ = size; }

    // Queue operations with buffer overflow protection
    bool enqueuePacket(const Packet& pkt);
    bool hasPackets() const;
    Packet dequeuePacket();
    void clearQueue();
    bool isQueueFull() const { return packetQueue.size() >= maxQueueSize_; }
    std::size_t getAvailableQueueSpace() const { 
        return maxQueueSize_ > packetQueue.size() ? maxQueueSize_ - packetQueue.size() : 0; 
    }

    // Routing operations
    int getNextHopForDestination(int dest);

    // ACK management
    void addPendingAck(int packetId, double timeoutTime);
    void removePendingAck(int packetId);
    bool hasPendingAck(int packetId) const;
    std::vector<int> getTimedOutPackets(double currentTime) const;

    // Statistics
    void resetStatistics();

    // Backward compatibility
    int id = 0;
    bool active = true;
};

#endif // NODE_H
