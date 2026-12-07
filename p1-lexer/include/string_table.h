#pragma once

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

// list of distinct strings - each string gets a fixed index
// the first time it is added; adding it again returns the same index
class StringTable {
public:
    // returns the index of s, adding it at the end if it is not there yet.
    int add(std::string_view s);

    // returns the index of s, or -1 if it is not in the table (never adds)
    int find(std::string_view s) const;
    
    // returns the string stored at the given index
    const std::string& get(int index) const;

    // number of strings stored
    int size() const;

private:
    std::vector<std::string> strings_;             // index -> string
    std::unordered_map<std::string, int> indexOf_; // string -> index
};
