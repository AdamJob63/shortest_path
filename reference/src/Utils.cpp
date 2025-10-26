#include "Utils.h"
#include <random>
#include <sstream>
#include <iomanip>
#include <iostream>

std::vector<Utils::QueryPair> Utils::generateRandomQueries(int numVertices, 
                                                            int numQueries,
                                                            unsigned int seed) {
    std::vector<QueryPair> queries;
    std::mt19937 gen(seed);
    std::uniform_int_distribution<> dis(0, numVertices - 1);
    
    for (int i = 0; i < numQueries; i++) {
        int source = dis(gen);
        int target = dis(gen);
        
        // Ensure source != target
        while (target == source) {
            target = dis(gen);
        }
        
        queries.push_back({source, target});
    }
    
    return queries;
}

std::string Utils::formatTime(long long nanoseconds) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    
    if (nanoseconds < 1000) {
        oss << nanoseconds << " ns";
    } else if (nanoseconds < 1000000) {
        oss << (nanoseconds / 1000.0) << " μs";
    } else if (nanoseconds < 1000000000) {
        oss << (nanoseconds / 1000000.0) << " ms";
    } else {
        oss << (nanoseconds / 1000000000.0) << " s";
    }
    
    return oss.str();
}

std::string Utils::formatNumber(long long num) {
    std::string numStr = std::to_string(num);
    std::string result;
    int count = 0;
    
    for (int i = numStr.length() - 1; i >= 0; i--) {
        if (count > 0 && count % 3 == 0) {
            result = ',' + result;
        }
        result = numStr[i] + result;
        count++;
    }
    
    return result;
}

void Utils::printSeparator(char c, int length) {
    std::cout << std::string(length, c) << std::endl;
}

void Utils::printHeader(const std::string& text, char c) {
    printSeparator(c);
    std::cout << text << std::endl;
    printSeparator(c);
}
