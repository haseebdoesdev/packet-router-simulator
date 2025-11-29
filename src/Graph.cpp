// src/Graph.cpp
#include "Graph.h"
#include <algorithm>
#include <iostream>
#include <array>
#include <random>
#include <vector>

using namespace std;

Graph::Graph(int _numNodes) : numNodes(_numNodes), nodes(), adjList(_numNodes) {
    for (int i = 0; i < numNodes; ++i) {
        nodes.emplace_back(i);
    }
}

Graph::Graph(int _numNodes, Topology topology) : numNodes(_numNodes), adjList(_numNodes) {
    for (int i = 0; i < numNodes; ++i) {
        nodes.emplace_back(i);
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
    }
    else {
        std::uniform_int_distribution<> bw100_dist(5, 50);
        while (true) {
            double candidate = bw100_dist(gen) * 100;
            if (static_cast<int>(candidate) % 500 != 0) {
                bandwidth = candidate;
                break;
            }
        }
    }
    std::uniform_real_distribution<> loss_dist(0.0, 0.25);
    double loss_probability = loss_dist(gen);
    std::uniform_int_distribution<> latency_dist(1, 10);
    double latency = latency_dist(gen) * 10;
    return { bandwidth, loss_probability, latency };
}
// Add a bidirectional link between two nodes
void Graph::addLink(int from, int to, double bandwidth, double latency, double lossProb) {
    links.emplace_back(from, to, bandwidth, latency, lossProb);
    adjList[from].emplace_back(to, latency);
    adjList[to].emplace_back(from, latency);
    nodes[from].neighbors.push_back(to);
    nodes[to].neighbors.push_back(from);
}

// Remove a bidirectional link between two nodes
bool Graph::removeLink(int from, int to) { // Changed return type to bool
    bool found = false;

    // Remove from links vector
    auto original_size = links.size();
    links.erase(
        remove_if(links.begin(), links.end(), [&](const Link& l) {
            return (l.from == from && l.to == to) || (l.from == to && l.to == from);
            }),
        links.end()
    );
    if (links.size() < original_size) {
        found = true;
    }

    if (found) {
        // Remove from adjacency list
        auto removeFromAdj = [&](int a, int b) {
            adjList[a].erase(
                remove_if(adjList[a].begin(), adjList[a].end(),
                    [&](const pair<int, double>& p) { return p.first == b; }),
                adjList[a].end()
            );
            };
        removeFromAdj(from, to);
        removeFromAdj(to, from);

        // Remove from neighbors
        auto removeNeighbor = [&](int a, int b) {
            nodes[a].neighbors.erase(
                remove(nodes[a].neighbors.begin(), nodes[a].neighbors.end(), b),
                nodes[a].neighbors.end()
            );
            };
        removeNeighbor(from, to);
        removeNeighbor(to, from);
    }

    return found;
}

// Find a link between two nodes; returns nullptr if not found
Link* Graph::findLink(int from, int to) {
    for (auto& link : links) {
        if ((link.from == from && link.to == to) || (link.from == to && link.to == from))
            return &link;
    }
    return nullptr;
}

void Graph::createMeshTopology() {
    for (int i = 0; i < numNodes; ++i) {
        for (int j = i + 1; j < numNodes; ++j) {
            auto params = generateParameters();
            double bandwidth = params[0];
            double lossProb = params[1];
            double latency = params[2];

            addLink(i, j, bandwidth, latency, lossProb);
        }
    }
}
    void Graph::createStarTopology() {
        if (numNodes < 2) {
            cout << "Star topology requires at least 2 nodes.\n";
            return;
        }
        int centralNode = 0;
        for (int i = 1; i < numNodes; ++i) {
            auto params = generateParameters();
            double bandwidth = params[0];
            double lossProb = params[1];
            double latency = params[2];

            addLink(centralNode, i, bandwidth, latency, lossProb);
        }
    }
    void Graph::createRingTopology() {
        if (numNodes < 3) {
            cout << "Ring topology requires at least 3 nodes.\n";
            return;
        }

        for (int i = 0; i < numNodes; ++i) {
            int next = (i + 1) % numNodes;
            auto params = generateParameters();
            double bandwidth = params[0];
            double lossProb = params[1];
            double latency = params[2];

            addLink(i, next, bandwidth, latency, lossProb);
        }
    }
    void Graph::createBusTopology() {
        for (int i = 0; i < numNodes - 1; ++i) {
            auto params = generateParameters();
            addLink(i, i + 1, params[0], params[2], params[1]);
        }
    }
    void Graph::createRandomTopology() {
        if (numNodes < 2) {
            cout << "Random topology requires at least 2 nodes.\n";
            return;
        }

        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<> prob_dist(0.0, 1.0);
        double connectionProbability = 0.3; // Adjust this probability as needed to control sparsity

        for (int i = 0; i < numNodes; ++i) {
            for (int j = i + 1; j < numNodes; ++j) {
                if (prob_dist(gen) < connectionProbability) {
                    if (!findLink(i, j)) { // Avoid creating duplicate links
                        auto params = generateParameters();
                        addLink(i, j, params[0], params[2], params[1]);
                        //cout << "LINK ADDED" << endl;
                    }
                }
            }
        }

        if (links.empty()) {
            for (int i = 0; i < numNodes - 1; ++i) {
                auto params = generateParameters();
                addLink(i, i + 1, params[0], params[2], params[1]);
            }
        }
    }

