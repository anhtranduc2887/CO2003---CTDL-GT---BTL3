#ifndef DSA_LINEAR_PROBING_HASH_TABLE_H
#define DSA_LINEAR_PROBING_HASH_TABLE_H
#include "support/IHashTable.h"
#include <vector>
using namespace std;

// Q1: fixed-capacity linear probing, without erase or resizing.
// Students choose the private representation and hash function.
class LinearProbingHashTable : public IHashTable {
private:
    // TODO Q1: slots, occupancy, hash function and private helpers.
    struct slot{
        bool occupied = false;
        string key;
        int value = 0;
    };
    vector<slot> slots;
    size_t capacity;
    size_t  hashKey(const string& key) const{
        unsigned long long hashValue = 0;
        for(unsigned char c : key){
            hashValue = hashValue * 37 + c;
        }
        hashValue %= this->capacity;
        return (size_t)hashValue;
    }
public:
    explicit LinearProbingHashTable(std::size_t capacity = 101) {
        // TODO Q1
        if(capacity == 0) capacity = 1;
        this->capacity = capacity;
        slots.resize(this->capacity);
    }

    bool insert(const std::string& key, int value) override {
        // TODO Q1
        if(key == "") return false;
        size_t start = hashKey(key);
        for(size_t i = 0; i < this->capacity; ++i){
            size_t idx = (start + i) % capacity;
            if(slots[idx].occupied == false){
                slots[idx].key = key;
                slots[idx].value = value;
                slots[idx].occupied = true;
                return true;
            }
            if(slots[idx].key == key) return false;
        }
        return false;
    }

    bool find(const std::string& key, int& value) const override {
        // TODO Q1
        if(key == "") return false;
        size_t start = hashKey(key);
        for(size_t i = 0; i < this->capacity; ++i){
            size_t idx = (start + i) % capacity;
            if(slots[idx].occupied == false) return false;
            if(slots[idx].key == key){
                value = slots[idx].value;
                return true;
            }
        }
        return false;
    }
};
#endif
