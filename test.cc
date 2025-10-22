#include <iostream>
#include <cassert>
#include "unordered_map.h"

// Test basic operations
void test_basic_operations() {
    custom::unordered_map<int, std::string> map;
    
    // Test insertion
    assert(map.insert(1, "one"));
    assert(map.insert(2, "two"));
    assert(!map.insert(1, "duplicate")); // Duplicate insertion should fail
    
    // Test find
    auto* value = map.find(1);
    assert(value != nullptr);
    assert(*value == "one");
    
    assert(map.find(3) == nullptr); // Non-existent key
    
    // Test size
    assert(map.size() == 2);
    assert(!map.empty());
}

// Test erase operation
void test_erase() {
    custom::unordered_map<int, std::string> map;
    
    map.insert(1, "one");
    map.insert(2, "two");
    map.insert(3, "three");
    
    // Erase existing key
    assert(map.erase(2));
    assert(map.size() == 2);
    assert(map.find(2) == nullptr);
    
    // Erase non-existent key
    assert(!map.erase(4));
    assert(map.size() == 2);
}

// Test rehashing
void test_rehash() {
    custom::unordered_map<int, int> map;
    
    // Insert enough elements to trigger rehashing
    for (int i = 0; i < 20; i++) {
        map.insert(i, i * 2);
    }
    
    // Verify all elements can still be found
    for (int i = 0; i < 20; i++) {
        auto* value = map.find(i);
        assert(value != nullptr);
        assert(*value == i * 2);
    }
    
    assert(map.size() == 20);
}

int main() {
    test_basic_operations();

    test_erase();

    test_rehash();

    std::cout << "All tests passed!" << std::endl;

    return 0;
}