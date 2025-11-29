// include/PacketSetup.h
#ifndef PACKETSETUP_H
#define PACKETSETUP_H

#include "Simulator.h"

namespace PacketSetup {

// Generate packets interactively
void generatePackets(Simulator& simulator);

// Generate a single packet with user input
void generateSinglePacket(Simulator& simulator);

// Generate random packets for testing
void generateRandomPackets(Simulator& simulator, int count);

// Generate traffic pattern (burst, uniform, etc.)
void generateTrafficPattern(Simulator& simulator);

} // namespace PacketSetup

#endif // PACKETSETUP_H

