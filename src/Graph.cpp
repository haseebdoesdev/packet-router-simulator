// src/Graph.cpp
#include "Graph.h"
#include <algorithm>
#include <iostream>
#include <array>
#include <random>
#include <vector>
#include <fstream>
#include <iomanip>

Graph::Graph(int numNodes) 
    : numNodes_(numNodes), nodes_(), adjList_(numNodes) {
    for (int i = 0; i < numNodes_; ++i) {
        nodes_.emplace_back(i);
    }
    // Backward compatibility
    this->numNodes = numNodes;
    this->nodes = nodes_;
    this->adjList = adjList_;
}

Graph::Graph(int numNodes, Topology topology) 
    : numNodes_(numNodes), adjList_(numNodes) {
    for (int i = 0; i < numNodes_; ++i) {
        nodes_.emplace_back(i);
    }
    
    switch (topology) {
        case Topology::Mesh:
            createMeshTopology();
            break;
        case Topology::Star:
            createStarTopology();
            break;
        case Topology::Ring:
            createRingTopology();
            break;
        case Topology::Bus:
            createBusTopology();
            break;
        case Topology::Random:
            createRandomTopology();
            break;
        case Topology::Regular:
        default:
            break;
    }
    
    // Backward compatibility
    this->numNodes = numNodes;
    this->nodes = nodes_;
    this->links = links_;
    this->adjList = adjList_;
}

std::array<double, 3> Graph::generateParameters() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> prob_dist(0.0, 1.0);
    double prob = prob_dist(gen);

    double bandwidth;
    if (prob < 0.7) {
        std::uniform_int_distribution<> bw500_dist(1, 10);
        bandwidth = bw500_dist(gen) * 500;
    } else {
        std::uniform_int_distribution<> bw100_dist(5, 50);
        while (true) {
            double candidate = bw100_dist(gen) * 100;
            if (static_cast<int>(candidate) % 500 != 0) {
                bandwidth = candidate;
                break;
            }
        }
    }
    
    std::uniform_real_distribution<> loss_dist(MIN_LOSS_PROBABILITY, MAX_LOSS_PROBABILITY);
    double loss_probability = loss_dist(gen);
    
    std::uniform_int_distribution<> latency_dist(MIN_LATENCY_MS / 10, MAX_LATENCY_MS / 10);
    double latency = latency_dist(gen) * 10;
    
    return { bandwidth, loss_probability, latency };
}

// Add a bidirectional link between two nodes
void Graph::addLink(int from, int to, double bandwidth, double latency, double lossProb) {
    links_.emplace_back(from, to, bandwidth, latency, lossProb);
    adjList_[from].emplace_back(to, latency);
    adjList_[to].emplace_back(from, latency);
    nodes_[from].neighbors.push_back(to);
    nodes_[to].neighbors.push_back(from);
    
    // Backward compatibility
    this->links = links_;
    this->adjList = adjList_;
    this->nodes = nodes_;
}

// Remove a bidirectional link between two nodes
bool Graph::removeLink(int from, int to) {
    bool found = false;

    // Remove from links vector
    auto original_size = links_.size();
    links_.erase(
        std::remove_if(links_.begin(), links_.end(), [&](const Link& l) {
            return (l.from == from && l.to == to) || (l.from == to && l.to == from);
        }),
        links_.end()
    );
    if (links_.size() < original_size) {
        found = true;
    }

    if (found) {
        // Remove from adjacency list
        auto removeFromAdj = [&](int a, int b) {
            adjList_[a].erase(
                std::remove_if(adjList_[a].begin(), adjList_[a].end(),
                    [&](const std::pair<int, double>& p) { return p.first == b; }),
                adjList_[a].end()
            );
        };
        removeFromAdj(from, to);
        removeFromAdj(to, from);

        // Remove from neighbors
        auto removeNeighbor = [&](int a, int b) {
            nodes_[a].neighbors.erase(
                std::remove(nodes_[a].neighbors.begin(), nodes_[a].neighbors.end(), b),
                nodes_[a].neighbors.end()
            );
        };
        removeNeighbor(from, to);
        removeNeighbor(to, from);
    }

    // Backward compatibility
    this->links = links_;
    this->adjList = adjList_;
    this->nodes = nodes_;
    
    return found;
}

// Find a link between two nodes; returns nullptr if not found
Link* Graph::findLink(int from, int to) {
    for (auto& link : links_) {
        if ((link.from == from && link.to == to) || (link.from == to && link.to == from))
            return &link;
    }
    return nullptr;
}

const Link* Graph::findLink(int from, int to) const {
    for (const auto& link : links_) {
        if ((link.from == from && link.to == to) || (link.from == to && link.to == from))
            return &link;
    }
    return nullptr;
}

void Graph::createMeshTopology() {
    for (int i = 0; i < numNodes_; ++i) {
        for (int j = i + 1; j < numNodes_; ++j) {
            auto params = generateParameters();
            double bandwidth = params[0];
            double lossProb = params[1];
            double latency = params[2];
            addLink(i, j, bandwidth, latency, lossProb);
        }
    }
}

void Graph::createStarTopology() {
    if (numNodes_ < MIN_NETWORK_NODES) {
        std::cout << "Star topology requires at least " << MIN_NETWORK_NODES << " nodes.\n";
        return;
    }
    int centralNode = 0;
    for (int i = 1; i < numNodes_; ++i) {
        auto params = generateParameters();
        double bandwidth = params[0];
        double lossProb = params[1];
        double latency = params[2];
        addLink(centralNode, i, bandwidth, latency, lossProb);
    }
}

void Graph::createRingTopology() {
    if (numNodes_ < MIN_RING_NODES) {
        std::cout << "Ring topology requires at least " << MIN_RING_NODES << " nodes.\n";
        return;
    }

    for (int i = 0; i < numNodes_; ++i) {
        int next = (i + 1) % numNodes_;
        auto params = generateParameters();
        double bandwidth = params[0];
        double lossProb = params[1];
        double latency = params[2];
        addLink(i, next, bandwidth, latency, lossProb);
    }
}

void Graph::createBusTopology() {
    for (int i = 0; i < numNodes_ - 1; ++i) {
        auto params = generateParameters();
        addLink(i, i + 1, params[0], params[2], params[1]);
    }
}

void Graph::createRandomTopology() {
    if (numNodes_ < MIN_NETWORK_NODES) {
        std::cout << "Random topology requires at least " << MIN_NETWORK_NODES << " nodes.\n";
        return;
    }

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> prob_dist(0.0, 1.0);

    for (int i = 0; i < numNodes_; ++i) {
        for (int j = i + 1; j < numNodes_; ++j) {
            if (prob_dist(gen) < DEFAULT_CONNECTION_PROBABILITY) {
                if (!findLink(i, j)) {
                    auto params = generateParameters();
                    addLink(i, j, params[0], params[2], params[1]);
                }
            }
        }
    }

    // Ensure connectivity - create a minimum spanning path
    if (links_.empty()) {
        for (int i = 0; i < numNodes_ - 1; ++i) {
            auto params = generateParameters();
            addLink(i, i + 1, params[0], params[2], params[1]);
        }
    }
}

// Export topology to Graphviz DOT format
void Graph::exportToGraphviz(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing.\n";
        return;
    }

    out << "graph NetworkTopology {\n";
    out << "    // Graph settings\n";
    out << "    layout=neato;\n";
    out << "    overlap=false;\n";
    out << "    splines=true;\n";
    out << "    node [shape=circle, style=filled, fillcolor=lightblue];\n";
    out << "\n";

    // Output nodes
    out << "    // Nodes\n";
    for (int i = 0; i < numNodes_; ++i) {
        out << "    " << i << " [label=\"Node " << i << "\"";
        if (!nodes_[i].isActive()) {
            out << ", fillcolor=gray, style=\"filled,dashed\"";
        }
        out << "];\n";
    }
    out << "\n";

    // Output links
    out << "    // Links\n";
    for (const auto& link : links_) {
        out << "    " << link.from << " -- " << link.to;
        out << " [label=\"" << std::fixed << std::setprecision(0) << link.bandwidth << " Mbps\\n"
            << std::setprecision(1) << link.latency << " ms\"";
        
        // Color based on loss probability
        if (link.lossProbability > 0.15) {
            out << ", color=red";
        } else if (link.lossProbability > 0.05) {
            out << ", color=orange";
        } else {
            out << ", color=green";
        }
        out << "];\n";
    }

    out << "}\n";
    out.close();
    std::cout << "Topology exported to " << filename << "\n";
    std::cout << "To visualize, run: dot -Tpng " << filename << " -o topology.png\n";
}

// Export topology to JSON format
void Graph::exportToJSON(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing.\n";
        return;
    }

    out << "{\n";
    out << "  \"nodes\": [\n";
    for (int i = 0; i < numNodes_; ++i) {
        out << "    {\"id\": " << i << ", \"active\": " 
            << (nodes_[i].isActive() ? "true" : "false") << "}";
        if (i < numNodes_ - 1) out << ",";
        out << "\n";
    }
    out << "  ],\n";

    out << "  \"links\": [\n";
    for (size_t i = 0; i < links_.size(); ++i) {
        const auto& link = links_[i];
        out << "    {\"from\": " << link.from 
            << ", \"to\": " << link.to
            << ", \"bandwidth\": " << link.bandwidth
            << ", \"latency\": " << link.latency
            << ", \"lossProbability\": " << link.lossProbability << "}";
        if (i < links_.size() - 1) out << ",";
        out << "\n";
    }
    out << "  ]\n";
    out << "}\n";

    out.close();
    std::cout << "Topology exported to " << filename << "\n";
}

// Convert topology enum to string
std::string Graph::topologyToString(Topology topology) {
    switch (topology) {
        case Topology::Regular: return "Regular";
        case Topology::Mesh: return "Mesh";
        case Topology::Star: return "Star";
        case Topology::Ring: return "Ring";
        case Topology::Bus: return "Bus";
        case Topology::Random: return "Random";
        default: return "Unknown";
    }
}

// Convert string to topology enum
Topology Graph::stringToTopology(const std::string& str) {
    if (str == "Mesh") return Topology::Mesh;
    if (str == "Star") return Topology::Star;
    if (str == "Ring") return Topology::Ring;
    if (str == "Bus") return Topology::Bus;
    if (str == "Random") return Topology::Random;
    return Topology::Regular;
}
