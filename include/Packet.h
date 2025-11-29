// include/Packet.h
#ifndef PACKET_H
#define PACKET_H

struct Packet {
    int id;
    int source;
    int destination;
    int size; // in bytes
    int priority; // Higher value means higher priority
    int fragmentId; // For fragmentation
    int totalFragments;
    double creationTime; // Timestamp when packet was created

    Packet(int _id, int _source, int _destination, int _size, int _priority, double _creationTime);
    Packet();
};

#endif // PACKET_H
