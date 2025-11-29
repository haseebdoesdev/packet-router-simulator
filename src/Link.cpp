// src/Link.cpp
#include "Link.h"

// Parameterized constructor
Link::Link(int from, int to, double bandwidth, double latency, double lossProbability)
    : from_(from), to_(to), bandwidth_(bandwidth), latency_(latency), 
      lossProbability_(lossProbability), currentLoad_(0), 
      maxCapacity_(MAX_LINK_CAPACITY), active_(true) {
    // Backward compatibility
    this->from = from;
    this->to = to;
    this->bandwidth = bandwidth;
    this->latency = latency;
    this->lossProbability = lossProbability;
}

// Default constructor
Link::Link()
    : from_(-1), to_(-1), bandwidth_(0), latency_(0), lossProbability_(0),
      currentLoad_(0), maxCapacity_(MAX_LINK_CAPACITY), active_(true) {
    // Backward compatibility
    this->from = -1;
    this->to = -1;
    this->bandwidth = 0;
    this->latency = 0;
    this->lossProbability = 0;
}

// Try to accept a packet on this link (congestion control)
bool Link::tryAcceptPacket() {
    if (currentLoad_ < maxCapacity_) {
        currentLoad_++;
        return true;
    }
    return false;
}

// Release a packet from this link
void Link::releasePacket() {
    if (currentLoad_ > 0) {
        currentLoad_--;
    }
}
