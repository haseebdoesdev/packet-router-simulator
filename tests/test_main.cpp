// tests/test_main.cpp
// Main test runner for Network Packet Routing Simulator

#include <iostream>
#include <vector>
#include <string>
#include <functional>

// Forward declarations of test functions
void runPacketTests();
void runLinkTests();
void runNodeTests();
void runGraphTests();
void runRoutingTests();

// Simple test framework
namespace TestFramework {
    int totalTests = 0;
    int passedTests = 0;
    int failedTests = 0;
    std::vector<std::string> failedTestNames;

    void reportResult(const std::string& testName, bool passed) {
        totalTests++;
        if (passed) {
            passedTests++;
            std::cout << "  [PASS] " << testName << std::endl;
        } else {
            failedTests++;
            failedTestNames.push_back(testName);
            std::cout << "  [FAIL] " << testName << std::endl;
        }
    }

    void printSummary() {
        std::cout << "\n";
        std::cout << "╔══════════════════════════════════════════════════════════════╗\n";
        std::cout << "║                      TEST SUMMARY                            ║\n";
        std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
        std::cout << "║   Total Tests:  " << totalTests << std::string(45 - std::to_string(totalTests).length(), ' ') << "║\n";
        std::cout << "║   Passed:       " << passedTests << std::string(45 - std::to_string(passedTests).length(), ' ') << "║\n";
        std::cout << "║   Failed:       " << failedTests << std::string(45 - std::to_string(failedTests).length(), ' ') << "║\n";
        
        if (failedTests > 0) {
            std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
            std::cout << "║   Failed Tests:                                              ║\n";
            for (const auto& name : failedTestNames) {
                std::cout << "║     - " << name << std::string(55 - name.length(), ' ') << "║\n";
            }
        }
        
        std::cout << "╚══════════════════════════════════════════════════════════════╝\n";
        
        if (failedTests == 0) {
            std::cout << "\n✓ All tests passed!\n";
        } else {
            std::cout << "\n✗ Some tests failed.\n";
        }
    }

    void reset() {
        totalTests = 0;
        passedTests = 0;
        failedTests = 0;
        failedTestNames.clear();
    }
}

// Assert macros
#define ASSERT_TRUE(condition, testName) \
    TestFramework::reportResult(testName, (condition))

#define ASSERT_FALSE(condition, testName) \
    TestFramework::reportResult(testName, !(condition))

#define ASSERT_EQUAL(expected, actual, testName) \
    TestFramework::reportResult(testName, (expected) == (actual))

#define ASSERT_NOT_EQUAL(expected, actual, testName) \
    TestFramework::reportResult(testName, (expected) != (actual))

#define ASSERT_NEAR(expected, actual, epsilon, testName) \
    TestFramework::reportResult(testName, std::abs((expected) - (actual)) < (epsilon))

int main() {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║         NETWORK SIMULATOR UNIT TESTS                         ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";

    std::cout << "Running Packet Tests...\n";
    runPacketTests();
    
    std::cout << "\nRunning Link Tests...\n";
    runLinkTests();
    
    std::cout << "\nRunning Node Tests...\n";
    runNodeTests();
    
    std::cout << "\nRunning Graph Tests...\n";
    runGraphTests();
    
    std::cout << "\nRunning Routing Tests...\n";
    runRoutingTests();
    
    TestFramework::printSummary();
    
    return TestFramework::failedTests > 0 ? 1 : 0;
}

