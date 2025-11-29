// src/Simulator.cpp
#include "Simulator.h"
#include "Constants.h"
#include <iostream>
#include <iomanip>
#include <functional>
#include <random>
#include <chrono>
#include <limits>
#include <set>
#include <algorithm>


using namespace std;

// Constructor
Simulator::Simulator(int numNodes, unsigned int seed, Topology topology)
    : graph(numNodes, topology), currentTime(0.0), packetCounter(0), rng(seed),
      totalPacketsGenerated(0), totalPacketsDelivered(0), sumOfEndToEndDelays(0.0) {}

// Comparator for Event priority queue
bool Simulator::EventComparator::operator()(const Event& a, const Event& b) const {
    return a.time > b.time; // earlier events have higher priority
}

// Initialize routing tables for all active nodes
void Simulator::initializeRoutingTables() {
    for (int i = 0; i < graph.numNodes; ++i) {
        if (graph.nodes[i].active) {
            updateRoutingTable(i);
        }
    }
}

// Helper struct for Dijkstra's algorithm
struct DistNode {
    double dist;
    int node;
    bool operator>(const DistNode& other) const {
        return dist > other.dist;
    }
};

// Multi-Path Dijkstra's Algorithm to find all shortest paths
vector<vector<int>> Simulator::multiPathDijkstra(int source) {
    int n = graph.numNodes;
    vector<double> dist(n, numeric_limits<double>::infinity());
    vector<vector<int>> prevList(n);
    dist[source] = 0.0;

    priority_queue<DistNode, vector<DistNode>, greater<DistNode>> pq;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto [currentDist, u] = pq.top(); pq.pop();
        if (currentDist > dist[u]) continue;
        if (!graph.nodes[u].active) continue;

        for (auto& [v, weight] : graph.adjList[u]) {
            if (!graph.nodes[v].active) continue;
            double nd = dist[u] + weight;
            if (nd < dist[v]) {
                dist[v] = nd;
                prevList[v].clear();
                prevList[v].push_back(u);
                pq.push({nd, v});
            }
            else if (abs(nd - dist[v]) < 1e-9) {
                // Another shortest path found
                prevList[v].push_back(u);
            }
        }
    }
    return prevList;
}

// Update routing table for a specific node
void Simulator::updateRoutingTable(int source) {
    if (!graph.nodes[source].active) return;
    auto prevList = multiPathDijkstra(source);

    // For each destination, find all next-hops on the shortest paths
    for (int dest = 0; dest < graph.numNodes; ++dest) {
        if (dest == source) {
            graph.nodes[source].routingTable[dest].clear();
            continue;
        }
        if (!graph.nodes[dest].active) {
            graph.nodes[source].routingTable[dest].clear();
            continue;
        }

        // Extract all next-hops from source to dest by examining all shortest paths
        vector<int> nextHops = findAllNextHops(source, dest, prevList);
        if (nextHops.empty()) {
            graph.nodes[source].routingTable[dest].clear();
        }
        else {
            // Deduplicate
            sort(nextHops.begin(), nextHops.end());
            nextHops.erase(unique(nextHops.begin(), nextHops.end()), nextHops.end());
            graph.nodes[source].routingTable[dest] = nextHops;
            // Initialize load balancing index
            if (!graph.nodes[source].nextHopIndex.count(dest))
                graph.nodes[source].nextHopIndex[dest] = 0;
        }
    }
}

// Recursively find all next-hops from source to dest using prevList
vector<int> Simulator::findAllNextHops(int source, int dest, const vector<vector<int>>& prevList) {
    vector<int> result;
    // If dest is unreachable (no predecessors and dist == inf), return empty
    if (prevList[dest].empty() && dest != source) {
        return result;
    }

    // Lambda for DFS
    // We use a static memoization map to cache results
    static map<pair<int, int>, vector<int>> memo;
    auto key = make_pair(source, dest);
    if (memo.find(key) != memo.end()) {
        return memo[key];
    }

    function<void(int, vector<int>&)> dfs = [&](int current, vector<int>& path) {
        path.push_back(current);
        if (current == source) {
            if (path.size() >= 2) {
                // The next hop is the node after source in the path
                result.push_back(path[path.size() - 2]);
            }
            return;
        }
        for (int p : prevList[current]) {
            dfs(p, path);
        }
        path.pop_back();
    };

    if (dest != source && !prevList[dest].empty()) {
        vector<int> path;
        dfs(dest, path);
    }

    memo[key] = result;
    return result;
}

// Update routing tables for a list of changed nodes
void Simulator::updateRoutingFromNodes(const vector<int>& changedNodes) {
    for (int node : changedNodes) {
        if (graph.nodes[node].active) {
            updateRoutingTable(node);
        }
    }
    printRoutingTables();
}

// Schedule an event by pushing it into the priority queue
void Simulator::scheduleEvent(const Event& event) {
    eventQueue.push(event);
}

// Generate a new packet and schedule its arrival at the source node
void Simulator::generatePacket(int source, int destination, int size, int priority, double creationTime) {
    Packet pkt(++packetCounter, source, destination, size, priority, creationTime);
    totalPacketsGenerated++;
    cout << "\n[GENERATION]: At time " << creationTime << " ms, generated Packet " << pkt.id
         << " from Node " << source << " to Node " << destination << " (size: " << size
         << "B, priority: " << priority << ")\n";
    Event evt(creationTime, Event::PACKET_ARRIVAL, source, pkt);
    scheduleEvent(evt);
}

// Main simulation loop
void Simulator::run() {
    cout << "=== Simulation Start ===\n";
    printNetworkTopology();
    printRoutingTables();

    while (!eventQueue.empty() && currentTime <= SIMULATION_END_TIME) {
        Event currentEvent = eventQueue.top(); eventQueue.pop();
        currentTime = currentEvent.time;

        switch (currentEvent.type) {
            case Event::PACKET_ARRIVAL:
                handlePacketArrival(currentEvent.nodeId, currentEvent.packet);
                break;
            case Event::PACKET_DEPARTURE:
                handlePacketDeparture(currentEvent.nodeId, currentEvent.packet);
                break;
            case Event::LINK_FAILURE:
                handleLinkFailure(currentEvent.link);
                break;
            case Event::LINK_RECOVERY:
                handleLinkRecovery(currentEvent.link);
                break;
            case Event::NODE_FAILURE:
                handleNodeFailure(currentEvent.nodeId);
                break;
            case Event::NODE_RECOVERY:
                handleNodeRecovery(currentEvent.nodeId);
                break;
            default:
                break;
        }
    }

    cout << "\n=== Simulation End (time " << currentTime << " ms) ===\n";
    printPerformanceReport();
}

// Handle packet arrival at a node
void Simulator::handlePacketArrival(int nodeId, const Packet& pkt) {
    cout << "\n[EVENT]: Time " << currentTime << " ms - PACKET_ARRIVAL at Node " << nodeId
         << " for Packet " << pkt.id << "\n";
    Node& node = graph.nodes[nodeId];

    if (!node.active) {
        cout << "   Node " << nodeId << " is inactive. Packet " << pkt.id << " dropped.\n";
        return;
    }

    if (nodeId == pkt.destination) {
        // Check if packet is a fragment or a full packet
        if (pkt.totalFragments > 1) {
            node.fragmentBuffer[pkt.id].push_back(pkt);
            if (static_cast<int>(node.fragmentBuffer[pkt.id].size()) == pkt.totalFragments) {
                // All fragments arrived
                cout << "   All fragments of Packet " << pkt.id << " have arrived at Destination Node "
                     << nodeId << ". Packet successfully reassembled.\n";
                double delay = currentTime - pkt.creationTime;
                totalPacketsDelivered++;
                sumOfEndToEndDelays += delay;
                node.fragmentBuffer.erase(pkt.id);
            }
            else {
                cout << "   Fragment " << pkt.fragmentId << "/" << pkt.totalFragments
                     << " of Packet " << pkt.id << " received. Awaiting others...\n";
            }
        }
        else {
            cout << "   Packet " << pkt.id << " reached destination " << nodeId << " fully intact.\n";
            double delay = currentTime - pkt.creationTime;
            totalPacketsDelivered++;
            sumOfEndToEndDelays += delay;
        }
        return;
    }

    // Not the destination:
    if (pkt.size > MTU) {
        auto fragments = fragmentPacket(pkt, MTU);
        cout << "   Packet " << pkt.id << " is larger than MTU. Fragmenting into "
             << fragments.size() << " fragments.\n";
        for (auto& frag : fragments) {
            node.enqueuePacket(frag);
            schedulePacketDeparture(nodeId, frag);
        }
    }
    else {
        node.enqueuePacket(pkt);
        schedulePacketDeparture(nodeId, pkt);
    }
}

// Handle packet departure from a node
void Simulator::handlePacketDeparture(int nodeId, const Packet& pkt) {
    cout << "\n[EVENT]: Time " << currentTime << " ms - PACKET_DEPARTURE from Node " << nodeId
         << " for Packet " << pkt.id << "\n";
    Node& node = graph.nodes[nodeId];

    if (!node.active || !graph.nodes[pkt.destination].active) {
        cout << "   Either Node " << nodeId << " or Destination " << pkt.destination
             << " is inactive. Packet " << pkt.id << " dropped.\n";
        return;
    }

    int nextHop = node.getNextHopForDestination(pkt.destination);
    if (nextHop == -1) {
        cout << "   No route from Node " << nodeId << " to Node " << pkt.destination
             << ". Packet " << pkt.id << " dropped.\n";
        return;
    }

    Link* link = graph.findLink(nodeId, nextHop);
    if (link == nullptr) {
        cout << "   No link from Node " << nodeId << " to Node " << nextHop
             << ". Packet " << pkt.id << " dropped.\n";
        return;
    }

    bernoulli_distribution lossDist(link->lossProbability);
    if (lossDist(rng)) {
        cout << "   PACKET LOSS: Packet " << pkt.id << " lost on link "
             << nodeId << "->" << nextHop << " (loss probability: " << link->lossProbability << ")\n";
        return;
    }

    double arrivalTime = currentTime + link->latency;
    cout << "   Forwarding Packet " << pkt.id << " (Size: " << pkt.size << "B, Priority: " << pkt.priority
         << ") from Node " << nodeId << " to Node " << nextHop << " over link [Bandwidth: "
         << link->bandwidth << "Mbps, Latency: " << link->latency << "ms]\n";

    // Track link utilization (ordered pair)
    int from = min(nodeId, nextHop);
    int to = max(nodeId, nextHop);
    linkUtilization[{from, to}]++;

    Event arrivalEvt(arrivalTime, Event::PACKET_ARRIVAL, nextHop, pkt);
    scheduleEvent(arrivalEvt);
}

// Handle link failure
void Simulator::handleLinkFailure(const Link& link) {
    cout << "\n[EVENT]: Time " << currentTime << " ms - LINK_FAILURE between Node "
         << link.from << " and Node " << link.to << "\n";
    graph.removeLink(link.from, link.to);
    cout << "   Link removed. Updating routing tables...\n";
    updateRoutingFromNodes({link.from, link.to});
}

// Handle link recovery
void Simulator::handleLinkRecovery(const Link& link) {
    cout << "\n[EVENT]: Time " << currentTime << " ms - LINK_RECOVERY between Node "
         << link.from << " and Node " << link.to << "\n";
    graph.addLink(link.from, link.to, link.bandwidth, link.latency, link.lossProbability);
    cout << "   Link restored. Updating routing tables...\n";
    updateRoutingFromNodes({link.from, link.to});
}

// Handle node failure
void Simulator::handleNodeFailure(int nodeId) {
    cout << "\n[EVENT]: Time " << currentTime << " ms - NODE_FAILURE at Node " << nodeId << "\n";
    graph.nodes[nodeId].active = false;
    graph.nodes[nodeId].clearQueue();
    for (int i = 0; i < graph.numNodes; ++i) {
        graph.nodes[i].routingTable[nodeId].clear();
    }
    cout << "   Node " << nodeId << " is now inactive. Packets queued there are dropped.\n";
    cout << "   Routing entries pointing to Node " << nodeId << " cleared.\n";
    printRoutingTables();
}

// Handle node recovery
void Simulator::handleNodeRecovery(int nodeId) {
    cout << "\n[EVENT]: Time " << currentTime << " ms - NODE_RECOVERY at Node " << nodeId << "\n";
    graph.nodes[nodeId].active = true;
    cout << "   Node " << nodeId << " is now active again.\n";
    updateRoutingTable(nodeId);
    printRoutingTables();
}

// Fragment a packet exceeding MTU into smaller packets
std::vector<Packet> Simulator::fragmentPacket(const Packet& pkt, int mtu) {
    std::vector<Packet> fragments;
    int totalFragments = (pkt.size + mtu - 1) / mtu;
    for (int i = 0; i < totalFragments; ++i) {
        Packet frag = pkt;
        frag.size = (i < totalFragments - 1) ? mtu : (pkt.size - i * mtu);
        frag.fragmentId = i + 1;
        frag.totalFragments = totalFragments;
        fragments.push_back(frag);
    }
    return fragments;
}

// Schedule packet departure after transmission delay
void Simulator::schedulePacketDeparture(int nodeId, const Packet& pkt) {
    Node& node = graph.nodes[nodeId];
    // Find any next hop to estimate departure time
    int nextHop = node.getNextHopForDestination(pkt.destination);
    double departureTime = currentTime;
    if (nextHop != -1) {
        Link* link = graph.findLink(nodeId, nextHop);
        if (link) {
            double transmissionDelay = (pkt.size * 8.0) / (link->bandwidth * 1000.0); // in ms
            departureTime += transmissionDelay;
            cout << "   Scheduling Packet " << pkt.id << " for departure from Node " << nodeId
                 << " after transmission delay of " << transmissionDelay << " ms.\n";
        }
    }
    else {
        cout << "   No next-hop route found at departure scheduling for Packet " << pkt.id
             << ", will drop at departure.\n";
    }

    Event departureEvt(departureTime, Event::PACKET_DEPARTURE, nodeId, pkt);
    scheduleEvent(departureEvt);
}

// Print the current network topology


// Print the performance metrics after simulation
void Simulator::printPerformanceReport() {
    cout << "\n--- Performance Report ---\n";
    cout << "Total Packets Generated: " << totalPacketsGenerated << "\n";
    cout << "Total Packets Delivered: " << totalPacketsDelivered << "\n";
    double deliveryRatio = (totalPacketsGenerated > 0) ? (static_cast<double>(totalPacketsDelivered) / totalPacketsGenerated) : 0.0;
    cout << "Packet Delivery Ratio: " << fixed << setprecision(2) << deliveryRatio * 100.0 << "%\n";
    double averageDelay = (totalPacketsDelivered > 0) ? (sumOfEndToEndDelays / totalPacketsDelivered) : 0.0;
    cout << "Average End-to-End Delay: " << fixed << setprecision(2) << averageDelay << " ms\n";

    cout << "\nLink Utilization (Packets Forwarded):\n";
    for (auto& lu : linkUtilization) {
        cout << "   Link (" << lu.first.first << "<->" << lu.first.second << "): " << lu.second << " packets\n";
    }
    cout << "-----------------------------------\n";
}
void Simulator::printNetworkTopology() {
    cout << "\n--- Network Topology ---\n";
    for (auto& link : graph.links) {
        cout << "Link: Node " << link.from << " <--> Node " << link.to
            << " [Bandwidth: " << link.bandwidth << "Mbps, Latency: " << link.latency
            << "ms, LossProb: " << link.lossProbability << "]\n";
    }
    cout << "-------------------------\n\n";
}

// Print routing tables for all nodes
void Simulator::printRoutingTables() {
    cout << "\n--- Current Routing Tables ---\n";
    for (int i = 0; i < graph.numNodes; ++i) {
        cout << "Node " << i << " (active: " << (graph.nodes[i].active ? "Yes" : "No") << "):\n";
        for (int d = 0; d < graph.numNodes; ++d) {
            if (d == i) continue;
            auto& nh = graph.nodes[i].routingTable[d];
            if (nh.empty()) {
                cout << "   Dest " << d << ": No Route\n";
            }
            else {
                cout << "   Dest " << d << ": Next Hops {";
                for (size_t k = 0; k < nh.size(); k++) {
                    cout << nh[k] << (k + 1 < nh.size() ? ", " : "");
                }
                cout << "}\n";
            }
        }
    }
    cout << "--------------------------------\n";
}
