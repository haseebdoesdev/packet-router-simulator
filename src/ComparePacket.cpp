// src/ComparePacket.cpp
#include "ComparePacket.h"

bool ComparePacket::operator()(const Packet& a, const Packet& b) const {
    return a.priority < b.priority; // Higher priority first
}
