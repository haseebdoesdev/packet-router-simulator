# Network Packet Routing Simulator

A comprehensive C++ network simulation system that models packet routing across various network topologies with support for multi-path routing, packet fragmentation, priority queuing, and dynamic network events.

---

## 📋 Table of Contents

- [Features](#-features)
- [Project Structure](#-project-structure)
- [Requirements](#-requirements)
- [Building the Project](#-building-the-project)
- [Usage](#-usage)
- [Network Topologies](#-network-topologies)
- [Simulation Events](#-simulation-events)
- [Configuration](#-configuration)
- [Performance Metrics](#-performance-metrics)
- [Author](#-author)

---

## ✨ Features

### Core Simulation Capabilities
- **Event-Driven Simulation**: Discrete event simulation with a priority queue for efficient event processing
- **Multi-Path Routing**: Dijkstra's algorithm with support for multiple shortest paths
- **Load Balancing**: Round-robin distribution of packets across available paths
- **Packet Fragmentation**: Automatic fragmentation of packets exceeding MTU (1500 bytes)
- **Priority Queuing**: Higher priority packets are processed first at each node

### Network Modeling
- **Multiple Topologies**: Support for Bus, Star, Ring, Mesh, and Random topologies
- **Custom Networks**: Create custom network topologies by manually adding/removing links
- **Dynamic Parameters**: Configurable bandwidth, latency, and packet loss probability per link

### Fault Tolerance
- **Link Failure/Recovery**: Simulate link failures and recoveries with automatic route recalculation
- **Node Failure/Recovery**: Simulate node failures with packet queue clearing and route updates

---

## 📁 Project Structure

```
NetworkPacketRoutingFinal/
├── include/                    # Header files
│   ├── ComparePacket.h        # Packet priority comparator for queue ordering
│   ├── Constants.h            # Global constants (MTU, simulation time)
│   ├── Event.h                # Simulation event types and structure
│   ├── Graph.h                # Network graph and topology definitions
│   ├── Link.h                 # Network link properties
│   ├── Node.h                 # Network node with routing table and queue
│   ├── Packet.h               # Packet structure with fragmentation support
│   └── Simulator.h            # Main simulator engine
├── src/                        # Source files
│   ├── ComparePacket.cpp      # Priority comparison implementation
│   ├── Event.cpp              # Event constructors and comparators
│   ├── Graph.cpp              # Topology creation and link management
│   ├── Link.cpp               # Link constructors
│   ├── main.cpp               # Interactive CLI and menu system
│   ├── Node.cpp               # Node operations and routing
│   ├── Packet.cpp             # Packet constructors
│   └── Simulator.cpp          # Simulation engine and event handlers
├── MakeFile.txt               # Build configuration for g++
├── CppProperties.json         # Visual Studio C++ configuration
└── README.md                  # This file
```

---

## 🔧 Requirements

- **Compiler**: C++17 compatible compiler (g++ 7+ or MSVC 2017+)
- **Build System**: Make (for Unix/Linux) or Visual Studio (for Windows)

---

## 🏗️ Building the Project

### Using Make (Linux/macOS/MinGW)

```bash
# Navigate to the project directory
cd NetworkPacketRoutingFinal

# Build the project
make -f MakeFile.txt

# The executable will be created in bin/network_simulator
./bin/network_simulator
```

### Using Visual Studio (Windows)

1. Open the project folder in Visual Studio
2. The `CppProperties.json` file configures the include paths
3. Build using **Build > Build Solution** or press `Ctrl+Shift+B`

### Manual Compilation

```bash
g++ -std=c++17 -O2 -I./include src/*.cpp -o network_simulator
```

---

## 🚀 Usage

Run the simulator and follow the interactive menu:

```
=== Network Simulator ===

--- Main Menu ---
1. Generate Predefined Network Topology
2. Create Custom Network Topology
3. Exit
```

### Quick Start Example

1. **Select Topology**: Choose option `1` for a predefined topology (e.g., Mesh)
2. **Set Nodes**: Enter the number of nodes (e.g., `5`)
3. **Generate Packets**: Add packets with source, destination, size, priority, and creation time
4. **Run Simulation**: Execute the simulation to see packet routing in action

---

## 🌐 Network Topologies

| Topology | Description | Min Nodes |
|----------|-------------|-----------|
| **Bus** | Linear chain connecting nodes sequentially | 2 |
| **Star** | Central hub (Node 0) connected to all other nodes | 2 |
| **Ring** | Circular connection where each node connects to two neighbors | 3 |
| **Mesh** | Fully connected network where every node connects to every other node | 2 |
| **Random** | Probabilistic connections with 30% connection probability | 2 |

### Link Parameters (Auto-generated)

- **Bandwidth**: 500-5000 Mbps (70% probability) or 500-5000 Mbps (30% probability)
- **Latency**: 10-100 ms
- **Loss Probability**: 0-25%

---

## ⚡ Simulation Events

### Event Types

| Event | Description |
|-------|-------------|
| `PACKET_ARRIVAL` | A packet arrives at a node |
| `PACKET_DEPARTURE` | A packet departs from a node to the next hop |
| `LINK_FAILURE` | A network link becomes unavailable |
| `LINK_RECOVERY` | A failed link is restored |
| `NODE_FAILURE` | A node becomes inactive (all queued packets dropped) |
| `NODE_RECOVERY` | A failed node comes back online |

### Event Scheduling

Events are processed in chronological order using a min-heap priority queue. When failures occur, routing tables are automatically recalculated.

---

## ⚙️ Configuration

Key constants are defined in `include/Constants.h`:

```cpp
// Maximum Transmission Unit (packet size limit)
const int MTU = 1500;  // bytes

// Simulation duration
const double SIMULATION_END_TIME = 10000.0;  // milliseconds
```

---

## 📊 Performance Metrics

At the end of each simulation, the following metrics are reported:

| Metric | Description |
|--------|-------------|
| **Total Packets Generated** | Number of packets created during simulation |
| **Total Packets Delivered** | Number of packets successfully reaching destination |
| **Packet Delivery Ratio** | Percentage of packets successfully delivered |
| **Average End-to-End Delay** | Mean time for packets to travel from source to destination |
| **Link Utilization** | Number of packets forwarded over each link |

### Sample Output

```
--- Performance Report ---
Total Packets Generated: 10
Total Packets Delivered: 8
Packet Delivery Ratio: 80.00%
Average End-to-End Delay: 45.32 ms

Link Utilization (Packets Forwarded):
   Link (0<->1): 5 packets
   Link (1<->2): 3 packets
-----------------------------------
```

---

## 🧮 Algorithms

### Multi-Path Dijkstra's Algorithm

The simulator uses a modified Dijkstra's algorithm that:
1. Finds all shortest paths (not just one)
2. Stores multiple next-hops for load balancing
3. Uses round-robin selection for packet distribution

### Packet Fragmentation

When a packet exceeds MTU:
1. Packet is split into fragments of MTU size
2. Each fragment carries the same packet ID with fragment number
3. Destination node reassembles all fragments before delivering

---

## 👥 Authors

| Name | Role |
|------|------|
| **Abdul Haseeb** | Developer |
| **Rameesha Akram** | Developer |
| **Urwa Tul Wusqa** | Developer |

---

## 🎓 Academic Information

- **Course**: Data Structures and Algorithms (DSA)
- **Project Type**: Semester Project
- **Instructor**: Sir Tanveer Ahmad

---

## 📄 License

This project was created for educational purposes as part of a semester project for Data Structures and Algorithms.

