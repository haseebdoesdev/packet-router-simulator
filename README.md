# Network Packet Routing Simulator

## Authors

**Abdul Haseeb**  
**Urwa Tul Wusqa**  
**Rameesha Akram**

---

**Submitted to:** Sir Tanveer Ahmad  
**Course:** Data Structures & Algorithms (DSA)  
**Semester:** 3rd Semester Final Project

---

A comprehensive C++17 network simulation tool for studying packet routing, congestion control, and network behavior under various conditions.

## Features

### Core Functionality
- **Multiple Network Topologies**: Mesh, Star, Ring, Bus, and Random
- **Multi-path Dijkstra Routing**: With round-robin load balancing
- **Packet Priority Queuing**: Higher priority packets processed first
- **Packet Fragmentation**: Automatic MTU-based fragmentation and reassembly

### Advanced Features (v2.0)
- **Congestion Control**: Link capacity limits with automatic rerouting
- **Buffer Overflow Protection**: Node queue limits with packet dropping
- **Packet Retransmission**: Automatic retry on packet loss (up to 3 attempts)
- **ACK Mechanism**: Acknowledgment-based delivery confirmation
- **Link/Node Failure Simulation**: Dynamic network topology changes
- **Comprehensive Metrics**: Throughput, jitter, delay distribution, loss rate

### Export & Visualization
- **Graphviz Export**: Generate `.dot` files for network visualization
- **JSON Export**: Export topology to JSON format
- **CSV Metrics**: Export simulation results to CSV

## Project Structure

```
NetworkPacketRoutingFinal/
├── include/
│   ├── Constants.h          # Global configuration constants
│   ├── Packet.h              # Packet class with retransmission support
│   ├── Link.h                # Link class with congestion control
│   ├── Node.h                # Node class with buffer management
│   ├── Graph.h               # Network topology management
│   ├── Event.h               # Event-driven simulation events
│   ├── Simulator.h           # Main simulation engine
│   ├── ComparePacket.h       # Priority queue comparator
│   ├── InputUtils.h          # Input validation utilities
│   ├── MenuHandler.h         # Menu display functions
│   ├── TopologySetup.h       # Topology configuration
│   ├── EventSetup.h          # Event scheduling
│   └── PacketSetup.h         # Packet generation
├── src/
│   ├── main.cpp              # Entry point
│   ├── Simulator.cpp         # Simulation logic
│   ├── Graph.cpp             # Topology implementation
│   ├── Node.cpp              # Node implementation
│   ├── Link.cpp              # Link implementation
│   ├── Packet.cpp            # Packet implementation
│   ├── Event.cpp             # Event implementation
│   ├── ComparePacket.cpp     # Comparator implementation
│   ├── MenuHandler.cpp       # Menu handling
│   ├── TopologySetup.cpp     # Topology setup
│   ├── EventSetup.cpp        # Event setup
│   └── PacketSetup.cpp       # Packet setup
├── tests/
│   ├── test_main.cpp         # Test runner
│   ├── test_packet.cpp       # Packet unit tests
│   ├── test_link.cpp         # Link unit tests
│   ├── test_node.cpp         # Node unit tests
│   ├── test_graph.cpp        # Graph unit tests
│   └── test_routing.cpp      # Routing unit tests
├── CMakeLists.txt            # Cross-platform build configuration
└── README.md                 # This file
```

## Building the Project

### Prerequisites
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.10 or higher

### Build Instructions

#### Using CMake (Recommended)

```bash
# Create build directory
mkdir build
cd build

# Configure
cmake ..

# Build
cmake --build .

# Run
./bin/network_simulator
```

#### Using Make (Linux/macOS)

```bash
make -f MakeFile.txt
./bin/network_simulator
```

#### Visual Studio (Windows)

1. Open CMakeLists.txt in Visual Studio
2. Select configuration (Debug/Release)
3. Build → Build All
4. Run the executable

### Running Tests

```bash
cd build
cmake --build . --target run_tests
./bin/run_tests
```

## Usage

### Quick Start

1. Run the simulator
2. Choose "Generate Predefined Topology" or "Create Custom Topology"
3. Add events (link/node failures) if desired
4. Generate packets
5. Run the simulation
6. View the performance report

### Example Session

```
=== Network Simulator ===

--- Main Menu ---
1. Generate Predefined Topology
2. Create Custom Topology
3. Exit

Enter your choice: 1

Select a Network Topology:
1. Bus
2. Star
3. Ring
4. Mesh
5. Random

Enter your choice: 4
Enter the number of nodes (minimum 2): 5

--- Simulation Options ---
1. Add Events
2. Generate Packets
3. Run Simulation
4. Export Topology
5. Go Back

Enter your choice: 2
...
```

## Configuration

Key constants can be modified in `include/Constants.h`:

| Constant | Default | Description |
|----------|---------|-------------|
| `MTU` | 1500 | Maximum Transmission Unit (bytes) |
| `SIMULATION_END_TIME` | 10000.0 | Simulation duration (ms) |
| `MAX_QUEUE_SIZE` | 100 | Maximum packets per node queue |
| `MAX_LINK_CAPACITY` | 10 | Maximum packets in transit per link |
| `MAX_PACKET_RETRIES` | 3 | Retransmission attempts |
| `DEFAULT_PACKET_TIMEOUT` | 100.0 | ACK timeout (ms) |

## Performance Metrics

The simulator tracks and reports:

- **Packet Delivery Ratio**: Percentage of packets successfully delivered
- **Average End-to-End Delay**: Mean time from generation to delivery
- **Throughput**: Packets delivered per second
- **Jitter**: Variation in packet delays
- **Packet Loss Rate**: Percentage of packets lost
- **Link Utilization**: Packets forwarded per link
- **Congestion Events**: Number of congestion-related drops
- **Delay Distribution**: Min, max, median, 95th percentile

## Visualization

### Graphviz Export

Generate a network visualization:

```bash
# After running simulation with export option
dot -Tpng network_topology.dot -o topology.png
```

The output shows:
- Nodes as circles (gray = inactive)
- Links with bandwidth/latency labels
- Color-coded links by loss probability (green < 5%, orange < 15%, red > 15%)

## API Reference

### Simulator Class

```cpp
// Create simulator with topology
Simulator sim(numNodes, seed, Topology::Mesh);

// Initialize routing
sim.initializeRoutingTables();

// Generate packets
sim.generatePacket(source, destination, size, priority, time);

// Run simulation
sim.run();

// Export results
sim.exportTopologyToGraphviz("topology.dot");
sim.exportMetricsToCSV("results.csv");
```

### Graph Class

```cpp
// Add/remove links
graph.addLink(from, to, bandwidth, latency, lossProbability);
graph.removeLink(from, to);

// Find links
Link* link = graph.findLink(from, to);

// Export
graph.exportToGraphviz("network.dot");
graph.exportToJSON("network.json");
```

## Version History

### v2.0 (Current)
- Fixed static memoization bug in routing
- Added congestion control
- Added buffer overflow protection
- Added packet retransmission
- Added comprehensive performance metrics
- Modularized codebase
- Added unit tests
- Added CMake build system
- Added visualization export

### v1.0
- Initial release
- Basic routing simulation
- Multiple topologies
- Packet fragmentation

## License

This project was created for educational purposes as part of a Data Structures & Algorithms course final project (3rd Semester).
