// src/MenuHandler.cpp
#include "MenuHandler.h"
#include "InputUtils.h"
#include "TopologySetup.h"
#include "EventSetup.h"
#include "PacketSetup.h"
#include <iostream>
#include <iomanip>

namespace MenuHandler {

void printWelcomeBanner() {
    std::cout << "\n";
    std::cout << "+==============================================================+\n";
    std::cout << "|                                                              |\n";
    std::cout << "|            NETWORK PACKET ROUTING SIMULATOR                  |\n";
    std::cout << "|                      Version 2.0                             |\n";
    std::cout << "|                                                              |\n";
    std::cout << "|  Features:                                                   |\n";
    std::cout << "|  * Multiple network topologies (Mesh, Star, Ring, Bus)       |\n";
    std::cout << "|  * Multi-path routing with load balancing                    |\n";
    std::cout << "|  * Packet fragmentation and reassembly                       |\n";
    std::cout << "|  * Congestion control and buffer management                  |\n";
    std::cout << "|  * Link/Node failure and recovery simulation                 |\n";
    std::cout << "|  * Packet retransmission support                             |\n";
    std::cout << "|  * Detailed performance metrics                              |\n";
    std::cout << "|                                                              |\n";
    std::cout << "+==============================================================+\n";
    std::cout << "\n";
}

void displayMainMenu() {
    std::cout << "\n+--------------------------------+\n";
    std::cout << "|         MAIN MENU              |\n";
    std::cout << "+--------------------------------+\n";
    std::cout << "| 1. Generate Predefined Topology|\n";
    std::cout << "| 2. Create Custom Topology      |\n";
    std::cout << "| 3. Exit                        |\n";
    std::cout << "+--------------------------------+\n";
}

void displayTopologyMenu() {
    std::cout << "\n+--------------------------------+\n";
    std::cout << "|     SELECT TOPOLOGY            |\n";
    std::cout << "+--------------------------------+\n";
    std::cout << "| 1. Bus Topology                |\n";
    std::cout << "| 2. Star Topology               |\n";
    std::cout << "| 3. Ring Topology               |\n";
    std::cout << "| 4. Mesh Topology               |\n";
    std::cout << "| 5. Random Topology             |\n";
    std::cout << "+--------------------------------+\n";
}

void displaySimulationMenu() {
    std::cout << "\n+--------------------------------+\n";
    std::cout << "|     SIMULATION OPTIONS         |\n";
    std::cout << "+--------------------------------+\n";
    std::cout << "| 1. Add Events                  |\n";
    std::cout << "| 2. Generate Packets            |\n";
    std::cout << "| 3. Run Simulation              |\n";
    std::cout << "| 4. Export Topology             |\n";
    std::cout << "| 5. Go Back to Main Menu        |\n";
    std::cout << "+--------------------------------+\n";
}

void displayEventTypeMenu() {
    std::cout << "\n+--------------------------------+\n";
    std::cout << "|     SELECT EVENT TYPE          |\n";
    std::cout << "+--------------------------------+\n";
    std::cout << "| 1. Link Failure                |\n";
    std::cout << "| 2. Link Recovery               |\n";
    std::cout << "| 3. Node Failure                |\n";
    std::cout << "| 4. Node Recovery               |\n";
    std::cout << "| 5. Finish Adding Events        |\n";
    std::cout << "+--------------------------------+\n";
}

void displayExportMenu() {
    std::cout << "\n+--------------------------------+\n";
    std::cout << "|     EXPORT OPTIONS             |\n";
    std::cout << "+--------------------------------+\n";
    std::cout << "| 1. Export to Graphviz (.dot)   |\n";
    std::cout << "| 2. Export to JSON              |\n";
    std::cout << "| 3. Cancel                      |\n";
    std::cout << "+--------------------------------+\n";
}

Topology getTopologyChoice() {
    displayTopologyMenu();
    int choice = InputUtils::getIntInRange("Enter your choice: ", 1, 5);
    
    switch (choice) {
        case 1: return Topology::Bus;
        case 2: return Topology::Star;
        case 3: return Topology::Ring;
        case 4: return Topology::Mesh;
        case 5: return Topology::Random;
        default: return Topology::Regular;
    }
}

bool processMainMenuChoice(int choice, Simulator& simulator) {
    switch (choice) {
        case 1: {
            Topology topology = getTopologyChoice();
            TopologySetup::setupPredefinedTopology(simulator, topology);
            return true;
        }
        case 2: {
            TopologySetup::setupCustomTopology(simulator);
            return true;
        }
        case 3: {
            return false; // Exit
        }
        default:
            std::cout << "Invalid choice. Please try again.\n";
            return true;
    }
}

bool processSimulationMenuChoice(int choice, Simulator& simulator) {
    switch (choice) {
        case 1:
            EventSetup::addEvents(simulator);
            return true;
        case 2:
            PacketSetup::generatePackets(simulator);
            return true;
        case 3:
            std::cout << "\n--- Running Simulation ---\n";
            simulator.run();
            return false; // Exit after simulation
        case 4: {
            displayExportMenu();
            int exportChoice = InputUtils::getIntInRange("Enter your choice: ", 1, 3);
            if (exportChoice == 1) {
                simulator.exportTopologyToGraphviz("network_topology.dot");
            } else if (exportChoice == 2) {
                simulator.graph.exportToJSON("network_topology.json");
            }
            return true;
        }
        case 5:
            return false; // Go back
        default:
            std::cout << "Invalid choice. Please try again.\n";
            return true;
    }
}

void printGoodbyeMessage() {
    std::cout << "\n";
    std::cout << "+==============================================================+\n";
    std::cout << "|                                                              |\n";
    std::cout << "|     Thank you for using Network Packet Routing Simulator!   |\n";
    std::cout << "|                        Goodbye!                              |\n";
    std::cout << "|                                                              |\n";
    std::cout << "+==============================================================+\n";
    std::cout << "\n";
}

} // namespace MenuHandler

