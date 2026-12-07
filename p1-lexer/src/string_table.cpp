#include "string_table.h"

int StringTable::find(std::string_view s) const {
    auto it = indexOf_.find(std::string(s));
    if (it == indexOf_.end()) {
        return -1;          // not found
    }
    return it -> second;    // the index stored for this string
}

int StringTable::add(std::string_view s) {
    int pos = find(s);
    if (pos != -1) {
        return pos;         // already there: reuse its index
    }

    pos = static_cast<int>(strings_.size());    // new string goes at the end
    strings_.emplace_back(s);
    indexOf_.emplace(std::string(s), pos);
    return pos;
}

const std::string& StringTable::get(int index) const {
    return strings_.at(index);
}

int StringTable::size() const {
    return static_cast<int>(strings_.size());
}
