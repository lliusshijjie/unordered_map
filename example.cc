#include <iostream>
#include <string>
#include "unordered_map.h"

int main() {
    // Create a string to integer mapping
    custom::unordered_map<std::string, int> word_count;
    
    // Insert some words and their counts
    word_count.insert("hello", 5);
    word_count.insert("world", 3);
    word_count.insert("cpp", 10);
    word_count.insert("programming", 7);
    
    // Find and print word counts
    std::cout << "Word counts:" << std::endl;
    
    auto* count = word_count.find("hello");
    if (count) {
        std::cout << "hello: " << *count << std::endl;
    }
    
    count = word_count.find("world");
    if (count) {
        std::cout << "world: " << *count << std::endl;
    }
    
    count = word_count.find("cpp");
    if (count) {
        std::cout << "cpp: " << *count << std::endl;
    }
    
    // Find non-existent word
    count = word_count.find("java");
    if (count) {
        std::cout << "java: " << *count << std::endl;
    } else {
        std::cout << "java not found" << std::endl;
    }
    
    std::cout << "Total " << word_count.size() << " words" << std::endl;
    
    return 0;
}