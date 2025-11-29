// tests/test_routing.cpp
// Unit tests for routing functionality in Simulator

#include "Simulator.h"
#include "Constants.h"
#include <iostream>
#include <cmath>

// External test framework functions
namespace TestFramework {
    extern void reportResult(const std::string& testName, bool passed);
}

void runRoutingTests() {
    // Test 1: Routing table initialization
    {
        Simulator sim(4, 42, Topology::Mesh);
        sim.initializeRoutingTables();
        // Check that all nodes have routing entries
        bool allHaveRoutes = true;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (i != j && sim.graph.nodes[i].routingTable[j].empty()) {
                    allHaveRoutes = false;
                }
            }
        }
        TestFramework::reportResult("Routing tables initialized", allHaveRoutes);
    }
    
    // Test 2: Direct neighbor is next hop
    {
        Simulator sim(3, 42, Topology::Regular);
        sim.graph.addLink(0, 1, 100.0, 10.0, 0.0);
        sim.graph.addLink(1, 2, 100.0, 10.0, 0.0);
        sim.initializeRoutingTables();
        
        int nextHop = sim.graph.nodes[0].getNextHopForDestination(1);
        TestFramework::reportResult("Direct neighbor is next hop", nextHop == 1);
    }
    
    // Test 3: Shortest path selection
    {
        Simulator sim(4, 42, Topology::Regular);
        // Create a network where 0->2 via 1 is shorter than 0->2 via 3
        sim.graph.addLink(0, 1, 100.0, 10.0, 0.0);  // Latency 10
        sim.graph.addLink(1, 2, 100.0, 10.0, 0.0);  // Latency 10
        sim.graph.addLink(0, 3, 100.0, 50.0, 0.0);  // Latency 50
        sim.graph.addLink(3, 2, 100.0, 50.0, 0.0);  // Latency 50
        sim.initializeRoutingTables();
        
        // From 0 to 2, should go via 1 (total: 20) not via 3 (total: 100)
        int nextHop = sim.graph.nodes[0].getNextHopForDestination(2);
        TestFramework::reportResult("Shortest path selected", nextHop == 1);
    }
    
    // Test 4: Multi-path routing (equal cost paths)
    {
        Simulator sim(4, 42, Topology::Regular);
        // Create diamond topology with equal cost paths
        sim.graph.addLink(0, 1, 100.0, 10.0, 0.0);
        sim.graph.addLink(0, 2, 100.0, 10.0, 0.0);
        sim.graph.addLink(1, 3, 100.0, 10.0, 0.0);
        sim.graph.addLink(2, 3, 100.0, 10.0, 0.0);
        sim.initializeRoutingTables();
        
        // From 0 to 3, should have multiple next hops (both 1 and 2)
        auto& nextHops = sim.graph.nodes[0].routingTable[3];
        bool passed = (nextHops.size() >= 2);
        TestFramework::reportResult("Multi-path equal cost", passed);
    }
    
    // Test 5: Load balancing works
    {
        Simulator sim(4, 42, Topology::Regular);
        sim.graph.addLink(0, 1, 100.0, 10.0, 0.0);
        sim.graph.addLink(0, 2, 100.0, 10.0, 0.0);
        sim.graph.addLink(1, 3, 100.0, 10.0, 0.0);
        sim.graph.addLink(2, 3, 100.0, 10.0, 0.0);
        sim.initializeRoutingTables();
        
        // Get multiple next hops and verify round-robin
        int hop1 = sim.graph.nodes[0].getNextHopForDestination(3);
        int hop2 = sim.graph.nodes[0].getNextHopForDestination(3);
        bool passed = (hop1 != hop2); // Should alternate
        TestFramework::reportResult("Load balancing alternates", passed);
    }
    
    // Test 6: Unreachable node has no route
    {
        Simulator sim(4, 42, Topology::Regular);
        sim.graph.addLink(0, 1, 100.0, 10.0, 0.0);
        sim.graph.addLink(2, 3, 100.0, 10.0, 0.0);
        // 0-1 and 2-3 are disconnected
        sim.initializeRoutingTables();
        
        int nextHop = sim.graph.nodes[0].getNextHopForDestination(2);
        TestFramework::reportResult("Unreachable has no route", nextHop == -1);
    }
    
    // Test 7: Inactive node excluded from routing
    {
        Simulator sim(3, 42, Topology::Regular);
        sim.graph.addLink(0, 1, 100.0, 10.0, 0.0);
        sim.graph.addLink(1, 2, 100.0, 10.0, 0.0);
        sim.graph.nodes[1].setActive(false);
        sim.graph.nodes[1].active = false;
        sim.initializeRoutingTables();
        
        int nextHop = sim.graph.nodes[0].getNextHopForDestination(2);
        TestFramework::reportResult("Inactive node excluded", nextHop == -1);
    }
    
    // Test 8: Routing updates after link failure
    {
        Simulator sim(4, 42, Topology::Regular);
        sim.graph.addLink(0, 1, 100.0, 10.0, 0.0);
        sim.graph.addLink(1, 3, 100.0, 10.0, 0.0);
        sim.graph.addLink(0, 2, 100.0, 20.0, 0.0);
        sim.graph.addLink(2, 3, 100.0, 20.0, 0.0);
        sim.initializeRoutingTables();
        
        // Initially should route via 1 (shorter path)
        int hopBefore = sim.graph.nodes[0].getNextHopForDestination(3);
        
        // Remove link 0-1
        sim.graph.removeLink(0, 1);
        sim.updateRoutingFromNodes({0, 1});
        
        // Now should route via 2
        int hopAfter = sim.graph.nodes[0].getNextHopForDestination(3);
        
        bool passed = (hopBefore == 1 && hopAfter == 2);
        TestFramework::reportResult("Routing updates after failure", passed);
    }
    
    // Test 9: Routing memo is cleared on update
    {
        Simulator sim(3, 42, Topology::Regular);
        sim.graph.addLink(0, 1, 100.0, 10.0, 0.0);
        sim.graph.addLink(1, 2, 100.0, 10.0, 0.0);
        sim.initializeRoutingTables();
        
        // Routing memo should be clear after init
        bool passed = sim.routingMemo.empty();
        TestFramework::reportResult("Routing memo cleared", passed);
    }
    
    // Test 10: Self-routing returns empty
    {
        Simulator sim(3, 42, Topology::Mesh);
        sim.initializeRoutingTables();
        
        bool passed = sim.graph.nodes[0].routingTable[0].empty();
        TestFramework::reportResult("Self-routing is empty", passed);
    }
    
    // Test 11: Star topology routing through center
    {
        Simulator sim(5, 42, Topology::Star);
        sim.initializeRoutingTables();
        
        // From node 1 to node 2, should go through center (node 0)
        int nextHop = sim.graph.nodes[1].getNextHopForDestination(2);
        TestFramework::reportResult("Star routes through center", nextHop == 0);
    }
    
    // Test 12: Ring topology has two paths
    {
        Simulator sim(4, 42, Topology::Ring);
        sim.initializeRoutingTables();
        
        // In a ring of 4, from 0 to 2 there are two equal-length paths
        auto& nextHops = sim.graph.nodes[0].routingTable[2];
        // Paths: 0->1->2 and 0->3->2
        bool passed = (nextHops.size() == 2);
        TestFramework::reportResult("Ring has two equal paths", passed);
    }
    
    // Test 13: Packet generation schedules arrival
    {
        Simulator sim(3, 42, Topology::Mesh);
        sim.initializeRoutingTables();
        sim.generatePacket(0, 2, 100, 5, 0.0);
        
        bool passed = !sim.eventQueue.empty();
        TestFramework::reportResult("Packet generation schedules event", passed);
    }
    
    // Test 14: Simulator reset clears state
    {
        Simulator sim(3, 42, Topology::Mesh);
        sim.initializeRoutingTables();
        sim.generatePacket(0, 2, 100, 5, 0.0);
        sim.totalPacketsGenerated = 10;
        sim.reset();
        
        bool passed = (sim.eventQueue.empty() && 
                       sim.totalPacketsGenerated == 0 &&
                       sim.currentTime == 0.0);
        TestFramework::reportResult("Simulator reset clears state", passed);
    }
    
    // Test 15: Performance metrics calculation
    {
        Simulator sim(3, 42, Topology::Mesh);
        sim.totalPacketsGenerated = 100;
        sim.totalPacketsDelivered = 95;
        sim.totalPacketsLost = 5;
        sim.sumOfEndToEndDelays = 950.0;
        
        double avgDelay = sim.calculateAverageDelay();
        double lossRate = sim.calculatePacketLossRate();
        
        bool passed = (std::abs(avgDelay - 10.0) < 0.001 && 
                       std::abs(lossRate - 5.0) < 0.001);
        TestFramework::reportResult("Performance metrics calculation", passed);
    }
}

