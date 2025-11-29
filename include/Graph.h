// include/Graph.h
#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <utility>
#include <array> 
#include "Link.h"
#include "Node.h"


enum class Topology {Regular, Mesh, Star,Ring, Bus ,Random };

class Graph {
public:
    int numNodes;
    std::vector<Node> nodes; 
    std::vector<Link> links; 
    std::vector<std::vector<std::pair<int, double>>> adjList;
    Graph(int _numNodes);
    Graph(int _numNodes, Topology topology);
    void addLink(int from, int to, double bandwidth, double latency, double lossProb);
    bool removeLink(int from, int to);
    Link* findLink(int from, int to);

private:
    std::array<double, 3> generateParameters();
    void createMeshTopology();
    void createStarTopology();
    void createRingTopology();
    void createBusTopology(); 
    void createRandomTopology();
};



#endif // GRAPH_H
