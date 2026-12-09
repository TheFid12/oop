#pragma once

#include "body.h"
#include <cstddef>
#include <memory>
#include <vector>

class CelestialSystem final {
public:
    bool add(std::unique_ptr<CelestialBody> body);
    bool remove(std::size_t index);
    std::size_t size() const noexcept;
    const CelestialBody* at(std::size_t index) const noexcept;
    double total_metric() const noexcept;
private:
    std::vector<std::unique_ptr<CelestialBody>> bodies_;
};
