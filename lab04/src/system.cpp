#include "system.h"

#include <utility>

bool CelestialSystem::add(std::unique_ptr<CelestialBody> body) {
    if (!body) {
        return false;
    }
    bodies_.push_back(std::move(body));
    return true;
}

bool CelestialSystem::remove(std::size_t index) {
    if (index >= bodies_.size()) {
        return false;
    }
    bodies_.erase(bodies_.begin() + index);
    return true;
}

std::size_t CelestialSystem::size() const noexcept {
    return bodies_.size();
}

const CelestialBody* CelestialSystem::at(std::size_t index) const noexcept {
    if (index >= bodies_.size()) {
        return nullptr;
    }
    return bodies_[index].get();
}

double CelestialSystem::total_metric() const noexcept {
    double total = 0.0;
    for (const std::unique_ptr<CelestialBody>& body : bodies_) {
        total += body->metric();
    }
    return total;
}
