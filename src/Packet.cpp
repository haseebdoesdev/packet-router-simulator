// src/Packet.cpp
#include "Packet.h"

// Parameterized constructor
Packet::Packet(int _id, int _source, int _destination, int _size, int _priority, double _creationTime)
    : id(_id), source(_source), destination(_destination), size(_size),
      priority(_priority), fragmentId(0), totalFragments(1), creationTime(_creationTime) {
}

// Default constructor
Packet::Packet()
    : id(-1), source(-1), destination(-1), size(-1), priority(-1),
      fragmentId(0), totalFragments(1), creationTime(0.0) {
}
