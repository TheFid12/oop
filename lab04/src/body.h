#pragma once

#include <iostream>

class CelestialBody {
public:
    static constexpr double gravitational_constant = 6.674e-11;
    static constexpr double epsilon = 1e-6;
    virtual ~CelestialBody() = default;
    virtual double metric() const noexcept = 0;
    virtual void print(std::ostream& output) const = 0;
    virtual std::istream& read(std::istream& input) = 0;
    operator double() const noexcept;
    bool operator==(const CelestialBody& other) const noexcept;
    bool operator!=(const CelestialBody& other) const noexcept;
};

std::ostream& operator<<(std::ostream& output, const CelestialBody& body);
std::istream& operator>>(std::istream& input, CelestialBody& body);
