// tests/test_node.cpp
// Unit tests for Node class

#include "Node.h"
#include "Packet.h"
#include "Constants.h"
#include <iostream>

// External test framework functions
namespace TestFramework {
    extern void reportResult(const std::string& testName, bool passed);
}

void runNodeTests() {
    // Test 1: Constructor sets ID correctly
    {
        Node node(5);
        bool passed = (node.getId() == 5);
        TestFramework::reportResult("Node constructor sets ID", passed);
    }
    
    // Test 2: Node is active by default
    {
        Node node(0);
        bool passed = node.isActive();
        TestFramework::reportResult("Node active by default", passed);
    }
    
    // Test 3: Can set active state
    {
        Node node(0);
        node.setActive(false);
        bool passed = !node.isActive();
        TestFramework::reportResult("Node setActive works", passed);
    }
    
    // Test 4: Empty queue initially
    {
        Node node(0);
        bool passed = !node.hasPackets();
        TestFramework::reportResult("Node queue empty initially", passed);
    }
    
    // Test 5: Enqueue adds packet
    {
        Node node(0);
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        node.enqueuePacket(pkt);
        bool passed = node.hasPackets();
        TestFramework::reportResult("Node enqueue adds packet", passed);
    }
    
    // Test 6: Dequeue returns packet
    {
        Node node(0);
        Packet pkt(1, 0, 1, 100, 5, 0.0);
        node.enqueuePacket(pkt);
        Packet dequeued = node.dequeuePacket();
        bool passed = (dequeued.id == 1 && dequeued.priority == 5);
        TestFramework::reportResult("Node dequeue returns packet", passed);
    }
    
    // Test 7: Priority queue ordering
    {
        Node node(0);
        Packet lowPriority(1, 0, 1, 100, 1, 0.0);
        Packet highPriority(2, 0, 1, 100, 10, 0.0);
        node.enqueuePacket(lowPriority);
        node.enqueuePacket(highPriority);
        Packet first = node.dequeuePacket();
        bool passed = (first.id == 2); // Higher priority first
        TestFramework::reportResult("Node priority queue ordering", passed);
    }
    
    // Test 8: Clear queue
    {
        Node node(0);
        node.enqueuePacket(Packet(1, 0, 1, 100, 1, 0.0));
        node.enqueuePacket(Packet(2, 0, 1, 100, 1, 0.0));
        node.clearQueue();
        bool passed = !node.hasPackets();
        TestFramework::reportResult("Node clearQueue works", passed);
    }
    
    // Test 9: Max queue size
    {
        Node node(0);
        bool passed = (node.getMaxQueueSize() == MAX_QUEUE_SIZE);
        TestFramework::reportResult("Node max queue size set", passed);
    }
    
    // Test 10: Queue full detection
    {
        Node node(0);
        node.setMaxQueueSize(2);
        node.enqueuePacket(Packet(1, 0, 1, 100, 1, 0.0));
        node.enqueuePacket(Packet(2, 0, 1, 100, 1, 0.0));
        bool passed = node.isQueueFull();
        TestFramework::reportResult("Node queue full detection", passed);
    }
    
    // Test 11: Buffer overflow handling
    {
        Node node(0);
        node.setMaxQueueSize(1);
        bool first = node.enqueuePacket(Packet(1, 0, 1, 100, 1, 0.0));
        bool second = node.enqueuePacket(Packet(2, 0, 1, 100, 1, 0.0));
        bool passed = first && !second;
        TestFramework::reportResult("Node buffer overflow handling", passed);
    }
    
    // Test 12: Packets dropped count
    {
        Node node(0);
        node.setMaxQueueSize(1);
        node.enqueuePacket(Packet(1, 0, 1, 100, 1, 0.0));
        node.enqueuePacket(Packet(2, 0, 1, 100, 1, 0.0));
        node.enqueuePacket(Packet(3, 0, 1, 100, 1, 0.0));
        bool passed = (node.getPacketsDroppedDueToOverflow() == 2);
        TestFramework::reportResult("Node tracks dropped packets", passed);
    }
    
    // Test 13: Available queue space
    {
        Node node(0);
        node.setMaxQueueSize(5);
        node.enqueuePacket(Packet(1, 0, 1, 100, 1, 0.0));
        node.enqueuePacket(Packet(2, 0, 1, 100, 1, 0.0));
        bool passed = (node.getAvailableQueueSpace() == 3);
        TestFramework::reportResult("Node available queue space", passed);
    }
    
    // Test 14: Routing table operations
    {
        Node node(0);
        node.routingTable[1] = {2, 3};
        node.routingTable[2] = {1};
        bool passed = (node.routingTable[1].size() == 2 && 
                       node.routingTable[2].size() == 1);
        TestFramework::reportResult("Node routing table storage", passed);
    }
    
    // Test 15: Get next hop returns correct value
    {
        Node node(0);
        node.routingTable[1] = {5};
        int nextHop = node.getNextHopForDestination(1);
        bool passed = (nextHop == 5);
        TestFramework::reportResult("Node getNextHop single path", passed);
    }
    
    // Test 16: Get next hop round robin
    {
        Node node(0);
        node.routingTable[1] = {2, 3, 4};
        int first = node.getNextHopForDestination(1);
        int second = node.getNextHopForDestination(1);
        int third = node.getNextHopForDestination(1);
        int fourth = node.getNextHopForDestination(1);
        bool passed = (first == 2 && second == 3 && third == 4 && fourth == 2);
        TestFramework::reportResult("Node getNextHop round robin", passed);
    }
    
    // Test 17: Get next hop no route
    {
        Node node(0);
        int nextHop = node.getNextHopForDestination(99);
        bool passed = (nextHop == -1);
        TestFramework::reportResult("Node getNextHop no route", passed);
    }
    
    // Test 18: Pending ACK management
    {
        Node node(0);
        node.addPendingAck(1, 100.0);
        bool hasBefore = node.hasPendingAck(1);
        node.removePendingAck(1);
        bool hasAfter = node.hasPendingAck(1);
        bool passed = hasBefore && !hasAfter;
        TestFramework::reportResult("Node pending ACK management", passed);
    }
    
    // Test 19: Get timed out packets
    {
        Node node(0);
        node.addPendingAck(1, 50.0);
        node.addPendingAck(2, 100.0);
        node.addPendingAck(3, 150.0);
        auto timedOut = node.getTimedOutPackets(75.0);
        bool passed = (timedOut.size() == 1 && timedOut[0] == 1);
        TestFramework::reportResult("Node get timed out packets", passed);
    }
    
    // Test 20: Reset statistics
    {
        Node node(0);
        node.setMaxQueueSize(1);
        node.enqueuePacket(Packet(1, 0, 1, 100, 1, 0.0));
        node.enqueuePacket(Packet(2, 0, 1, 100, 1, 0.0)); // Will be dropped
        node.resetStatistics();
        bool passed = (node.getPacketsDroppedDueToOverflow() == 0);
        TestFramework::reportResult("Node reset statistics", passed);
    }
}

