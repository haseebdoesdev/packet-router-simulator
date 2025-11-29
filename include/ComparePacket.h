// include/ComparePacket.h
#ifndef COMPAREPACKET_H
#define COMPAREPACKET_H

#include "Packet.h"

struct ComparePacket {
    bool operator()(const Packet& a, const Packet& b) const;
};

#endif // COMPAREPACKET_H
