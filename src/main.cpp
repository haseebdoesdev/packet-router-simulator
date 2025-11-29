// src/main.cpp
// Network Packet Routing Simulator - Main Entry Point
// Version 2.0

#include "Simulator.h"
#include "Graph.h"
#include "MenuHandler.h"
#include "TopologySetup.h"
#include "EventSetup.h"
#include "PacketSetup.h"
#include "InputUtils.h"
#include "Constants.h"
#include <iostream>

int main() {
    // Print welcome banner
    MenuHandler::printWelcomeBanner();
    
    // Initialize simulator with default values
    Simulator simulator(0, DEFAULT_SEED, Topology::Regular);
    
    bool exitProgram = false;
    
    while (!exitProgram) {
        MenuHandler::displayMainMenu();
        int mainChoice = InputUtils::getIntInRange("Enter your choice: ", 1, 3);
        
        switch (mainChoice) {
            case 1: {
                // Generate Predefined Topology
                Topology topology = MenuHandler::getTopologyChoice();
                TopologySetup::setupPredefinedTopology(simulator, topology);
                break;
            }
            case 2: {
                // Create Custom Topology
                TopologySetup::setupCustomTopology(simulator);
                break;
            }
            case 3: {
                // Exit
                exitProgram = true;
                break;
            }
            default:
                std::cout << "Invalid choice. Please try again.\n";
                continue;
        }
        
        // If topology was set up, proceed to simulation options
        if (mainChoice == 1 || mainChoice == 2) {
            TopologySetup::confirmAndInitialize(simulator);
            
            bool simulationSetup = true;
            while (simulationSetup) {
                MenuHandler::displaySimulationMenu();
                int simChoice = InputUtils::getIntInRange("Enter your choice: ", 1, 5);
                
                switch (simChoice) {
                    case 1:
                        // Add Events
                        EventSetup::addEvents(simulator);
                        break;
                    case 2:
                        // Generate Packets
                        PacketSetup::generatePackets(simulator);
                        break;
                    case 3:
                        // Run Simulation
                        std::cout << "\n--- Running Simulation ---\n";
                        simulator.run();
                        
                        // Ask if user wants to export results
                        if (InputUtils::getYesNo("Would you like to export the results?")) {
                            simulator.exportMetricsToCSV("simulation_results.csv");
                            simulator.exportTopologyToGraphviz("final_topology.dot");
                        }
                        
                        simulationSetup = false;
                        exitProgram = true;
                        break;
                    case 4: {
                        // Export Topology
                        MenuHandler::displayExportMenu();
                        int exportChoice = InputUtils::getIntInRange("Enter your choice: ", 1, 3);
                        if (exportChoice == 1) {
                            simulator.exportTopologyToGraphviz("network_topology.dot");
                        } else if (exportChoice == 2) {
                            simulator.graph.exportToJSON("network_topology.json");
                        }
                        break;
                    }
                    case 5:
                        // Go Back to Main Menu
                        simulationSetup = false;
                        break;
                    default:
                        std::cout << "Invalid choice. Please try again.\n";
                }
            }
        }
    }
    
    MenuHandler::printGoodbyeMessage();
    return 0;
}
