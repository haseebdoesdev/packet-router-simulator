// tests/test_link.cpp
// Unit tests for Link class

#include "Link.h"
#include "Constants.h"
#include <iostream>
#include <cmath>

// External test framework functions
namespace TestFramework {
    extern void reportResult(const std::string& testName, bool passed);
}

void runLinkTests() {
    // Test 1: Default constructor
    {
        Link link;
        bool passed = (link.from == -1 && link.to == -1 && 
                       link.bandwidth == 0 && link.latency == 0);
        TestFramework::reportResult("Link default constructor", passed);
    }
    
    // Test 2: Parameterized constructor
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        bool passed = (link.from == 0 && link.to == 1 && 
                       std::abs(link.bandwidth - 1000.0) < 0.001 &&
                       std::abs(link.latency - 10.0) < 0.001 &&
                       std::abs(link.lossProbability - 0.05) < 0.001);
        TestFramework::reportResult("Link parameterized constructor", passed);
    }
    
    // Test 3: Getters work correctly
    {
        Link link(2, 5, 500.0, 20.0, 0.1);
        bool passed = (link.getFrom() == 2 && link.getTo() == 5 &&
                       std::abs(link.getBandwidth() - 500.0) < 0.001 &&
                       std::abs(link.getLatency() - 20.0) < 0.001 &&
                       std::abs(link.getLossProbability() - 0.1) < 0.001);
        TestFramework::reportResult("Link getters", passed);
    }
    
    // Test 4: Setters work correctly
    {
        Link link;
        link.setFrom(3);
        link.setTo(7);
        link.setBandwidth(2000.0);
        link.setLatency(15.0);
        link.setLossProbability(0.15);
        bool passed = (link.getFrom() == 3 && link.getTo() == 7 &&
                       std::abs(link.getBandwidth() - 2000.0) < 0.001);
        TestFramework::reportResult("Link setters", passed);
    }
    
    // Test 5: Initial load is zero
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        bool passed = (link.getCurrentLoad() == 0);
        TestFramework::reportResult("Link initial load is zero", passed);
    }
    
    // Test 6: Max capacity is set
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        bool passed = (link.getMaxCapacity() == MAX_LINK_CAPACITY);
        TestFramework::reportResult("Link max capacity set", passed);
    }
    
    // Test 7: Can accept packet when not full
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        bool passed = link.canAcceptPacket();
        TestFramework::reportResult("Link can accept packet initially", passed);
    }
    
    // Test 8: Try accept packet increases load
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        bool accepted = link.tryAcceptPacket();
        bool passed = accepted && (link.getCurrentLoad() == 1);
        TestFramework::reportResult("Link tryAcceptPacket increases load", passed);
    }
    
    // Test 9: Release packet decreases load
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        link.tryAcceptPacket();
        link.tryAcceptPacket();
        link.releasePacket();
        bool passed = (link.getCurrentLoad() == 1);
        TestFramework::reportResult("Link releasePacket decreases load", passed);
    }
    
    // Test 10: Cannot accept when at capacity
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        link.setMaxCapacity(2);
        link.tryAcceptPacket();
        link.tryAcceptPacket();
        bool passed = !link.canAcceptPacket();
        TestFramework::reportResult("Link cannot accept at capacity", passed);
    }
    
    // Test 11: Try accept fails at capacity
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        link.setMaxCapacity(1);
        link.tryAcceptPacket();
        bool accepted = link.tryAcceptPacket();
        bool passed = !accepted && (link.getCurrentLoad() == 1);
        TestFramework::reportResult("Link tryAcceptPacket fails at capacity", passed);
    }
    
    // Test 12: Available capacity calculation
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        link.setMaxCapacity(5);
        link.tryAcceptPacket();
        link.tryAcceptPacket();
        bool passed = (link.getAvailableCapacity() == 3);
        TestFramework::reportResult("Link available capacity", passed);
    }
    
    // Test 13: Congestion level calculation
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        link.setMaxCapacity(4);
        link.tryAcceptPacket();
        link.tryAcceptPacket();
        double congestion = link.getCongestionLevel();
        bool passed = std::abs(congestion - 0.5) < 0.001;
        TestFramework::reportResult("Link congestion level", passed);
    }
    
    // Test 14: Link active state
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        bool initialActive = link.isActive();
        link.setActive(false);
        bool passed = initialActive && !link.isActive();
        TestFramework::reportResult("Link active state", passed);
    }
    
    // Test 15: Release doesn't go below zero
    {
        Link link(0, 1, 1000.0, 10.0, 0.05);
        link.releasePacket(); // Should not crash or go negative
        bool passed = (link.getCurrentLoad() == 0);
        TestFramework::reportResult("Link release doesn't go negative", passed);
    }
}

