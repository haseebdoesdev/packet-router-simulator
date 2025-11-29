// tests/test_graph.cpp
// Unit tests for Graph class

#include "Graph.h"
#include "Constants.h"
#include <iostream>
#include <cmath>

// External test framework functions
namespace TestFramework {
    extern void reportResult(const std::string& testName, bool passed);
}

void runGraphTests() {
    // Test 1: Constructor creates nodes
    {
        Graph g(5);
        bool passed = (g.numNodes == 5 && g.nodes.size() == 5);
        TestFramework::reportResult("Graph constructor creates nodes", passed);
    }
    
    // Test 2: Mesh topology creates correct links
    {
        Graph g(4, Topology::Mesh);
        // Mesh with 4 nodes should have 4*3/2 = 6 links
        bool passed = (g.links.size() == 6);
        TestFramework::reportResult("Graph mesh topology link count", passed);
    }
    
    // Test 3: Star topology creates correct links
    {
        Graph g(5, Topology::Star);
        // Star with 5 nodes should have 4 links (all to center)
        bool passed = (g.links.size() == 4);
        TestFramework::reportResult("Graph star topology link count", passed);
    }
    
    // Test 4: Ring topology creates correct links
    {
        Graph g(5, Topology::Ring);
        // Ring with 5 nodes should have 5 links
        bool passed = (g.links.size() == 5);
        TestFramework::reportResult("Graph ring topology link count", passed);
    }
    
    // Test 5: Bus topology creates correct links
    {
        Graph g(5, Topology::Bus);
        // Bus with 5 nodes should have 4 links
        bool passed = (g.links.size() == 4);
        TestFramework::reportResult("Graph bus topology link count", passed);
    }
    
    // Test 6: Add link works
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        bool passed = (g.links.size() == 1);
        TestFramework::reportResult("Graph addLink creates link", passed);
    }
    
    // Test 7: Add link updates adjacency list
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        bool passed = (g.adjList[0].size() == 1 && g.adjList[1].size() == 1);
        TestFramework::reportResult("Graph addLink updates adjacency", passed);
    }
    
    // Test 8: Add link updates neighbors
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        bool hasNeighbor0 = false, hasNeighbor1 = false;
        for (int n : g.nodes[0].neighbors) if (n == 1) hasNeighbor0 = true;
        for (int n : g.nodes[1].neighbors) if (n == 0) hasNeighbor1 = true;
        bool passed = hasNeighbor0 && hasNeighbor1;
        TestFramework::reportResult("Graph addLink updates neighbors", passed);
    }
    
    // Test 9: Find link works
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        Link* found = g.findLink(0, 1);
        bool passed = (found != nullptr && std::abs(found->bandwidth - 1000.0) < 0.001);
        TestFramework::reportResult("Graph findLink works", passed);
    }
    
    // Test 10: Find link returns nullptr for non-existent
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        Link* notFound = g.findLink(1, 2);
        bool passed = (notFound == nullptr);
        TestFramework::reportResult("Graph findLink returns nullptr", passed);
    }
    
    // Test 11: Find link works in reverse direction
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        Link* found = g.findLink(1, 0);
        bool passed = (found != nullptr);
        TestFramework::reportResult("Graph findLink bidirectional", passed);
    }
    
    // Test 12: Remove link works
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        g.addLink(1, 2, 1000.0, 10.0, 0.05);
        bool removed = g.removeLink(0, 1);
        bool passed = removed && (g.links.size() == 1);
        TestFramework::reportResult("Graph removeLink works", passed);
    }
    
    // Test 13: Remove link updates adjacency
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        g.removeLink(0, 1);
        bool passed = (g.adjList[0].empty() && g.adjList[1].empty());
        TestFramework::reportResult("Graph removeLink updates adjacency", passed);
    }
    
    // Test 14: Remove link updates neighbors
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        g.removeLink(0, 1);
        bool passed = (g.nodes[0].neighbors.empty() && g.nodes[1].neighbors.empty());
        TestFramework::reportResult("Graph removeLink updates neighbors", passed);
    }
    
    // Test 15: Remove non-existent link returns false
    {
        Graph g(3);
        g.addLink(0, 1, 1000.0, 10.0, 0.05);
        bool removed = g.removeLink(1, 2);
        bool passed = !removed;
        TestFramework::reportResult("Graph removeLink non-existent", passed);
    }
    
    // Test 16: Node access methods work
    {
        Graph g(3);
        g.getNode(0).setActive(false);
        bool passed = !g.getNode(0).isActive();
        TestFramework::reportResult("Graph getNode works", passed);
    }
    
    // Test 17: Topology to string conversion
    {
        bool passed = (Graph::topologyToString(Topology::Mesh) == "Mesh" &&
                       Graph::topologyToString(Topology::Star) == "Star" &&
                       Graph::topologyToString(Topology::Ring) == "Ring");
        TestFramework::reportResult("Graph topologyToString", passed);
    }
    
    // Test 18: String to topology conversion
    {
        bool passed = (Graph::stringToTopology("Mesh") == Topology::Mesh &&
                       Graph::stringToTopology("Star") == Topology::Star &&
                       Graph::stringToTopology("Unknown") == Topology::Regular);
        TestFramework::reportResult("Graph stringToTopology", passed);
    }
    
    // Test 19: Random topology has at least minimum connectivity
    {
        Graph g(5, Topology::Random);
        // Random should have at least n-1 links for connectivity
        bool passed = (g.links.size() >= 4);
        TestFramework::reportResult("Graph random topology connectivity", passed);
    }
    
    // Test 20: Getters return correct values
    {
        Graph g(5, Topology::Mesh);
        bool passed = (g.getNumNodes() == 5 && 
                       g.getNodes().size() == 5 &&
                       g.getLinks().size() == 10);
        TestFramework::reportResult("Graph getters work", passed);
    }
}

