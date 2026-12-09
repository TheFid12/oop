#include "body.h"

#include <cmath>

CelestialBody::operator double() const noexcept {
    return metric();
}

bool CelestialBody::operator==(const CelestialBody& other) const noexcept {
    return std::abs(metric() - other.metric()) <= epsilon;
}

bool CelestialBody::operator!=(const CelestialBody& other) const noexcept {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& output, const CelestialBody& body) {
    body.print(output);
    return output;
}

std::istream& operator>>(std::istream& input, CelestialBody& body) {
    return body.read(input);
}
