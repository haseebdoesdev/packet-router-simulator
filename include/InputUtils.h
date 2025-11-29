// include/InputUtils.h
#ifndef INPUTUTILS_H
#define INPUTUTILS_H

#include <iostream>
#include <limits>
#include <string>
#include <functional>

namespace InputUtils {

// Clear input stream and ignore remaining characters
inline void clearInputStream() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Get a validated integer within a range
inline int getIntInRange(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail() || value < min || value > max) {
            clearInputStream();
            std::cout << "Invalid input. Please enter a number between " 
                      << min << " and " << max << ".\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

// Get a positive integer
inline int getPositiveInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail() || value <= 0) {
            clearInputStream();
            std::cout << "Invalid input. Please enter a positive integer.\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

// Get a non-negative integer
inline int getNonNegativeInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail() || value < 0) {
            clearInputStream();
            std::cout << "Invalid input. Please enter a non-negative integer.\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

// Get a positive double
inline double getPositiveDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail() || value <= 0) {
            clearInputStream();
            std::cout << "Invalid input. Please enter a positive number.\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

// Get a non-negative double
inline double getNonNegativeDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail() || value < 0) {
            clearInputStream();
            std::cout << "Invalid input. Please enter a non-negative number.\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

// Get a probability value (0 to 1)
inline double getProbability(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail() || value < 0.0 || value > 1.0) {
            clearInputStream();
            std::cout << "Invalid input. Please enter a number between 0 and 1.\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

// Get a valid node ID
inline int getNodeId(const std::string& prompt, int maxNodes) {
    return getIntInRange(prompt, 0, maxNodes - 1);
}

// Get a valid node ID different from another node
inline int getNodeIdDifferentFrom(const std::string& prompt, int maxNodes, int excludeNode) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail() || value < 0 || value >= maxNodes || value == excludeNode) {
            clearInputStream();
            std::cout << "Invalid node ID. Please enter a value between 0 and " 
                      << (maxNodes - 1) << ", different from " << excludeNode << ".\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

// Get any integer
inline int getInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            clearInputStream();
            std::cout << "Invalid input. Please enter an integer.\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

// Get a double value
inline double getDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            clearInputStream();
            std::cout << "Invalid input. Please enter a number.\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

// Get a string
inline std::string getString(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

// Get yes/no confirmation
inline bool getYesNo(const std::string& prompt) {
    char value;
    while (true) {
        std::cout << prompt << " (y/n): ";
        std::cin >> value;
        clearInputStream();
        if (value == 'y' || value == 'Y') return true;
        if (value == 'n' || value == 'N') return false;
        std::cout << "Invalid input. Please enter 'y' or 'n'.\n";
    }
}

// Template for custom validation
template<typename T>
T getValidated(const std::string& prompt, 
               std::function<bool(T)> validator, 
               const std::string& errorMsg) {
    T value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail() || !validator(value)) {
            clearInputStream();
            std::cout << errorMsg << "\n";
        } else {
            clearInputStream();
            return value;
        }
    }
}

} // namespace InputUtils

#endif // INPUTUTILS_H

