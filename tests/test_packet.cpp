// tests/test_packet.cpp
// Unit tests for Packet class

#include "Packet.h"
#include "Constants.h"
#include <iostream>
#include <cmath>

// External test framework functions
namespace TestFramework {
    extern void reportResult(const std::string& testName, bool passed);
}

void runPacketTests() {
    // Test 1: Default constructor
    {
        Packet pkt;
        bool passed = (pkt.id == -1 && pkt.source == -1 && pkt.destination == -1);
        TestFramework::reportResult("Packet default constructor", passed);
    }
    
    // Test 2: Parameterized constructor
    {
        Packet pkt(1, 0, 5, 1000, 3, 100.0);
        bool passed = (pkt.id == 1 && pkt.source == 0 && pkt.destination == 5 &&
                       pkt.size == 1000 && pkt.priority == 3 && 
                       std::abs(pkt.creationTime - 100.0) < 0.001);
        TestFramework::reportResult("Packet parameterized constructor", passed);
    }
    
    // Test 3: Getters work correctly
    {
        Packet pkt(2, 1, 4, 500, 5, 200.0);
        bool passed = (pkt.getId() == 2 && pkt.getSource() == 1 && 
                       pkt.getDestination() == 4 && pkt.getSize() == 500 &&
                       pkt.getPriority() == 5);
        TestFramework::reportResult("Packet getters", passed);
    }
    
    // Test 4: Setters work correctly
    {
        Packet pkt;
        pkt.setId(10);
        pkt.setSource(2);
        pkt.setDestination(8);
        pkt.setSize(2000);
        pkt.setPriority(7);
        bool passed = (pkt.getId() == 10 && pkt.getSource() == 2 &&
                       pkt.getDestination() == 8 && pkt.getSize() == 2000 &&
                       pkt.getPriority() == 7);
        TestFramework::reportResult("Packet setters", passed);
    }
    
    // Test 5: Fragment fields default values
    {
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        bool passed = (pkt.getFragmentId() == 0 && pkt.getTotalFragments() == 1);
        TestFramework::reportResult("Packet fragment defaults", passed);
    }
    
    // Test 6: Fragment fields can be set
    {
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        pkt.setFragmentId(2);
        pkt.setTotalFragments(5);
        bool passed = (pkt.getFragmentId() == 2 && pkt.getTotalFragments() == 5);
        TestFramework::reportResult("Packet fragment setters", passed);
    }
    
    // Test 7: Retry count starts at 0
    {
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        bool passed = (pkt.getRetryCount() == 0);
        TestFramework::reportResult("Packet retry count initial", passed);
    }
    
    // Test 8: Can retry when under limit
    {
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        bool passed = pkt.canRetry();
        TestFramework::reportResult("Packet can retry initially", passed);
    }
    
    // Test 9: Increment retry
    {
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        pkt.incrementRetry();
        pkt.incrementRetry();
        bool passed = (pkt.getRetryCount() == 2);
        TestFramework::reportResult("Packet increment retry", passed);
    }
    
    // Test 10: Cannot retry after max retries
    {
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        for (int i = 0; i < MAX_PACKET_RETRIES; ++i) {
            pkt.incrementRetry();
        }
        bool passed = !pkt.canRetry();
        TestFramework::reportResult("Packet cannot retry after max", passed);
    }
    
    // Test 11: Reset retry
    {
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        pkt.incrementRetry();
        pkt.incrementRetry();
        pkt.resetRetry();
        bool passed = (pkt.getRetryCount() == 0 && pkt.canRetry());
        TestFramework::reportResult("Packet reset retry", passed);
    }
    
    // Test 12: Acknowledged flag
    {
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        bool initial = !pkt.isAcknowledged();
        pkt.setAcknowledged(true);
        bool passed = initial && pkt.isAcknowledged();
        TestFramework::reportResult("Packet acknowledged flag", passed);
    }
    
    // Test 13: Timeout value
    {
        Packet pkt(1, 0, 1, 100, 1, 0.0);
        bool hasDefault = std::abs(pkt.getTimeout() - DEFAULT_PACKET_TIMEOUT) < 0.001;
        pkt.setTimeout(500.0);
        bool passed = hasDefault && std::abs(pkt.getTimeout() - 500.0) < 0.001;
        TestFramework::reportResult("Packet timeout", passed);
    }
}

