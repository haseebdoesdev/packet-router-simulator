// src/TopologySetup.cpp
#include "TopologySetup.h"
#include "InputUtils.h"
#include "Constants.h"
#include <iostream>

namespace TopologySetup {

int getNodeCount(Topology topology) {
    int minNodes = (topology == Topology::Ring) ? MIN_RING_NODES : MIN_NETWORK_NODES;
    std::string prompt = "Enter the number of nodes (minimum " + std::to_string(minNodes) + "): ";
    
    int numNodes;
    while (true) {
        numNodes = InputUtils::getPositiveInt(prompt);
        if (numNodes >= minNodes) {
            break;
        }
        std::cout << "Number of nodes must be at least " << minNodes << " for this topology.\n";
    }
    return numNodes;
}

void setupPredefinedTopology(Simulator& simulator, Topology topology) {
    std::string topoName = Graph::topologyToString(topology);
    std::cout << "\nSetting up " << topoName << " Topology...\n";
    
    int numNodes = getNodeCount(topology);
    simulator = Simulator(numNodes, DEFAULT_SEED, topology);
    
    std::cout << "Predefined " << topoName << " Topology has been set up with " 
              << numNodes << " nodes.\n";
}

void setupCustomTopology(Simulator& simulator) {
    std::cout << "\n┌────────────────────────────────┐\n";
    std::cout << "│     CUSTOM NETWORK SETUP       │\n";
    std::cout << "└────────────────────────────────┘\n";
    
    int numNodes = InputUtils::getPositiveInt("Enter the number of nodes in the network: ");
    simulator = Simulator(numNodes, DEFAULT_SEED, Topology::Regular);
    std::cout << "Initialized network with " << numNodes << " nodes.\n";

    bool done = false;
    while (!done) {
        std::cout << "\n┌────────────────────────────────┐\n";
        std::cout << "│     LINK MANAGEMENT            │\n";
        std::cout << "├────────────────────────────────┤\n";
        std::cout << "│ 1. Add a Link                  │\n";
        std::cout << "│ 2. Remove a Link               │\n";
        std::cout << "│ 3. Finish Setup                │\n";
        std::cout << "└────────────────────────────────┘\n";
        
        int choice = InputUtils::getIntInRange("Enter your choice: ", 1, 3);
        
        switch (choice) {
            case 1:
                addLinkInteractively(simulator);
                break;
            case 2:
                removeLinkInteractively(simulator);
                break;
            case 3:
                done = true;
                break;
        }
    }
}

void addLinkInteractively(Simulator& simulator) {
    std::cout << "\n--- Add a Link ---\n";
    
    int maxNodes = simulator.graph.numNodes;
    std::string fromPrompt = "Enter the ID of the first node (0 to " + std::to_string(maxNodes - 1) + "): ";
    int from = InputUtils::getNodeId(fromPrompt, maxNodes);
    
    std::string toPrompt = "Enter the ID of the second node (0 to " + std::to_string(maxNodes - 1) + "): ";
    int to = InputUtils::getNodeIdDifferentFrom(toPrompt, maxNodes, from);
    
    double bandwidth = InputUtils::getPositiveDouble("Enter the bandwidth of the link (Mbps): ");
    double latency = InputUtils::getNonNegativeDouble("Enter the latency of the link (ms): ");
    double lossProb = InputUtils::getProbability("Enter the loss probability of the link (0 to 1): ");
    
    simulator.graph.addLink(from, to, bandwidth, latency, lossProb);
    std::cout << "Link added between Node " << from << " and Node " << to << ".\n";
}

void removeLinkInteractively(Simulator& simulator) {
    std::cout << "\n--- Remove a Link ---\n";
    
    int maxNodes = simulator.graph.numNodes;
    std::string fromPrompt = "Enter the ID of the first node (0 to " + std::to_string(maxNodes - 1) + "): ";
    int from = InputUtils::getNodeId(fromPrompt, maxNodes);
    
    std::string toPrompt = "Enter the ID of the second node (0 to " + std::to_string(maxNodes - 1) + "): ";
    int to = InputUtils::getNodeIdDifferentFrom(toPrompt, maxNodes, from);
    
    bool removed = simulator.graph.removeLink(from, to);
    if (removed) {
        std::cout << "Link removed between Node " << from << " and Node " << to << ".\n";
    } else {
        std::cout << "No existing link found between Node " << from << " and Node " << to << ".\n";
    }
}

void confirmAndInitialize(Simulator& simulator) {
    std::cout << "\n--- Confirm Network Setup ---\n";
    simulator.printNetworkTopology();
    std::cout << "Initializing routing tables...\n";
    simulator.initializeRoutingTables();
    simulator.printRoutingTables();
    std::cout << "Routing tables initialized.\n";
}

} // namespace TopologySetup

