// Constants.h
// -------------
// This header file defines global constants used throughout the Network Simulator project.
// Including this file in your source files ensures consistent use of these constants.

#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <cstddef>

// ============================================
// Network Configuration Constants
// ============================================

// Maximum Transmission Unit (MTU) in bytes
// Represents the largest size a single packet can be for transmission.
// Common MTU values:
// - Ethernet: 1500 bytes
// - Jumbo Frames: Typically around 9000 bytes
constexpr int MTU = 1500;

// Simulation End Time in milliseconds
// Defines the time at which the simulation should terminate.
constexpr double SIMULATION_END_TIME = 10000.0;

// ============================================
// Node Configuration Constants
// ============================================

// Maximum number of packets a node can buffer
constexpr std::size_t MAX_QUEUE_SIZE = 100;

// Minimum number of nodes required for different topologies
constexpr int MIN_NETWORK_NODES = 2;
constexpr int MIN_RING_NODES = 3;

// ============================================
// Link Configuration Constants
// ============================================

// Default connection probability for random topology
constexpr double DEFAULT_CONNECTION_PROBABILITY = 0.3;

// Loss probability range
constexpr double MIN_LOSS_PROBABILITY = 0.0;
constexpr double MAX_LOSS_PROBABILITY = 0.25;

// Latency range in milliseconds
constexpr int MIN_LATENCY_MS = 10;
constexpr int MAX_LATENCY_MS = 100;

// Bandwidth thresholds (in Mbps)
constexpr double MIN_BANDWIDTH = 100.0;
constexpr double MAX_BANDWIDTH = 5000.0;

// Maximum packets that can be in transit on a link (congestion control)
constexpr int MAX_LINK_CAPACITY = 10;

// ============================================
// Packet Configuration Constants
// ============================================

// Maximum retries for packet retransmission
constexpr int MAX_PACKET_RETRIES = 3;

// Default timeout for packet acknowledgment (in ms)
constexpr double DEFAULT_PACKET_TIMEOUT = 100.0;

// Default packet priority
constexpr int DEFAULT_PRIORITY = 0;

// ============================================
// Simulation Configuration Constants
// ============================================

// Default random seed
constexpr unsigned int DEFAULT_SEED = 42;

// Floating point comparison epsilon
constexpr double EPSILON = 1e-9;

// ============================================
// Performance Metrics Constants
// ============================================

// Percentile thresholds for delay analysis
constexpr double PERCENTILE_95 = 0.95;
constexpr double PERCENTILE_99 = 0.99;

#endif // CONSTANTS_H
