// src/Link.cpp
#include "Link.h"

// Parameterized constructor
Link::Link(int _from, int _to, double _bandwidth, double _latency, double _lossProbability)
    : from(_from), to(_to), bandwidth(_bandwidth), latency(_latency), lossProbability(_lossProbability) {
}

// Default constructor
Link::Link()
    : from(-1), to(-1), bandwidth(0), latency(0), lossProbability(0) {
}
