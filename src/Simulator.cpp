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
#include <fstream>
#include <cmath>
#include <numeric>

// Constructor
Simulator::Simulator(int numNodes, unsigned int seed, Topology topology)
    : graph(numNodes, topology), currentTime(0.0), packetCounter(0), rng(seed),
      totalPacketsGenerated(0), totalPacketsDelivered(0), totalPacketsLost(0),
      totalPacketsDroppedCongestion(0), totalPacketsDroppedBufferOverflow(0),
      totalRetransmissions(0), sumOfEndToEndDelays(0.0),
      lastDelay(0.0), sumOfJitter(0.0), jitterCount(0) {}

// Comparator for Event priority queue
bool Simulator::EventComparator::operator()(const Event& a, const Event& b) const {
    return a.time > b.time; // earlier events have higher priority
}

// Initialize routing tables for all active nodes
void Simulator::initializeRoutingTables() {
    for (int i = 0; i < graph.numNodes; ++i) {
        if (graph.nodes[i].isActive()) {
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
std::vector<std::vector<int>> Simulator::multiPathDijkstra(int source) {
    int n = graph.numNodes;
    std::vector<double> dist(n, std::numeric_limits<double>::infinity());
    std::vector<std::vector<int>> prevList(n);
    dist[source] = 0.0;

    std::priority_queue<DistNode, std::vector<DistNode>, std::greater<DistNode>> pq;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto [currentDist, u] = pq.top(); pq.pop();
        if (currentDist > dist[u]) continue;
        if (!graph.nodes[u].isActive()) continue;

        for (auto& [v, weight] : graph.adjList[u]) {
            if (!graph.nodes[v].isActive()) continue;
            double nd = dist[u] + weight;
            if (nd < dist[v]) {
                dist[v] = nd;
                prevList[v].clear();
                prevList[v].push_back(u);
                pq.push({nd, v});
            }
            else if (std::abs(nd - dist[v]) < EPSILON) {
                // Another shortest path found
                prevList[v].push_back(u);
            }
        }
    }
    return prevList;
}

// Update routing table for a specific node
void Simulator::updateRoutingTable(int source) {
    if (!graph.nodes[source].isActive()) return;
    
    // Clear the routing memoization cache (fixes the static memoization bug)
    routingMemo.clear();
    
    auto prevList = multiPathDijkstra(source);

    // For each destination, find all next-hops on the shortest paths
    for (int dest = 0; dest < graph.numNodes; ++dest) {
        if (dest == source) {
            graph.nodes[source].routingTable[dest].clear();
            continue;
        }
        if (!graph.nodes[dest].isActive()) {
            graph.nodes[source].routingTable[dest].clear();
            continue;
        }

        // Extract all next-hops from source to dest by examining all shortest paths
        std::vector<int> nextHops = findAllNextHops(source, dest, prevList);
        if (nextHops.empty()) {
            graph.nodes[source].routingTable[dest].clear();
        }
        else {
            // Deduplicate
            std::sort(nextHops.begin(), nextHops.end());
            nextHops.erase(std::unique(nextHops.begin(), nextHops.end()), nextHops.end());
            graph.nodes[source].routingTable[dest] = nextHops;
            // Initialize load balancing index
            if (!graph.nodes[source].nextHopIndex.count(dest))
                graph.nodes[source].nextHopIndex[dest] = 0;
        }
    }
}

// Recursively find all next-hops from source to dest using prevList
std::vector<int> Simulator::findAllNextHops(int source, int dest, const std::vector<std::vector<int>>& prevList) {
    std::vector<int> result;
    // If dest is unreachable (no predecessors and dist == inf), return empty
    if (prevList[dest].empty() && dest != source) {
        return result;
    }

    // Use instance memoization (non-static, cleared on routing updates)
    auto key = std::make_pair(source, dest);
    if (routingMemo.find(key) != routingMemo.end()) {
        return routingMemo[key];
    }

    std::function<void(int, std::vector<int>&)> dfs = [&](int current, std::vector<int>& path) {
        path.push_back(current);
        if (current == source) {
            if (path.size() >= 2) {
                // The next hop is the node after source in the path
                result.push_back(path[path.size() - 2]);
            }
            path.pop_back();
            return;
        }
        for (int p : prevList[current]) {
            dfs(p, path);
        }
        path.pop_back();
    };

    if (dest != source && !prevList[dest].empty()) {
        std::vector<int> path;
        dfs(dest, path);
    }

    routingMemo[key] = result;
    return result;
}

// Update routing tables for a list of changed nodes
void Simulator::updateRoutingFromNodes(const std::vector<int>& changedNodes) {
    // Clear global routing memo since topology changed
    routingMemo.clear();
    
    for (int node : changedNodes) {
        if (graph.nodes[node].isActive()) {
            updateRoutingTable(node);
        }
    }
    // Update all other nodes too since paths may have changed
    for (int i = 0; i < graph.numNodes; ++i) {
        if (graph.nodes[i].isActive()) {
            bool isChanged = false;
            for (int cn : changedNodes) {
                if (cn == i) { isChanged = true; break; }
            }
            if (!isChanged) {
                updateRoutingTable(i);
            }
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
    std::cout << "\n[GENERATION]: At time " << creationTime << " ms, generated Packet " << pkt.id
              << " from Node " << source << " to Node " << destination << " (size: " << size
              << "B, priority: " << priority << ")\n";
    Event evt(creationTime, Event::PACKET_ARRIVAL, source, pkt);
    scheduleEvent(evt);
}

// Main simulation loop
void Simulator::run() {
    std::cout << "=== Simulation Start ===\n";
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
            case Event::PACKET_TIMEOUT:
                handlePacketTimeout(currentEvent.nodeId, currentEvent.packet);
                break;
            case Event::ACK_RECEIVED:
                handleAckReceived(currentEvent.nodeId, currentEvent.packet);
                break;
            default:
                break;
        }
    }

    std::cout << "\n=== Simulation End (time " << currentTime << " ms) ===\n";
    printPerformanceReport();
}

// Reset the simulator
void Simulator::reset() {
    while (!eventQueue.empty()) eventQueue.pop();
    currentTime = 0.0;
    packetCounter = 0;
    totalPacketsGenerated = 0;
    totalPacketsDelivered = 0;
    totalPacketsLost = 0;
    totalPacketsDroppedCongestion = 0;
    totalPacketsDroppedBufferOverflow = 0;
    totalRetransmissions = 0;
    sumOfEndToEndDelays = 0.0;
    packetDelays.clear();
    lastDelay = 0.0;
    sumOfJitter = 0.0;
    jitterCount = 0;
    linkUtilization.clear();
    congestionEvents.clear();
    routingMemo.clear();
    pendingRetransmissions.clear();
}

// Handle packet arrival at a node
void Simulator::handlePacketArrival(int nodeId, const Packet& pkt) {
    std::cout << "\n[EVENT]: Time " << currentTime << " ms - PACKET_ARRIVAL at Node " << nodeId
              << " for Packet " << pkt.id << "\n";
    Node& node = graph.nodes[nodeId];

    if (!node.isActive()) {
        std::cout << "   Node " << nodeId << " is inactive. Packet " << pkt.id << " dropped.\n";
        totalPacketsLost++;
        return;
    }

    if (nodeId == pkt.destination) {
        // Check if packet is a fragment or a full packet
        if (pkt.totalFragments > 1) {
            node.fragmentBuffer[pkt.id].push_back(pkt);
            if (static_cast<int>(node.fragmentBuffer[pkt.id].size()) == pkt.totalFragments) {
                // All fragments arrived
                std::cout << "   All fragments of Packet " << pkt.id << " have arrived at Destination Node "
                          << nodeId << ". Packet successfully reassembled.\n";
                double delay = currentTime - pkt.creationTime;
                totalPacketsDelivered++;
                recordPacketDelay(delay);
                node.fragmentBuffer.erase(pkt.id);
                
                // Send ACK back to source
                sendAck(nodeId, pkt.source, pkt);
            }
            else {
                std::cout << "   Fragment " << pkt.fragmentId << "/" << pkt.totalFragments
                          << " of Packet " << pkt.id << " received. Awaiting others...\n";
            }
        }
        else {
            std::cout << "   Packet " << pkt.id << " reached destination " << nodeId << " fully intact.\n";
            double delay = currentTime - pkt.creationTime;
            totalPacketsDelivered++;
            recordPacketDelay(delay);
            
            // Send ACK back to source
            sendAck(nodeId, pkt.source, pkt);
        }
        return;
    }

    // Not the destination:
    if (pkt.size > MTU) {
        auto fragments = fragmentPacket(pkt, MTU);
        std::cout << "   Packet " << pkt.id << " is larger than MTU. Fragmenting into "
                  << fragments.size() << " fragments.\n";
        for (auto& frag : fragments) {
            if (node.enqueuePacket(frag)) {
                schedulePacketDeparture(nodeId, frag);
            } else {
                totalPacketsDroppedBufferOverflow++;
            }
        }
    }
    else {
        if (node.enqueuePacket(pkt)) {
            schedulePacketDeparture(nodeId, pkt);
        } else {
            totalPacketsDroppedBufferOverflow++;
        }
    }
}

// Handle packet departure from a node
void Simulator::handlePacketDeparture(int nodeId, const Packet& pkt) {
    std::cout << "\n[EVENT]: Time " << currentTime << " ms - PACKET_DEPARTURE from Node " << nodeId
              << " for Packet " << pkt.id << "\n";
    Node& node = graph.nodes[nodeId];

    if (!node.isActive() || !graph.nodes[pkt.destination].isActive()) {
        std::cout << "   Either Node " << nodeId << " or Destination " << pkt.destination
                  << " is inactive. Packet " << pkt.id << " dropped.\n";
        totalPacketsLost++;
        return;
    }

    int nextHop = node.getNextHopForDestination(pkt.destination);
    if (nextHop == -1) {
        std::cout << "   No route from Node " << nodeId << " to Node " << pkt.destination
                  << ". Packet " << pkt.id << " dropped.\n";
        totalPacketsLost++;
        return;
    }

    Link* link = graph.findLink(nodeId, nextHop);
    if (link == nullptr) {
        std::cout << "   No link from Node " << nodeId << " to Node " << nextHop
                  << ". Packet " << pkt.id << " dropped.\n";
        totalPacketsLost++;
        return;
    }

    // Congestion control check
    if (!link->canAcceptPacket()) {
        std::cout << "   CONGESTION: Link " << nodeId << "->" << nextHop << " is congested. ";
        
        // Try to find alternative path
        bool foundAlternative = false;
        auto& routingEntry = node.routingTable[pkt.destination];
        for (int altHop : routingEntry) {
            if (altHop != nextHop) {
                Link* altLink = graph.findLink(nodeId, altHop);
                if (altLink && altLink->canAcceptPacket()) {
                    nextHop = altHop;
                    link = altLink;
                    foundAlternative = true;
                    std::cout << "Rerouting via Node " << nextHop << ".\n";
                    break;
                }
            }
        }
        
        if (!foundAlternative) {
            std::cout << "Packet " << pkt.id << " dropped due to congestion.\n";
            totalPacketsDroppedCongestion++;
            updateCongestionMetrics(nodeId, nextHop);
            
            // Schedule retransmission if possible
            if (pkt.getRetryCount() < MAX_PACKET_RETRIES) {
                scheduleRetransmission(nodeId, pkt);
            }
            return;
        }
    }

    // Accept packet on link
    link->tryAcceptPacket();

    std::bernoulli_distribution lossDist(link->lossProbability);
    if (lossDist(rng)) {
        std::cout << "   PACKET LOSS: Packet " << pkt.id << " lost on link "
                  << nodeId << "->" << nextHop << " (loss probability: " << link->lossProbability << ")\n";
        totalPacketsLost++;
        link->releasePacket();
        
        // Schedule retransmission if possible
        if (pkt.getRetryCount() < MAX_PACKET_RETRIES) {
            scheduleRetransmission(nodeId, pkt);
        }
        return;
    }

    double arrivalTime = currentTime + link->latency;
    std::cout << "   Forwarding Packet " << pkt.id << " (Size: " << pkt.size << "B, Priority: " << pkt.priority
              << ") from Node " << nodeId << " to Node " << nextHop << " over link [Bandwidth: "
              << link->bandwidth << "Mbps, Latency: " << link->latency << "ms, Load: "
              << link->getCurrentLoad() << "/" << link->getMaxCapacity() << "]\n";

    // Track link utilization (ordered pair)
    int from = std::min(nodeId, nextHop);
    int to = std::max(nodeId, nextHop);
    linkUtilization[{from, to}]++;

    // Schedule link release event (packet leaves link after transmission)
    // For simplicity, release when packet arrives at next hop

    Event arrivalEvt(arrivalTime, Event::PACKET_ARRIVAL, nextHop, pkt);
    scheduleEvent(arrivalEvt);
    
    // Schedule link release (approximate - when packet arrives)
    // In a more detailed simulation, this would be separate
}

// Handle link failure
void Simulator::handleLinkFailure(const Link& link) {
    std::cout << "\n[EVENT]: Time " << currentTime << " ms - LINK_FAILURE between Node "
              << link.from << " and Node " << link.to << "\n";
    graph.removeLink(link.from, link.to);
    std::cout << "   Link removed. Updating routing tables...\n";
    updateRoutingFromNodes({link.from, link.to});
}

// Handle link recovery
void Simulator::handleLinkRecovery(const Link& link) {
    std::cout << "\n[EVENT]: Time " << currentTime << " ms - LINK_RECOVERY between Node "
              << link.from << " and Node " << link.to << "\n";
    graph.addLink(link.from, link.to, link.bandwidth, link.latency, link.lossProbability);
    std::cout << "   Link restored. Updating routing tables...\n";
    updateRoutingFromNodes({link.from, link.to});
}

// Handle node failure
void Simulator::handleNodeFailure(int nodeId) {
    std::cout << "\n[EVENT]: Time " << currentTime << " ms - NODE_FAILURE at Node " << nodeId << "\n";
    graph.nodes[nodeId].setActive(false);
    graph.nodes[nodeId].active = false; // backward compatibility
    graph.nodes[nodeId].clearQueue();
    for (int i = 0; i < graph.numNodes; ++i) {
        graph.nodes[i].routingTable[nodeId].clear();
    }
    std::cout << "   Node " << nodeId << " is now inactive. Packets queued there are dropped.\n";
    std::cout << "   Routing entries pointing to Node " << nodeId << " cleared.\n";
    
    // Clear routing memo since topology changed
    routingMemo.clear();
    printRoutingTables();
}

// Handle node recovery
void Simulator::handleNodeRecovery(int nodeId) {
    std::cout << "\n[EVENT]: Time " << currentTime << " ms - NODE_RECOVERY at Node " << nodeId << "\n";
    graph.nodes[nodeId].setActive(true);
    graph.nodes[nodeId].active = true; // backward compatibility
    std::cout << "   Node " << nodeId << " is now active again.\n";
    
    // Clear routing memo and update
    routingMemo.clear();
    updateRoutingTable(nodeId);
    printRoutingTables();
}

// Handle packet timeout (for retransmission)
void Simulator::handlePacketTimeout(int nodeId, const Packet& pkt) {
    std::cout << "\n[EVENT]: Time " << currentTime << " ms - PACKET_TIMEOUT at Node " << nodeId
              << " for Packet " << pkt.id << "\n";
    
    Node& node = graph.nodes[nodeId];
    if (node.hasPendingAck(pkt.id)) {
        std::cout << "   No ACK received for Packet " << pkt.id << ". ";
        
        // Find the pending packet for retransmission
        auto it = pendingRetransmissions.find(pkt.id);
        if (it != pendingRetransmissions.end()) {
            Packet retryPkt = it->second;
            retryPkt.incrementRetry();
            
            if (retryPkt.canRetry()) {
                std::cout << "Retransmitting (attempt " << retryPkt.getRetryCount() << "/" 
                          << MAX_PACKET_RETRIES << ").\n";
                totalRetransmissions++;
                
                Event retryEvt(currentTime, Event::PACKET_ARRIVAL, nodeId, retryPkt);
                scheduleEvent(retryEvt);
            } else {
                std::cout << "Max retries reached. Packet dropped.\n";
                totalPacketsLost++;
            }
            
            node.removePendingAck(pkt.id);
            pendingRetransmissions.erase(it);
        }
    }
}

// Handle ACK received
void Simulator::handleAckReceived(int nodeId, const Packet& pkt) {
    std::cout << "\n[EVENT]: Time " << currentTime << " ms - ACK_RECEIVED at Node " << nodeId
              << " for Packet " << pkt.id << "\n";
    
    Node& node = graph.nodes[nodeId];
    node.removePendingAck(pkt.id);
    pendingRetransmissions.erase(pkt.id);
    std::cout << "   Acknowledgment received. Packet " << pkt.id << " confirmed delivered.\n";
}

// Fragment a packet exceeding MTU into smaller packets
std::vector<Packet> Simulator::fragmentPacket(const Packet& pkt, int mtu) {
    std::vector<Packet> fragments;
    int totalFragments = (pkt.size + mtu - 1) / mtu;
    for (int i = 0; i < totalFragments; ++i) {
        Packet frag = pkt;
        frag.size = (i < totalFragments - 1) ? mtu : (pkt.size - i * mtu);
        frag.setSize(frag.size);
        frag.fragmentId = i + 1;
        frag.setFragmentId(i + 1);
        frag.totalFragments = totalFragments;
        frag.setTotalFragments(totalFragments);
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
            std::cout << "   Scheduling Packet " << pkt.id << " for departure from Node " << nodeId
                      << " after transmission delay of " << transmissionDelay << " ms.\n";
        }
    }
    else {
        std::cout << "   No next-hop route found at departure scheduling for Packet " << pkt.id
                  << ", will drop at departure.\n";
    }

    Event departureEvt(departureTime, Event::PACKET_DEPARTURE, nodeId, pkt);
    scheduleEvent(departureEvt);
}

// Schedule retransmission for a failed packet
void Simulator::scheduleRetransmission(int nodeId, const Packet& pkt) {
    Packet retryPkt = pkt;
    retryPkt.incrementRetry();
    
    if (!retryPkt.canRetry()) {
        std::cout << "   Max retries reached for Packet " << pkt.id << ". Giving up.\n";
        return;
    }
    
    double retryTime = currentTime + DEFAULT_PACKET_TIMEOUT;
    std::cout << "   Scheduling retransmission for Packet " << pkt.id << " at time " << retryTime 
              << " ms (retry " << retryPkt.getRetryCount() << "/" << MAX_PACKET_RETRIES << ").\n";
    
    pendingRetransmissions[pkt.id] = retryPkt;
    graph.nodes[nodeId].addPendingAck(pkt.id, retryTime);
    
    Event timeoutEvt(retryTime, Event::PACKET_TIMEOUT, nodeId, retryPkt);
    scheduleEvent(timeoutEvt);
    
    totalRetransmissions++;
}

// Send acknowledgment back to source
void Simulator::sendAck(int fromNode, int toNode, const Packet& originalPkt) {
    // Create a small ACK packet
    Packet ackPkt(-originalPkt.id, fromNode, toNode, 64, 10, currentTime); // High priority ACK
    
    // Calculate ACK arrival time (simplified - direct path)
    double ackDelay = 0.0;
    int current = fromNode;
    while (current != toNode) {
        int nextHop = graph.nodes[current].getNextHopForDestination(toNode);
        if (nextHop == -1) break;
        
        Link* link = graph.findLink(current, nextHop);
        if (link) {
            ackDelay += link->latency;
        }
        current = nextHop;
        if (current == fromNode) break; // Prevent infinite loop
    }
    
    if (ackDelay > 0) {
        Event ackEvt(currentTime + ackDelay, Event::ACK_RECEIVED, toNode, originalPkt);
        scheduleEvent(ackEvt);
    }
}

// Check link congestion
bool Simulator::checkLinkCongestion(int from, int to) {
    Link* link = graph.findLink(from, to);
    return link && !link->canAcceptPacket();
}

// Update congestion metrics
void Simulator::updateCongestionMetrics(int from, int to) {
    int f = std::min(from, to);
    int t = std::max(from, to);
    congestionEvents[{f, t}]++;
}

// Record packet delay for jitter calculation
void Simulator::recordPacketDelay(double delay) {
    sumOfEndToEndDelays += delay;
    packetDelays.push_back(delay);
    
    // Calculate jitter (variation in delay)
    if (lastDelay > 0) {
        sumOfJitter += std::abs(delay - lastDelay);
        jitterCount++;
    }
    lastDelay = delay;
}

// Calculate throughput
double Simulator::calculateThroughput() const {
    if (currentTime <= 0) return 0.0;
    return (totalPacketsDelivered * 1000.0) / currentTime; // packets per second
}

// Calculate average delay
double Simulator::calculateAverageDelay() const {
    return (totalPacketsDelivered > 0) ? (sumOfEndToEndDelays / totalPacketsDelivered) : 0.0;
}

// Calculate jitter
double Simulator::calculateJitter() const {
    return (jitterCount > 0) ? (sumOfJitter / jitterCount) : 0.0;
}

// Calculate packet loss rate
double Simulator::calculatePacketLossRate() const {
    int totalSent = totalPacketsGenerated;
    if (totalSent <= 0) return 0.0;
    return static_cast<double>(totalPacketsLost) / totalSent * 100.0;
}

// Print the performance metrics after simulation
void Simulator::printPerformanceReport() const {
    std::cout << "\n╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                    PERFORMANCE REPORT                        ║\n";
    std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
    
    std::cout << "║ PACKET STATISTICS                                            ║\n";
    std::cout << "║   Total Packets Generated:        " << std::setw(8) << totalPacketsGenerated << "                   ║\n";
    std::cout << "║   Total Packets Delivered:        " << std::setw(8) << totalPacketsDelivered << "                   ║\n";
    std::cout << "║   Total Packets Lost:             " << std::setw(8) << totalPacketsLost << "                   ║\n";
    std::cout << "║   Dropped (Congestion):           " << std::setw(8) << totalPacketsDroppedCongestion << "                   ║\n";
    std::cout << "║   Dropped (Buffer Overflow):      " << std::setw(8) << totalPacketsDroppedBufferOverflow << "                   ║\n";
    std::cout << "║   Total Retransmissions:          " << std::setw(8) << totalRetransmissions << "                   ║\n";
    
    std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
    std::cout << "║ PERFORMANCE METRICS                                          ║\n";
    
    double deliveryRatio = (totalPacketsGenerated > 0) ? 
        (static_cast<double>(totalPacketsDelivered) / totalPacketsGenerated) * 100.0 : 0.0;
    std::cout << "║   Packet Delivery Ratio:      " << std::fixed << std::setprecision(2) 
              << std::setw(8) << deliveryRatio << "%                  ║\n";
    
    double avgDelay = calculateAverageDelay();
    std::cout << "║   Average End-to-End Delay:   " << std::setw(8) << avgDelay << " ms                ║\n";
    
    double throughput = (currentTime > 0) ? (totalPacketsDelivered * 1000.0 / currentTime) : 0.0;
    std::cout << "║   Throughput:                 " << std::setw(8) << throughput << " pkt/s              ║\n";
    
    double jitter = (jitterCount > 0) ? (sumOfJitter / jitterCount) : 0.0;
    std::cout << "║   Average Jitter:             " << std::setw(8) << jitter << " ms                ║\n";
    
    double lossRate = (totalPacketsGenerated > 0) ? 
        (static_cast<double>(totalPacketsLost) / totalPacketsGenerated) * 100.0 : 0.0;
    std::cout << "║   Packet Loss Rate:           " << std::setw(8) << lossRate << "%                  ║\n";
    
    std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
    std::cout << "║ LINK UTILIZATION                                             ║\n";
    
    for (const auto& lu : linkUtilization) {
        std::cout << "║   Link (" << lu.first.first << " <-> " << lu.first.second 
                  << "): " << std::setw(6) << lu.second << " packets";
        
        // Show congestion events if any
        auto congIt = congestionEvents.find(lu.first);
        if (congIt != congestionEvents.end() && congIt->second > 0) {
            std::cout << " [" << congIt->second << " congestion events]";
        }
        std::cout << std::string(std::max(0, 20 - static_cast<int>(std::to_string(lu.second).length())), ' ') << "║\n";
    }
    
    // Show delay distribution if we have data
    if (!packetDelays.empty()) {
        std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
        std::cout << "║ DELAY DISTRIBUTION                                           ║\n";
        
        std::vector<double> sortedDelays = packetDelays;
        std::sort(sortedDelays.begin(), sortedDelays.end());
        
        double minDelay = sortedDelays.front();
        double maxDelay = sortedDelays.back();
        double medianDelay = sortedDelays[sortedDelays.size() / 2];
        
        size_t p95Idx = static_cast<size_t>(sortedDelays.size() * 0.95);
        double p95Delay = sortedDelays[std::min(p95Idx, sortedDelays.size() - 1)];
        
        std::cout << "║   Min Delay:     " << std::setw(8) << minDelay << " ms                            ║\n";
        std::cout << "║   Max Delay:     " << std::setw(8) << maxDelay << " ms                            ║\n";
        std::cout << "║   Median Delay:  " << std::setw(8) << medianDelay << " ms                            ║\n";
        std::cout << "║   95th %ile:     " << std::setw(8) << p95Delay << " ms                            ║\n";
    }
    
    std::cout << "╚══════════════════════════════════════════════════════════════╝\n";
}

// Print the current network topology
void Simulator::printNetworkTopology() const {
    std::cout << "\n--- Network Topology ---\n";
    for (const auto& link : graph.links) {
        std::cout << "Link: Node " << link.from << " <--> Node " << link.to
                  << " [Bandwidth: " << link.bandwidth << "Mbps, Latency: " << link.latency
                  << "ms, LossProb: " << link.lossProbability << "]\n";
    }
    std::cout << "-------------------------\n\n";
}

// Print routing tables for all nodes
void Simulator::printRoutingTables() const {
    std::cout << "\n--- Current Routing Tables ---\n";
    for (int i = 0; i < graph.numNodes; ++i) {
        std::cout << "Node " << i << " (active: " << (graph.nodes[i].isActive() ? "Yes" : "No") << "):\n";
        for (int d = 0; d < graph.numNodes; ++d) {
            if (d == i) continue;
            auto it = graph.nodes[i].routingTable.find(d);
            if (it == graph.nodes[i].routingTable.end() || it->second.empty()) {
                std::cout << "   Dest " << d << ": No Route\n";
            }
            else {
                std::cout << "   Dest " << d << ": Next Hops {";
                for (size_t k = 0; k < it->second.size(); k++) {
                    std::cout << it->second[k] << (k + 1 < it->second.size() ? ", " : "");
                }
                std::cout << "}\n";
            }
        }
    }
    std::cout << "--------------------------------\n";
}

// Export topology to Graphviz format
void Simulator::exportTopologyToGraphviz(const std::string& filename) const {
    graph.exportToGraphviz(filename);
}

// Export metrics to CSV
void Simulator::exportMetricsToCSV(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing.\n";
        return;
    }

    out << "Metric,Value\n";
    out << "Total Packets Generated," << totalPacketsGenerated << "\n";
    out << "Total Packets Delivered," << totalPacketsDelivered << "\n";
    out << "Total Packets Lost," << totalPacketsLost << "\n";
    out << "Packets Dropped (Congestion)," << totalPacketsDroppedCongestion << "\n";
    out << "Packets Dropped (Buffer Overflow)," << totalPacketsDroppedBufferOverflow << "\n";
    out << "Total Retransmissions," << totalRetransmissions << "\n";
    
    double deliveryRatio = (totalPacketsGenerated > 0) ? 
        (static_cast<double>(totalPacketsDelivered) / totalPacketsGenerated) * 100.0 : 0.0;
    out << "Delivery Ratio (%)," << deliveryRatio << "\n";
    out << "Average Delay (ms)," << calculateAverageDelay() << "\n";
    out << "Throughput (pkt/s)," << (currentTime > 0 ? totalPacketsDelivered * 1000.0 / currentTime : 0) << "\n";
    out << "Jitter (ms)," << (jitterCount > 0 ? sumOfJitter / jitterCount : 0) << "\n";

    out << "\nLink,Packets Forwarded,Congestion Events\n";
    for (const auto& lu : linkUtilization) {
        int congEvents = 0;
        auto it = congestionEvents.find(lu.first);
        if (it != congestionEvents.end()) congEvents = it->second;
        out << lu.first.first << "-" << lu.first.second << "," << lu.second << "," << congEvents << "\n";
    }

    out.close();
    std::cout << "Metrics exported to " << filename << "\n";
}
