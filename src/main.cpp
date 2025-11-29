// src/main.cpp
#include "Simulator.h"
#include "Graph.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;

void displayMainMenu();
int getUserChoice(int min, int max);
Topology getTopologyChoice();
void setupPredefinedTopology(Simulator& simulator, Topology topology);
void setupCustomTopology(Simulator& simulator);
void addLinkInteractively(Simulator& simulator);
void removeLinkInteractively(Simulator& simulator);
void addEvents(Simulator& simulator);
void generatePackets(Simulator& simulator);
void confirmAndInitialize(Simulator& simulator);
void runSimulation(Simulator& simulator);

int main() {
    cout << "=== Network Simulator ===\n";
    unsigned int seed = 42;
    Simulator simulator(0, seed, Topology::Regular);
    bool exitProgram = false;
    while (!exitProgram) {
        displayMainMenu();
        cout << "Enter your choice: ";
        int mainChoice = getUserChoice(1, 3);

        switch (mainChoice) {
        case 1: {
            Topology topology = getTopologyChoice();
            setupPredefinedTopology(simulator, topology);
            break;
        }
        case 2: {
            setupCustomTopology(simulator);
            break;
        }
        case 3: {
            exitProgram = true;
            break;
        }
        default:
            cout << "Invalid choice. Please try again.\n";
        }

        if (mainChoice == 1 || mainChoice == 2) {
            confirmAndInitialize(simulator);
            bool simulationSetup = false;
            while (!simulationSetup) {
                cout << "\nDo you want to (1) Add Events, (2) Generate Packets, (3) Run Simulation, or (4) Go Back to Main Menu?\n";
                cout << "Enter your choice: ";
                int simChoice = getUserChoice(1, 4);
                switch (simChoice) {
                case 1:
                    addEvents(simulator);
                    break;
                case 2:
                    generatePackets(simulator);
                    break;
                case 3:
                    runSimulation(simulator);
                    simulationSetup = true;
                    exitProgram = true;
                    break;
                case 4:
                    simulationSetup = true;
                    break;
                default:
                    cout << "Invalid choice. Please try again.\n";
                }
            }
        }
    }

    cout << "Exiting Network Simulator. Goodbye!\n";
    return 0;
}

void displayMainMenu() {
    cout << "\n--- Main Menu ---\n";
    cout << "1. Generate Predefined Network Topology\n";
    cout << "2. Create Custom Network Topology\n";
    cout << "3. Exit\n";
}

int getUserChoice(int min, int max) {
    int choice;
    while (true) {
        cin >> choice;
        if (cin.fail() || choice < min || choice > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between " << min << " and " << max << ": ";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
    }
}

Topology getTopologyChoice() {
    cout << "\nSelect a Network Topology:\n";
    cout << "1. Bus\n";
    cout << "2. Star\n";
    cout << "3. Ring\n";
    cout << "4. Mesh\n";
    cout << "5. Random\n";
    cout << "Enter your choice: ";
    int topoChoice = getUserChoice(1, 5);
    switch (topoChoice) {
    case 1:
        return Topology::Bus;
    case 2:
        return Topology::Star;
    case 3:
        return Topology::Ring;
    case 4:
        return Topology::Mesh;
    case 5:
        return Topology::Random;
    default:
        return Topology::Regular;
    }
}

void setupPredefinedTopology(Simulator& simulator, Topology topology) {
    cout << "\nSetting up " << (topology == Topology::Bus ? "Bus" :
        topology == Topology::Star ? "Star" :
        topology == Topology::Ring ? "Ring" :
        topology == Topology::Random ? "Random" :
        "Mesh") << " Topology...\n";

    int numNodes;
    if (topology == Topology::Ring) {
        while (true) {
            cout << "Enter the number of nodes (minimum 3 for Ring topology): ";
            cin >> numNodes;
            if (cin.fail() || numNodes < 3) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid number of nodes. Please enter an integer >= 3.\n";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }
    }
    else {
        while (true) {
            cout << "Enter the number of nodes (minimum 2): ";
            cin >> numNodes;
            if (cin.fail() || numNodes < 2) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid number of nodes. Please enter an integer >= 2.\n";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }
    }

    simulator = Simulator(numNodes, 42, topology);
    cout << "Predefined " << (topology == Topology::Bus ? "Bus" :
        topology == Topology::Star ? "Star" :
        topology == Topology::Ring ? "Ring" :
        topology == Topology::Random ? "Random" :
        "Mesh") << " Topology has been set up with " << numNodes << " nodes.\n";
}

void setupCustomTopology(Simulator& simulator) {
    cout << "\n--- Custom Network Setup ---\n";
    cout << "Enter the number of nodes in the network: ";
    int numNodes;
    while (true) {
        cin >> numNodes;
        if (cin.fail() || numNodes <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a positive integer for the number of nodes: ";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    simulator = Simulator(numNodes, 42, Topology::Regular);
    cout << "Initialized network with " << numNodes << " nodes in Regular Topology.\n";

    bool done = false;
    while (!done) {
        cout << "\nDo you want to (1) Add a Link, (2) Remove a Link, or (3) Finish Setup?\n";
        cout << "Enter your choice: ";
        int choice = getUserChoice(1, 3);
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
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    }
}

void addLinkInteractively(Simulator& simulator) {
    cout << "\n--- Add a Link ---\n";
    int from, to;
    double bandwidth, latency, lossProb;

    while (true) {
        cout << "Enter the ID of the first node (0 to " << simulator.graph.numNodes - 1 << "): ";
        cin >> from;
        if (cin.fail() || from < 0 || from >= simulator.graph.numNodes) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid node ID. Please try again.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    while (true) {
        cout << "Enter the ID of the second node (0 to " << simulator.graph.numNodes - 1 << "): ";
        cin >> to;
        if (cin.fail() || to < 0 || to >= simulator.graph.numNodes || to == from) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid node ID. Please ensure it's different from the first node and within range.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    while (true) {
        cout << "Enter the bandwidth of the link (Mbps): ";
        cin >> bandwidth;
        if (cin.fail() || bandwidth <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid bandwidth. Please enter a positive number.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    while (true) {
        cout << "Enter the latency of the link (ms): ";
        cin >> latency;
        if (cin.fail() || latency < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid latency. Please enter a non-negative number.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    while (true) {
        cout << "Enter the loss probability of the link (0 to 1): ";
        cin >> lossProb;
        if (cin.fail() || lossProb < 0 || lossProb > 1) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid loss probability. Please enter a number between 0 and 1.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    simulator.graph.addLink(from, to, bandwidth, latency, lossProb);
    cout << "Link added between Node " << from << " and Node " << to << ".\n";
}

void removeLinkInteractively(Simulator& simulator) {
    cout << "\n--- Remove a Link ---\n";
    int from, to;

    while (true) {
        cout << "Enter the ID of the first node (0 to " << simulator.graph.numNodes - 1 << "): ";
        cin >> from;
        if (cin.fail() || from < 0 || from >= simulator.graph.numNodes) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid node ID. Please try again.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    while (true) {
        cout << "Enter the ID of the second node (0 to " << simulator.graph.numNodes - 1 << "): ";
        cin >> to;
        if (cin.fail() || to < 0 || to >= simulator.graph.numNodes || to == from) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid node ID. Please ensure it's different from the first node and within range.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    bool removed = simulator.graph.removeLink(from, to);
    if (removed) {
        cout << "Link removed between Node " << from << " and Node " << to << ".\n";
    }
    else {
        cout << "No existing link found between Node " << from << " and Node " << to << ".\n";
    }
}

void confirmAndInitialize(Simulator& simulator) {
    cout << "\n--- Confirm Network Setup ---\n";
    simulator.printNetworkTopology();
    cout << "Initializing routing tables...\n";
    simulator.initializeRoutingTables();
    simulator.printRoutingTables();
    cout << "Routing tables initialized.\n";
}

void addEvents(Simulator& simulator) {
    cout << "\n--- Add Events ---\n";
    bool done = false;
    while (!done) {
        cout << "\nSelect Event Type to Add:\n";
        cout << "1. Link Failure\n";
        cout << "2. Link Recovery\n";
        cout << "3. Node Failure\n";
        cout << "4. Node Recovery\n";
        cout << "5. Finish Adding Events\n";
        cout << "Enter your choice: ";
        int eventChoice = getUserChoice(1, 5);

        if (eventChoice == 5) {
            done = true;
            continue;
        }

        double eventTime;
        while (true) {
            cout << "Enter the event time (in milliseconds): ";
            cin >> eventTime;
            if (cin.fail() || eventTime < 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid time. Please enter a non-negative number: ";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        switch (eventChoice) {
        case 1: {
            cout << "Adding Link Failure Event.\n";
            int from, to;
            while (true) {
                cout << "Enter the ID of the first node of the link: ";
                cin >> from;
                if (cin.fail() || from < 0 || from >= simulator.graph.numNodes) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid node ID. Please try again.\n";
                }
                else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
            }

            while (true) {
                cout << "Enter the ID of the second node of the link: ";
                cin >> to;
                if (cin.fail() || to < 0 || to >= simulator.graph.numNodes || to == from) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid node ID. Please ensure it's different from the first node and within range.\n";
                }
                else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
            }

            Link failedLink;
            bool found = false;
            for (const auto& link : simulator.graph.links) {
                if ((link.from == from && link.to == to) || (link.from == to && link.to == from)) {
                    failedLink = link;
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "No existing link found between Node " << from << " and Node " << to << ".\n";
                break;
            }

            Event linkFailureEvt(eventTime, Event::LINK_FAILURE, -1, failedLink);
            simulator.scheduleEvent(linkFailureEvt);
            cout << "Link Failure Event scheduled at " << eventTime << " ms for link (" << from << " <-> " << to << ").\n";
            break;
        }
        case 2: {
            cout << "Adding Link Recovery Event.\n";
            int from, to;
            while (true) {
                cout << "Enter the ID of the first node of the link: ";
                cin >> from;
                if (cin.fail() || from < 0 || from >= simulator.graph.numNodes) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid node ID. Please try again.\n";
                }
                else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
            }

            while (true) {
                cout << "Enter the ID of the second node of the link: ";
                cin >> to;
                if (cin.fail() || to < 0 || to >= simulator.graph.numNodes || to == from) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid node ID. Please ensure it's different from the first node and within range.\n";
                }
                else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
            }

            double bandwidth, latency, lossProb;
            while (true) {
                cout << "Enter the bandwidth of the link (Mbps): ";
                cin >> bandwidth;
                if (cin.fail() || bandwidth <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid bandwidth. Please enter a positive number: ";
                }
                else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
            }

            while (true) {
                cout << "Enter the latency of the link (ms): ";
                cin >> latency;
                if (cin.fail() || latency < 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid latency. Please enter a non-negative number: ";
                }
                else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
            }

            while (true) {
                cout << "Enter the loss probability of the link (0 to 1): ";
                cin >> lossProb;
                if (cin.fail() || lossProb < 0 || lossProb > 1) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid loss probability. Please enter a number between 0 and 1: ";
                }
                else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
            }

            Link recoveredLink(from, to, bandwidth, latency, lossProb);
            Event linkRecoveryEvt(eventTime, Event::LINK_RECOVERY, -1, recoveredLink);
            simulator.scheduleEvent(linkRecoveryEvt);
            cout << "Link Recovery Event scheduled at " << eventTime << " ms for link (" << from << " <-> " << to << ").\n";
            break;
        }
        case 3: {
            cout << "Adding Node Failure Event.\n";
            int nodeId;
            while (true) {
                cout << "Enter the ID of the node to fail: ";
                cin >> nodeId;
                if (cin.fail() || nodeId < 0 || nodeId >= simulator.graph.numNodes) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid node ID. Please try again.\n";
                }
                else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
            }

            Event nodeFailureEvt(eventTime, Event::NODE_FAILURE, nodeId);
            simulator.scheduleEvent(nodeFailureEvt);
            cout << "Node Failure Event scheduled at " << eventTime << " ms for Node " << nodeId << ".\n";
            break;
        }
        case 4: {
            cout << "Adding Node Recovery Event.\n";
            int nodeId;
            while (true) {
                cout << "Enter the ID of the node to recover: ";
                cin >> nodeId;
                if (cin.fail() || nodeId < 0 || nodeId >= simulator.graph.numNodes) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid node ID. Please try again.\n";
                }
                else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
            }

            Event nodeRecoveryEvt(eventTime, Event::NODE_RECOVERY, nodeId);
            simulator.scheduleEvent(nodeRecoveryEvt);
            cout << "Node Recovery Event scheduled at " << eventTime << " ms for Node " << nodeId << ".\n";
            break;
        }
        default:
            cout << "Invalid event type. Please try again.\n";
        }
    }
}

void generatePackets(Simulator& simulator) {
    cout << "\n--- Generate Packets ---\n";
    bool done = false;
    while (!done) {
        cout << "\nDo you want to (1) Generate a Packet or (2) Finish Generating Packets?\n";
        cout << "Enter your choice: ";
        int choice = getUserChoice(1, 2);
        if (choice == 2) {
            done = true;
            continue;
        }

        int source, destination, size, priority;
        double creationTime;

        while (true) {
            cout << "Enter the source node ID: ";
            cin >> source;
            if (cin.fail() || source < 0 || source >= simulator.graph.numNodes) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid node ID. Please try again.\n";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        while (true) {
            cout << "Enter the destination node ID: ";
            cin >> destination;
            if (cin.fail() || destination < 0 || destination >= simulator.graph.numNodes || destination == source) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid node ID. Please ensure it's different from the source and within range.\n";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        while (true) {
            cout << "Enter the size of the packet (in bytes): ";
            cin >> size;
            if (cin.fail() || size <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid size. Please enter a positive integer.\n";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        while (true) {
            cout << "Enter the priority of the packet (integer value, higher means higher priority): ";
            cin >> priority;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid priority. Please enter an integer value.\n";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        while (true) {
            cout << "Enter the creation time of the packet (in milliseconds): ";
            cin >> creationTime;
            if (cin.fail() || creationTime < 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid time. Please enter a non-negative number.\n";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        simulator.generatePacket(source, destination, size, priority, creationTime);
        cout << "Packet generated and scheduled.\n";
    }
}

void runSimulation(Simulator& simulator) {
    cout << "\n--- Running Simulation ---\n";
    simulator.run();
}
