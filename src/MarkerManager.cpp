#include "MarkerManager.hpp"

#include <cstddef>
#include <iostream>

bool MarkerManager::add(const Marker& marker) {
    // 业务校验：编号、优先级都必须合法，且编号不能重复。
    if (marker.id <= 0) {
        return false;
    }
    if (marker.priority < 0 || marker.priority > 100) {
        return false;
    }
    if (contains(marker.id)) {
        return false;
    }

    markers_.push_back(marker);
    return true;
}

bool MarkerManager::contains(int id) const {
    for (const Marker& marker : markers_) {
        if (marker.id == id) {
            return true;
        }
    }
    return false;
}

void MarkerManager::printAll() const {
    if (markers_.empty()) {
        std::cout << "（当前没有任何标记）\n";
        return;
    }

    for (const Marker& marker : markers_) {
        std::cout << "编号 " << marker.id
                  << "：位置 (" << marker.x_mm << ", " << marker.y_mm << ")"
                  << "，优先级 " << marker.priority << '\n';
    }
}

std::size_t MarkerManager::countByThreshold(int threshold) const {
    std::size_t count = 0;
    for (const Marker& marker : markers_) {
        if (marker.priority >= threshold) {
            ++count;
        }
    }
    return count;
}

std::size_t MarkerManager::size() const {
    return markers_.size();
}
