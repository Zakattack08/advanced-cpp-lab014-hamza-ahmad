#include "project/set.h"

#include <algorithm>
#include <stdexcept>

Set::Set() = default;

bool Set::empty() const noexcept {
    return elements_.empty();
}

std::size_t Set::size() const noexcept {
    return elements_.size();
}

bool Set::contains(int value) const {
    return containsInternal(value);
}

bool Set::insert(int value) {
    if (contains(value)) return false;
    elements_.push_back(value);
    return true;
}

bool Set::erase(int value) {
    auto it = std::find(elements_.begin(), elements_.end(), value);
    if (it == elements_.end()) return false;
    elements_.erase(it);
    return true;
}

void Set::clear() {
    elements_.clear();
}

std::vector<int> Set::toVector() const {
    auto result = elements_;
    std::sort(result.begin(), result.end());
    return result;
}

bool Set::isSubsetOf(const Set& other) const {
    std::vector<int> otherVec = other.toVector();\
    for (int i : elements_) {
        if (!std::binary_search(otherVec.begin(), otherVec.end(), i)) return false;
    }
    return true;
}

bool Set::equals(const Set& other) const {
    return other.toVector() == elements_;
}

Set Set::unionWith(const Set& other) const {
    std::vector<int> otherVec = other.toVector();
    Set width;
    for (int value : elements_) width.insert(value);
    for (int value : other.elements_) width.insert(value);
    return width;
}

Set Set::intersectionWith(const Set& other) const {
    std::vector<int> otherVec = other.toVector();
    Set width;
    for (int i : elements_) {
        if (std::binary_search(otherVec.begin(), otherVec.end(), i)) width.insert(i);
    }
    return width;
}

Set Set::difference(const Set& other) const {
    std::vector<int> otherVec = other.toVector();
    Set width;
    for (int i : elements_) {
        if (!std::binary_search(otherVec.begin(), otherVec.end(), i)) width.insert(i);
    }
    return width;
}

bool Set::containsInternal(int value) const {
    return std::find(elements_.begin(), elements_.end(), value) != elements_.end();
}
