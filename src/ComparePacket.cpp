// src/ComparePacket.cpp
#include "ComparePacket.h"

bool ComparePacket::operator()(const Packet& a, const Packet& b) const {
    // Use the getter if available, fallback to public member for backward compatibility
    return a.priority < b.priority; // Higher priority first (min-heap, so we invert)
}
