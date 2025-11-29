// include/Graph.h
#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <utility>
#include <array> 
#include <string>
#include <fstream>
#include "Link.h"
#include "Node.h"
#include "Constants.h"

enum class Topology { Regular, Mesh, Star, Ring, Bus, Random };

class Graph {
private:
    int numNodes_;
    std::vector<Node> nodes_; 
    std::vector<Link> links_; 
    std::vector<std::vector<std::pair<int, double>>> adjList_;

    // Private helper methods
    std::array<double, 3> generateParameters();
    void createMeshTopology();
    void createStarTopology();
    void createRingTopology();
    void createBusTopology(); 
    void createRandomTopology();

public:
    // Constructors
    explicit Graph(int numNodes);
    Graph(int numNodes, Topology topology);

    // Getters
    int getNumNodes() const { return numNodes_; }
    const std::vector<Node>& getNodes() const { return nodes_; }
    std::vector<Node>& getNodes() { return nodes_; }
    const std::vector<Link>& getLinks() const { return links_; }
    std::vector<Link>& getLinks() { return links_; }
    const std::vector<std::vector<std::pair<int, double>>>& getAdjList() const { return adjList_; }
    std::vector<std::vector<std::pair<int, double>>>& getAdjList() { return adjList_; }

    // Node access
    Node& getNode(int id) { return nodes_[id]; }
    const Node& getNode(int id) const { return nodes_[id]; }

    // Link operations
    void addLink(int from, int to, double bandwidth, double latency, double lossProb);
    bool removeLink(int from, int to);
    Link* findLink(int from, int to);
    const Link* findLink(int from, int to) const;

    // Visualization export
    void exportToGraphviz(const std::string& filename) const;
    void exportToJSON(const std::string& filename) const;

    // Topology helper
    static std::string topologyToString(Topology topology);
    static Topology stringToTopology(const std::string& str);

    // Backward compatibility - public member access (deprecated)
    int numNodes = 0;
    std::vector<Node> nodes;
    std::vector<Link> links;
    std::vector<std::vector<std::pair<int, double>>> adjList;
};

#endif // GRAPH_H
