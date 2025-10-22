#include <iostream>
#include <chrono>
#include <unordered_map>
#include "unordered_map.h"

// Test performance of custom unordered_map
void benchmark_custom_map() {
    auto start = std::chrono::high_resolution_clock::now();
    
    custom::unordered_map<int, int> map;
    
    // Insert 100000 elements
    for (int i = 0; i < 100000; ++i) {
        map.insert(i, i * 2);
    }
    
    // Find all elements
    for (int i = 0; i < 100000; ++i) {
        auto* value = map.find(i);
        (void)value; // Avoid unused variable warning
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "Custom unordered_map time: " << duration.count() << " ms" << std::endl;
}

// Test performance of standard library unordered_map
void benchmark_std_map() {
    auto start = std::chrono::high_resolution_clock::now();
    
    std::unordered_map<int, int> map;
    
    // Insert 100000 elements
    for (int i = 0; i < 100000; ++i) {
        map[i] = i * 2;
    }
    
    // Find all elements
    for (int i = 0; i < 100000; ++i) {
        auto it = map.find(i);
        (void)it; // Avoid unused variable warning
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "std::unordered_map time: " << duration.count() << " ms" << std::endl;
}
int main() {
    std::cout << "start benchmark test...\n";
    
    benchmark_custom_map();
    benchmark_std_map();
    
    return 0;
}


