// include/EventSetup.h
#ifndef EVENTSETUP_H
#define EVENTSETUP_H

#include "Simulator.h"

namespace EventSetup {

// Add events interactively
void addEvents(Simulator& simulator);

// Add a link failure event
void addLinkFailureEvent(Simulator& simulator, double eventTime);

// Add a link recovery event
void addLinkRecoveryEvent(Simulator& simulator, double eventTime);

// Add a node failure event
void addNodeFailureEvent(Simulator& simulator, double eventTime);

// Add a node recovery event
void addNodeRecoveryEvent(Simulator& simulator, double eventTime);

} // namespace EventSetup

#endif // EVENTSETUP_H

