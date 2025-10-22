#pragma once 

#include <vector>
#include <functional>
#include <cstddef>

namespace custom {

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class unordered_map {
private:
    struct Node {
        Key key;
        Value value;
        Node *next;
        Node(const Key& k, const Value& v) : key(k), value(v), next(nullptr) {}
    };

    std::vector<Node*> buckets_;
    size_t size_ = 0;

    size_t bucket_index(const Key& key) const {
        return std::hash<Key>{}(key) % buckets_.size();
    }

    void clear() {
        for (auto& bucket : buckets_) {
            Node* current = bucket;
            while (current) {
                Node* next = current->next;
                delete current;
                current = next;
            }
            bucket = nullptr;
        }
        size_ = 0;
    }

    void check_rehash() {
        // Rehash when load factor exceeds 0.75
        if (size_ >= buckets_.size() * 0.75) {
            rehash(buckets_.size() * 2);
        }
    }

    void rehash(size_t new_bucket_count) {
        std::vector<Node*> old_buckets = std::move(buckets_);
        buckets_.assign(new_bucket_count, nullptr);
        size_ = 0;

        // Reinsert all elements
        for (auto& bucket : old_buckets) {
            Node* current = bucket;
            while (current) {
                Node* next = current->next;
                insert(current->key, current->value);
                delete current;
                current = next;
            }
        }
    }

public:
    // Constructor
    unordered_map(size_t bucket_count = 16) : buckets_(bucket_count, nullptr) {}

    ~unordered_map() {
        clear();
    }

    // Basic operations
    bool insert(const Key& key, const Value& value) {
        check_rehash();
        size_t idx = bucket_index(key);

        // Check if key already exists
        Node *current = buckets_[idx];
        while (current) {
            if (current->key == key) {
                return false; // Key already exists
            }
            current = current->next;
        }

        // Insert new node
        Node* new_node = new Node(key, value);
        new_node->next = buckets_[idx];
        buckets_[idx] = new_node;
        size_++;
        return true;
    }

    Value* find(const Key& key) {
        size_t idx = bucket_index(key);
        Node* current = buckets_[idx];
        while (current) {
            if (current->key == key) {
                return &current->value;
            }
            current = current->next;
        }
        return nullptr; // Not found
    }

    bool erase(const Key& key) {
        size_t idx = bucket_index(key);
        Node* current = buckets_[idx];
        Node* prev = nullptr;

        while (current) {
            if (current->key == key) {
                if (prev) {
                    prev->next = current->next;
                } else {
                    buckets_[idx] = current->next;
                }
                delete current;
                size_--;
                return true; // Successfully deleted
            }
            prev = current;
            current = current->next;
        }
        return false; // Not found
    }



    size_t size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }
};
} // namespace custom