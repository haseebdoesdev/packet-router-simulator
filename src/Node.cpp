// src/Node.cpp
#include "Node.h"
#include <iostream>
#include <chrono>
#include <string>
using namespace std;

Node::Node(int _id) : id(_id), active(true) {}

// Enqueue packet into the priority queue
void Node::enqueuePacket(const Packet& pkt) {
    packetQueue.push(pkt);
    cout << "      [Node " << id << "]: Enqueued Packet " << pkt.id
         << (pkt.totalFragments > 1 ? " (Fragment " + to_string(pkt.fragmentId) + " of " + to_string(pkt.totalFragments) + ")" : "")
         << " with priority " << pkt.priority << endl;
}

// Check if there are packets in the queue
bool Node::hasPackets() const {
    return !packetQueue.empty();
}

// Dequeue the highest priority packet
Packet Node::dequeuePacket() {
    Packet pkt = packetQueue.top();
    packetQueue.pop();
    return pkt;
}

// Clear all packets from the queue
void Node::clearQueue() {
    while (!packetQueue.empty()) {
        packetQueue.pop();
    }
}

// Get the next hop for a given destination using round-robin load balancing
int Node::getNextHopForDestination(int dest) {
    if (routingTable.find(dest) == routingTable.end()) return -1;
    auto& nhs = routingTable[dest];
    if (nhs.empty()) return -1;

    int& idx = nextHopIndex[dest];
    int chosen = nhs[idx];
    idx = (idx + 1) % static_cast<int>(nhs.size()); // round-robin
    return chosen;
}
