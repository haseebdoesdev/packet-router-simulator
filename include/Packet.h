// include/Packet.h
#ifndef PACKET_H
#define PACKET_H

#include "Constants.h"

class Packet {
private:
    int id_;
    int source_;
    int destination_;
    int size_; // in bytes
    int priority_; // Higher value means higher priority
    int fragmentId_; // For fragmentation
    int totalFragments_;
    double creationTime_; // Timestamp when packet was created
    int retryCount_; // For retransmission
    double timeout_; // Timeout for ACK (in ms)
    bool acknowledged_; // Whether packet has been acknowledged

public:
    // Constructors
    Packet(int id, int source, int destination, int size, int priority, double creationTime);
    Packet();

    // Getters
    int getId() const { return id_; }
    int getSource() const { return source_; }
    int getDestination() const { return destination_; }
    int getSize() const { return size_; }
    int getPriority() const { return priority_; }
    int getFragmentId() const { return fragmentId_; }
    int getTotalFragments() const { return totalFragments_; }
    double getCreationTime() const { return creationTime_; }
    int getRetryCount() const { return retryCount_; }
    double getTimeout() const { return timeout_; }
    bool isAcknowledged() const { return acknowledged_; }

    // Setters
    void setId(int id) { id_ = id; }
    void setSource(int source) { source_ = source; }
    void setDestination(int destination) { destination_ = destination; }
    void setSize(int size) { size_ = size; }
    void setPriority(int priority) { priority_ = priority; }
    void setFragmentId(int fragmentId) { fragmentId_ = fragmentId; }
    void setTotalFragments(int totalFragments) { totalFragments_ = totalFragments; }
    void setCreationTime(double creationTime) { creationTime_ = creationTime; }
    void setTimeout(double timeout) { timeout_ = timeout; }
    void setAcknowledged(bool ack) { acknowledged_ = ack; }

    // Retransmission support
    bool canRetry() const { return retryCount_ < MAX_PACKET_RETRIES; }
    void incrementRetry() { retryCount_++; }
    void resetRetry() { retryCount_ = 0; }

    // Backward compatibility - public member access (deprecated, use getters/setters)
    // These will be removed in future versions
    int id = 0;
    int source = 0;
    int destination = 0;
    int size = 0;
    int priority = 0;
    int fragmentId = 0;
    int totalFragments = 1;
    double creationTime = 0.0;
};

#endif // PACKET_H
