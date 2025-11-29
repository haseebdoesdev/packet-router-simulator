// src/Packet.cpp
#include "Packet.h"

// Parameterized constructor
Packet::Packet(int id, int source, int destination, int size, int priority, double creationTime)
    : id_(id), source_(source), destination_(destination), size_(size),
      priority_(priority), fragmentId_(0), totalFragments_(1), creationTime_(creationTime),
      retryCount_(0), timeout_(DEFAULT_PACKET_TIMEOUT), acknowledged_(false) {
    // Backward compatibility
    this->id = id;
    this->source = source;
    this->destination = destination;
    this->size = size;
    this->priority = priority;
    this->fragmentId = 0;
    this->totalFragments = 1;
    this->creationTime = creationTime;
}

// Default constructor
Packet::Packet()
    : id_(-1), source_(-1), destination_(-1), size_(-1), priority_(-1),
      fragmentId_(0), totalFragments_(1), creationTime_(0.0),
      retryCount_(0), timeout_(DEFAULT_PACKET_TIMEOUT), acknowledged_(false) {
    // Backward compatibility
    this->id = -1;
    this->source = -1;
    this->destination = -1;
    this->size = -1;
    this->priority = -1;
    this->fragmentId = 0;
    this->totalFragments = 1;
    this->creationTime = 0.0;
}
