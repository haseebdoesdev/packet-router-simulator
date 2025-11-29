// src/Node.cpp
#include "Node.h"
#include <iostream>
#include <string>

Node::Node(int id) 
    : id_(id), active_(true), maxQueueSize_(MAX_QUEUE_SIZE),
      packetsDroppedDueToOverflow_(0), totalPacketsProcessed_(0) {
    // Backward compatibility
    this->id = id;
    this->active = true;
}

// Enqueue packet into the priority queue with buffer overflow protection
bool Node::enqueuePacket(const Packet& pkt) {
    if (packetQueue.size() >= maxQueueSize_) {
        packetsDroppedDueToOverflow_++;
        std::cout << "      [Node " << id_ << "]: BUFFER OVERFLOW! Packet " << pkt.id
                  << " dropped. Queue size: " << packetQueue.size() 
                  << "/" << maxQueueSize_ << std::endl;
        return false;
    }
    
    packetQueue.push(pkt);
    totalPacketsProcessed_++;
    std::cout << "      [Node " << id_ << "]: Enqueued Packet " << pkt.id
              << (pkt.totalFragments > 1 ? " (Fragment " + std::to_string(pkt.fragmentId) 
                  + " of " + std::to_string(pkt.totalFragments) + ")" : "")
              << " with priority " << pkt.priority 
              << " [Queue: " << packetQueue.size() << "/" << maxQueueSize_ << "]" << std::endl;
    return true;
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

// Add a pending acknowledgment
void Node::addPendingAck(int packetId, double timeoutTime) {
    pendingAcks[packetId] = timeoutTime;
}

// Remove a pending acknowledgment
void Node::removePendingAck(int packetId) {
    pendingAcks.erase(packetId);
}

// Check if there's a pending acknowledgment for a packet
bool Node::hasPendingAck(int packetId) const {
    return pendingAcks.find(packetId) != pendingAcks.end();
}

// Get all packets that have timed out
std::vector<int> Node::getTimedOutPackets(double currentTime) const {
    std::vector<int> timedOut;
    for (const auto& [packetId, timeoutTime] : pendingAcks) {
        if (currentTime >= timeoutTime) {
            timedOut.push_back(packetId);
        }
    }
    return timedOut;
}

// Reset statistics
void Node::resetStatistics() {
    packetsDroppedDueToOverflow_ = 0;
    totalPacketsProcessed_ = 0;
}
