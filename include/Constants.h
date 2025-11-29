// Constants.h
// -------------
// This header file defines global constants used throughout the Network Simulator project.
// Including this file in your source files ensures consistent use of these constants.

#ifndef CONSTANTS_H
#define CONSTANTS_H

// Maximum Transmission Unit (MTU) in bytes
// Represents the largest size a single packet can be for transmission.
// Common MTU values:
// - Ethernet: 1500 bytes
// - Jumbo Frames: Typically around 9000 bytes (adjust as needed)
const int MTU = 1500;

// Simulation End Time in milliseconds
// Defines the time at which the simulation should terminate.
// Adjust this value based on the desired duration of your simulation.
// For example, 10000.0 ms equals 10 seconds.
const double SIMULATION_END_TIME = 10000.0;

// Additional Constants (Optional)
// You can define more constants here as your project evolves.
// For example:
// const double PACKET_GENERATION_INTERVAL = 100.0; // Time between packet generations in ms
// const int MAX_PACKET_PRIORITY = 10; // Maximum priority level for packets

#endif // CONSTANTS_H
