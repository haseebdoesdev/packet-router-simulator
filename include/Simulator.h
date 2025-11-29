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
#include "Graph.h"
#include "Event.h"
#include "Packet.h"
#include "Link.h"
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
    double sumOfEndToEndDelays;

    // Track link utilization: map (from,to) -> count of forwarded packets
    std::map<std::pair<int, int>, int> linkUtilization;
    Simulator(int numNodes, unsigned int seed = std::random_device{}(), Topology topology = Topology::Regular);

    void initializeRoutingTables();
    std::vector<std::vector<int>> multiPathDijkstra(int source);
    void updateRoutingTable(int source);
    std::vector<int> findAllNextHops(int source, int dest, const std::vector<std::vector<int>>& prevList);
    void updateRoutingFromNodes(const std::vector<int>& changedNodes);
    void scheduleEvent(const Event& event);
    void generatePacket(int source, int destination, int size, int priority, double creationTime);
    void run();
    void printNetworkTopology();
    void printRoutingTables();

private:
    void handlePacketArrival(int nodeId, const Packet& pkt);
    void handlePacketDeparture(int nodeId, const Packet& pkt);
    void handleLinkFailure(const Link& link);
    void handleLinkRecovery(const Link& link);
    void handleNodeFailure(int nodeId);
    void handleNodeRecovery(int nodeId);
    std::vector<Packet> fragmentPacket(const Packet& pkt, int mtu);
    void schedulePacketDeparture(int nodeId, const Packet& pkt);

    void printPerformanceReport();

};

#endif // SIMULATOR_H
