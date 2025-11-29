// include/TopologySetup.h
#ifndef TOPOLOGYSETUP_H
#define TOPOLOGYSETUP_H

#include "Simulator.h"
#include "Graph.h"

namespace TopologySetup {

// Set up a predefined topology
void setupPredefinedTopology(Simulator& simulator, Topology topology);

// Set up a custom topology interactively
void setupCustomTopology(Simulator& simulator);

// Add a link interactively
void addLinkInteractively(Simulator& simulator);

// Remove a link interactively
void removeLinkInteractively(Simulator& simulator);

// Confirm and initialize the topology
void confirmAndInitialize(Simulator& simulator);

// Get the number of nodes from user with validation
int getNodeCount(Topology topology);

} // namespace TopologySetup

#endif // TOPOLOGYSETUP_H

