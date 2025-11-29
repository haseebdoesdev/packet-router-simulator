// include/Node.h
#ifndef NODE_H
#define NODE_H

#include <queue>
#include <vector>
#include <unordered_map>
#include "Packet.h"
#include "ComparePacket.h"

class Node {
public:
    int id;
    bool active;
    // Priority queue of packets waiting to be sent
    std::priority_queue<Packet, std::vector<Packet>, ComparePacket> packetQueue;
    // Routing table: destination -> vector of possible next-hops
    // for multi-path routing. We will load balance among these next-hops.
    std::unordered_map<int, std::vector<int>> routingTable;
    std::vector<int> neighbors;
    std::unordered_map<int, std::vector<Packet>> fragmentBuffer;

    // For load balancing: remember the last used next-hop index for each destination
    std::unordered_map<int, int> nextHopIndex;

    Node(int _id);
    void enqueuePacket(const Packet& pkt);
    bool hasPackets() const;
    Packet dequeuePacket();
    void clearQueue();
    int getNextHopForDestination(int dest);
};

#endif // NODE_H
