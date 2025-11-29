// src/EventSetup.cpp
#include "EventSetup.h"
#include "InputUtils.h"
#include "MenuHandler.h"
#include <iostream>

namespace EventSetup {

void addEvents(Simulator& simulator) {
    std::cout << "\n--- Add Events ---\n";
    
    bool done = false;
    while (!done) {
        MenuHandler::displayEventTypeMenu();
        int eventChoice = InputUtils::getIntInRange("Enter your choice: ", 1, 5);

        if (eventChoice == 5) {
            done = true;
            continue;
        }

        double eventTime = InputUtils::getNonNegativeDouble("Enter the event time (in milliseconds): ");

        switch (eventChoice) {
            case 1:
                addLinkFailureEvent(simulator, eventTime);
                break;
            case 2:
                addLinkRecoveryEvent(simulator, eventTime);
                break;
            case 3:
                addNodeFailureEvent(simulator, eventTime);
                break;
            case 4:
                addNodeRecoveryEvent(simulator, eventTime);
                break;
        }
    }
}

void addLinkFailureEvent(Simulator& simulator, double eventTime) {
    std::cout << "Adding Link Failure Event.\n";
    
    int maxNodes = simulator.graph.numNodes;
    int from = InputUtils::getNodeId("Enter the ID of the first node of the link: ", maxNodes);
    int to = InputUtils::getNodeIdDifferentFrom("Enter the ID of the second node of the link: ", maxNodes, from);

    // Find the link
    Link* existingLink = simulator.graph.findLink(from, to);
    if (!existingLink) {
        std::cout << "No existing link found between Node " << from << " and Node " << to << ".\n";
        return;
    }

    Link failedLink = *existingLink;
    Event linkFailureEvt(eventTime, Event::LINK_FAILURE, -1, failedLink);
    simulator.scheduleEvent(linkFailureEvt);
    std::cout << "Link Failure Event scheduled at " << eventTime << " ms for link (" 
              << from << " <-> " << to << ").\n";
}

void addLinkRecoveryEvent(Simulator& simulator, double eventTime) {
    std::cout << "Adding Link Recovery Event.\n";
    
    int maxNodes = simulator.graph.numNodes;
    int from = InputUtils::getNodeId("Enter the ID of the first node of the link: ", maxNodes);
    int to = InputUtils::getNodeIdDifferentFrom("Enter the ID of the second node of the link: ", maxNodes, from);
    
    double bandwidth = InputUtils::getPositiveDouble("Enter the bandwidth of the link (Mbps): ");
    double latency = InputUtils::getNonNegativeDouble("Enter the latency of the link (ms): ");
    double lossProb = InputUtils::getProbability("Enter the loss probability of the link (0 to 1): ");

    Link recoveredLink(from, to, bandwidth, latency, lossProb);
    Event linkRecoveryEvt(eventTime, Event::LINK_RECOVERY, -1, recoveredLink);
    simulator.scheduleEvent(linkRecoveryEvt);
    std::cout << "Link Recovery Event scheduled at " << eventTime << " ms for link (" 
              << from << " <-> " << to << ").\n";
}

void addNodeFailureEvent(Simulator& simulator, double eventTime) {
    std::cout << "Adding Node Failure Event.\n";
    
    int nodeId = InputUtils::getNodeId("Enter the ID of the node to fail: ", simulator.graph.numNodes);
    
    Event nodeFailureEvt(eventTime, Event::NODE_FAILURE, nodeId);
    simulator.scheduleEvent(nodeFailureEvt);
    std::cout << "Node Failure Event scheduled at " << eventTime << " ms for Node " << nodeId << ".\n";
}

void addNodeRecoveryEvent(Simulator& simulator, double eventTime) {
    std::cout << "Adding Node Recovery Event.\n";
    
    int nodeId = InputUtils::getNodeId("Enter the ID of the node to recover: ", simulator.graph.numNodes);
    
    Event nodeRecoveryEvt(eventTime, Event::NODE_RECOVERY, nodeId);
    simulator.scheduleEvent(nodeRecoveryEvt);
    std::cout << "Node Recovery Event scheduled at " << eventTime << " ms for Node " << nodeId << ".\n";
}

} // namespace EventSetup

