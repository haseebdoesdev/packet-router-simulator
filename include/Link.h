// include/Link.h
#ifndef LINK_H
#define LINK_H

#include "Constants.h"

class Link {
private:
    int from_;
    int to_;
    double bandwidth_; // in Mbps
    double latency_;   // in milliseconds
    double lossProbability_; // Packet loss rate
    int currentLoad_; // Current number of packets in transit
    int maxCapacity_; // Maximum packets that can be in transit
    bool active_; // Whether the link is active

public:
    // Constructors
    Link(int from, int to, double bandwidth, double latency, double lossProbability);
    Link();

    // Getters
    int getFrom() const { return from_; }
    int getTo() const { return to_; }
    double getBandwidth() const { return bandwidth_; }
    double getLatency() const { return latency_; }
    double getLossProbability() const { return lossProbability_; }
    int getCurrentLoad() const { return currentLoad_; }
    int getMaxCapacity() const { return maxCapacity_; }
    bool isActive() const { return active_; }

    // Setters
    void setFrom(int from) { from_ = from; }
    void setTo(int to) { to_ = to; }
    void setBandwidth(double bandwidth) { bandwidth_ = bandwidth; }
    void setLatency(double latency) { latency_ = latency; }
    void setLossProbability(double lossProbability) { lossProbability_ = lossProbability; }
    void setMaxCapacity(int capacity) { maxCapacity_ = capacity; }
    void setActive(bool active) { active_ = active; }

    // Congestion control methods
    bool canAcceptPacket() const { return currentLoad_ < maxCapacity_; }
    bool tryAcceptPacket(); // Returns true if packet accepted, false if congested
    void releasePacket(); // Called when packet leaves the link
    int getAvailableCapacity() const { return maxCapacity_ - currentLoad_; }
    double getCongestionLevel() const { 
        return maxCapacity_ > 0 ? static_cast<double>(currentLoad_) / maxCapacity_ : 0.0; 
    }

    // Backward compatibility - public member access (deprecated)
    int from = -1;
    int to = -1;
    double bandwidth = 0.0;
    double latency = 0.0;
    double lossProbability = 0.0;
};

#endif // LINK_H
