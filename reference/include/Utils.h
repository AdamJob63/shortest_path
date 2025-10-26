#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <utility>
#include <string>
#include <chrono>

/**
 * @brief Utility functions for benchmarking and testing
 */
class Utils {
public:
    using QueryPair = std::pair<int, int>;  // (source, target)
    
    /**
     * @brief Generate random query pairs for testing
     * @param numVertices Number of vertices in graph
     * @param numQueries Number of queries to generate
     * @param seed Random seed for reproducibility
     * @return Vector of (source, target) pairs
     */
    static std::vector<QueryPair> generateRandomQueries(int numVertices, 
                                                        int numQueries,
                                                        unsigned int seed = 42);
    
    /**
     * @brief Format time duration in human-readable string
     * @param nanoseconds Time in nanoseconds
     * @return Formatted string
     */
    static std::string formatTime(long long nanoseconds);
    
    /**
     * @brief Format large numbers with thousand separators
     * @param num Number to format
     * @return Formatted string
     */
    static std::string formatNumber(long long num);
    
    /**
     * @brief Print a separator line
     * @param c Character to use
     * @param length Length of line
     */
    static void printSeparator(char c = '=', int length = 80);
    
    /**
     * @brief Print a header with separator lines
     * @param text Header text
     * @param c Character to use for separator
     */
    static void printHeader(const std::string& text, char c = '=');
    
    /**
     * @brief Timer class for measuring execution time
     */
    class Timer {
    public:
        Timer() : start(std::chrono::high_resolution_clock::now()) {}
        
        void reset() {
            start = std::chrono::high_resolution_clock::now();
        }
        
        long long elapsedNanoseconds() const {
            auto end = std::chrono::high_resolution_clock::now();
            return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        }
        
        double elapsedMilliseconds() const {
            return elapsedNanoseconds() / 1e6;
        }
        
        double elapsedSeconds() const {
            return elapsedNanoseconds() / 1e9;
        }
        
    private:
        std::chrono::high_resolution_clock::time_point start;
    };
};

#endif // UTILS_H
