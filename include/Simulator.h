// include/Simulator.h
#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <queue>
#include <vector>
#include <unordered_map>
#include <map>
#include <random>       
#include <string>       
#include <iostream>
#include <set>
#include "Graph.h"
#include "Event.h"
#include "Packet.h"
#include "Link.h"
#include "Constants.h"

class Simulator {
public:
    Graph graph;
    
    // Priority queue with custom comparator for Events
    struct EventComparator {
        bool operator()(const Event& a, const Event& b) const;
    };
    std::priority_queue<Event, std::vector<Event>, EventComparator> eventQueue;
    
    double currentTime;
    int packetCounter;
    std::mt19937 rng;

    // Performance metrics
    int totalPacketsGenerated;
    int totalPacketsDelivered;
    int totalPacketsLost;
    int totalPacketsDroppedCongestion;
    int totalPacketsDroppedBufferOverflow;
    int totalRetransmissions;
    double sumOfEndToEndDelays;
    
    // For jitter calculation
    std::vector<double> packetDelays;
    double lastDelay;
    double sumOfJitter;
    int jitterCount;

    // Track link utilization: map (from,to) -> count of forwarded packets
    std::map<std::pair<int, int>, int> linkUtilization;
    
    // Track congestion events per link
    std::map<std::pair<int, int>, int> congestionEvents;

    // Routing memoization cache (non-static to fix the bug)
    std::map<std::pair<int, int>, std::vector<int>> routingMemo;

    // Packets pending retransmission: packet id -> packet
    std::unordered_map<int, Packet> pendingRetransmissions;

    // Constructor
    Simulator(int numNodes, unsigned int seed = DEFAULT_SEED, Topology topology = Topology::Regular);

    // Routing methods
    void initializeRoutingTables();
    std::vector<std::vector<int>> multiPathDijkstra(int source);
    void updateRoutingTable(int source);
    std::vector<int> findAllNextHops(int source, int dest, const std::vector<std::vector<int>>& prevList);
    void updateRoutingFromNodes(const std::vector<int>& changedNodes);
    
    // Event management
    void scheduleEvent(const Event& event);
    void generatePacket(int source, int destination, int size, int priority, double creationTime);
    
    // Simulation control
    void run();
    void reset();
    
    // Output methods
    void printNetworkTopology() const;
    void printRoutingTables() const;
    void printPerformanceReport() const;
    
    // Visualization export
    void exportTopologyToGraphviz(const std::string& filename) const;
    void exportMetricsToCSV(const std::string& filename) const;

private:
    // Event handlers
    void handlePacketArrival(int nodeId, const Packet& pkt);
    void handlePacketDeparture(int nodeId, const Packet& pkt);
    void handleLinkFailure(const Link& link);
    void handleLinkRecovery(const Link& link);
    void handleNodeFailure(int nodeId);
    void handleNodeRecovery(int nodeId);
    void handlePacketTimeout(int nodeId, const Packet& pkt);
    void handleAckReceived(int nodeId, const Packet& pkt);
    
    // Packet operations
    std::vector<Packet> fragmentPacket(const Packet& pkt, int mtu);
    void schedulePacketDeparture(int nodeId, const Packet& pkt);
    void scheduleRetransmission(int nodeId, const Packet& pkt);
    void sendAck(int fromNode, int toNode, const Packet& originalPkt);
    
    // Congestion control
    bool checkLinkCongestion(int from, int to);
    void updateCongestionMetrics(int from, int to);
    
    // Metrics calculation
    double calculateThroughput() const;
    double calculateAverageDelay() const;
    double calculateJitter() const;
    double calculatePacketLossRate() const;
    void recordPacketDelay(double delay);
};

#endif // SIMULATOR_H
