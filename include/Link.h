// include/Link.h
#ifndef LINK_H
#define LINK_H

struct Link {
    int from;
    int to;
    double bandwidth; // in Mbps
    double latency;   // in milliseconds
    double lossProbability; // Packet loss rate

    Link(int _from, int _to, double _bandwidth, double _latency, double _lossProbability);
    Link();
};

#endif // LINK_H
