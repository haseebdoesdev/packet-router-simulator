// src/PacketSetup.cpp
#include "PacketSetup.h"
#include "InputUtils.h"
#include <iostream>
#include <random>

namespace PacketSetup {

void generatePackets(Simulator& simulator) {
    std::cout << "\n--- Generate Packets ---\n";
    
    bool done = false;
    while (!done) {
        std::cout << "\n┌────────────────────────────────┐\n";
        std::cout << "│     PACKET GENERATION          │\n";
        std::cout << "├────────────────────────────────┤\n";
        std::cout << "│ 1. Generate Single Packet      │\n";
        std::cout << "│ 2. Generate Random Packets     │\n";
        std::cout << "│ 3. Generate Traffic Pattern    │\n";
        std::cout << "│ 4. Finish                      │\n";
        std::cout << "└────────────────────────────────┘\n";
        
        int choice = InputUtils::getIntInRange("Enter your choice: ", 1, 4);
        
        switch (choice) {
            case 1:
                generateSinglePacket(simulator);
                break;
            case 2: {
                int count = InputUtils::getPositiveInt("Enter the number of packets to generate: ");
                generateRandomPackets(simulator, count);
                break;
            }
            case 3:
                generateTrafficPattern(simulator);
                break;
            case 4:
                done = true;
                break;
        }
    }
}

void generateSinglePacket(Simulator& simulator) {
    int maxNodes = simulator.graph.numNodes;
    
    int source = InputUtils::getNodeId("Enter the source node ID: ", maxNodes);
    int destination = InputUtils::getNodeIdDifferentFrom("Enter the destination node ID: ", maxNodes, source);
    int size = InputUtils::getPositiveInt("Enter the size of the packet (in bytes): ");
    int priority = InputUtils::getInt("Enter the priority of the packet (higher = more priority): ");
    double creationTime = InputUtils::getNonNegativeDouble("Enter the creation time of the packet (in milliseconds): ");
    
    simulator.generatePacket(source, destination, size, priority, creationTime);
    std::cout << "Packet generated and scheduled.\n";
}

void generateRandomPackets(Simulator& simulator, int count) {
    if (simulator.graph.numNodes < 2) {
        std::cout << "Need at least 2 nodes to generate packets.\n";
        return;
    }
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> nodeDist(0, simulator.graph.numNodes - 1);
    std::uniform_int_distribution<> sizeDist(64, 4096);
    std::uniform_int_distribution<> priorityDist(1, 10);
    std::uniform_real_distribution<> timeDist(0.0, 5000.0);
    
    std::cout << "Generating " << count << " random packets...\n";
    
    for (int i = 0; i < count; ++i) {
        int source = nodeDist(gen);
        int destination;
        do {
            destination = nodeDist(gen);
        } while (destination == source);
        
        int size = sizeDist(gen);
        int priority = priorityDist(gen);
        double creationTime = timeDist(gen);
        
        simulator.generatePacket(source, destination, size, priority, creationTime);
    }
    
    std::cout << count << " packets generated and scheduled.\n";
}

void generateTrafficPattern(Simulator& simulator) {
    if (simulator.graph.numNodes < 2) {
        std::cout << "Need at least 2 nodes to generate traffic.\n";
        return;
    }
    
    std::cout << "\n┌────────────────────────────────┐\n";
    std::cout << "│     TRAFFIC PATTERNS           │\n";
    std::cout << "├────────────────────────────────┤\n";
    std::cout << "│ 1. Uniform Traffic             │\n";
    std::cout << "│ 2. Burst Traffic               │\n";
    std::cout << "│ 3. Point-to-Point              │\n";
    std::cout << "│ 4. Cancel                      │\n";
    std::cout << "└────────────────────────────────┘\n";
    
    int choice = InputUtils::getIntInRange("Enter your choice: ", 1, 4);
    
    if (choice == 4) return;
    
    int numPackets = InputUtils::getPositiveInt("Enter the number of packets to generate: ");
    double duration = InputUtils::getPositiveDouble("Enter the duration for traffic generation (ms): ");
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> nodeDist(0, simulator.graph.numNodes - 1);
    std::uniform_int_distribution<> sizeDist(64, 1500);
    std::uniform_int_distribution<> priorityDist(1, 10);
    
    switch (choice) {
        case 1: { // Uniform Traffic
            double interval = duration / numPackets;
            for (int i = 0; i < numPackets; ++i) {
                int source = nodeDist(gen);
                int destination;
                do { destination = nodeDist(gen); } while (destination == source);
                
                simulator.generatePacket(source, destination, sizeDist(gen), 
                                         priorityDist(gen), i * interval);
            }
            std::cout << "Generated " << numPackets << " packets with uniform distribution.\n";
            break;
        }
        case 2: { // Burst Traffic
            int numBursts = InputUtils::getPositiveInt("Enter the number of bursts: ");
            int packetsPerBurst = numPackets / numBursts;
            double burstInterval = duration / numBursts;
            
            for (int b = 0; b < numBursts; ++b) {
                double burstTime = b * burstInterval;
                for (int i = 0; i < packetsPerBurst; ++i) {
                    int source = nodeDist(gen);
                    int destination;
                    do { destination = nodeDist(gen); } while (destination == source);
                    
                    // Add small jitter within burst
                    std::uniform_real_distribution<> jitterDist(0.0, burstInterval * 0.1);
                    double packetTime = burstTime + jitterDist(gen);
                    
                    simulator.generatePacket(source, destination, sizeDist(gen),
                                             priorityDist(gen), packetTime);
                }
            }
            std::cout << "Generated " << numPackets << " packets in " << numBursts << " bursts.\n";
            break;
        }
        case 3: { // Point-to-Point
            int source = InputUtils::getNodeId("Enter the source node: ", simulator.graph.numNodes);
            int destination = InputUtils::getNodeIdDifferentFrom("Enter the destination node: ", 
                                                                  simulator.graph.numNodes, source);
            
            double interval = duration / numPackets;
            for (int i = 0; i < numPackets; ++i) {
                simulator.generatePacket(source, destination, sizeDist(gen),
                                         priorityDist(gen), i * interval);
            }
            std::cout << "Generated " << numPackets << " packets from Node " << source 
                      << " to Node " << destination << ".\n";
            break;
        }
    }
}

} // namespace PacketSetup

