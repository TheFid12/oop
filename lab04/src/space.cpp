#include "space.h"

#include <cmath>
#include <stdexcept>

namespace {
bool valid_metric(double mass, double radius) {
    return std::isfinite(mass) && mass >= 0.0 &&
           std::isfinite(radius) && radius > 0.0 &&
           std::isfinite(CelestialBody::gravitational_constant * mass /
                         (radius * radius));
}

bool valid_temp(double temperature) {
    return std::isfinite(temperature) && temperature >= 0.0;
}

void require_valid(double mass, double radius, double temperature) {
    if (!valid_metric(mass, radius) || !valid_temp(temperature)) {
        throw std::invalid_argument("Invalid star parameters");
    }
}

void require_valid_moon(double mass, double radius, double orbit_period, double rotation_period) {
    if (!valid_metric(mass, radius) ||
        !std::isfinite(orbit_period) || orbit_period <= 0.0 ||
        !std::isfinite(rotation_period) || rotation_period <= 0.0) {
        throw std::invalid_argument("Invalid moon parameters");
    }
}
}

Star::Star(double mass, double radius, double temperature)
    : mass_(mass), radius_(radius), temperature_(temperature) {
    require_valid(mass_, radius_, temperature_);
}

double Star::metric() const noexcept {
    return gravitational_constant * mass_ / (radius_ * radius_);
}

void Star::print(std::ostream& output) const {
    output << "Star: M=" << mass_ << " kg R=" << radius_ << " m T="
           << temperature_ << " K";
}

std::istream& Star::read(std::istream& input) {
    double mass = 0.0;
    double radius = 0.0;
    double temperature = 0.0;
    if (!(input >> mass >> radius >> temperature)) {
        return input;
    }
    if (!valid_metric(mass, radius) || !valid_temp(temperature)) {
        input.setstate(std::ios::failbit);
        return input;
    }
    mass_ = mass;
    radius_ = radius;
    temperature_ = temperature;
    return input;
}

const char* Star::stellarClass() const noexcept {
    if (temperature_ >= 30000.0) {
        return "O";
    }
    if (temperature_ >= 10000.0) {
        return "B";
    }
    if (temperature_ >= 7500.0) {
        return "A";
    }
    if (temperature_ >= 6000.0) {
        return "F";
    }
    if (temperature_ >= 5200.0) {
        return "G";
    }
    if (temperature_ >= 3700.0) {
        return "K";
    }
    return "M";
}

Planet::Planet(double mass, double radius, double temperature)
    : mass_(mass), radius_(radius), temperature_(temperature) {
    require_valid(mass_, radius_, temperature_);
}

double Planet::metric() const noexcept {
    return gravitational_constant * mass_ / (radius_ * radius_);
}

void Planet::print(std::ostream& output) const {
    output << "Planet: M=" << mass_ << " kg R=" << radius_ << " m T="
           << temperature_ << " K";
}

std::istream& Planet::read(std::istream& input) {
    double mass = 0.0;
    double radius = 0.0;
    double temperature = 0.0;
    if (!(input >> mass >> radius >> temperature)) {
        return input;
    }
    if (!valid_metric(mass, radius) || !valid_temp(temperature)) {
        input.setstate(std::ios::failbit);
        return input;
    }
    mass_ = mass;
    radius_ = radius;
    temperature_ = temperature;
    return input;
}

bool Planet::isHabitable() const noexcept {
    return std::abs(temperature_ - 290.0) < 60.0 &&
           metric() >= 5.0 && metric() <= 15.0;
}

Moon::Moon(double mass, double radius, double orbit_period, double rotation_period)
    : mass_(mass),
      radius_(radius),
      orbit_period_(orbit_period),
      rotation_period_(rotation_period) {
    require_valid_moon(mass_, radius_, orbit_period_, rotation_period_);
}

double Moon::metric() const noexcept {
    return gravitational_constant * mass_ / (radius_ * radius_);
}

void Moon::print(std::ostream& output) const {
    output << "Moon: M=" << mass_ << " kg R=" << radius_ << " m T_orbit="
           << orbit_period_ << " s T_rot=" << rotation_period_ << " s";
}

std::istream& Moon::read(std::istream& input) {
    double mass = 0.0;
    double radius = 0.0;
    double orbit_period = 0.0;
    double rotation_period = 0.0;
    if (!(input >> mass >> radius >> orbit_period >> rotation_period)) {
        return input;
    }
    if (!valid_metric(mass, radius) ||
        !std::isfinite(orbit_period) || orbit_period <= 0.0 ||
        !std::isfinite(rotation_period) || rotation_period <= 0.0) {
        input.setstate(std::ios::failbit);
        return input;
    }
    mass_ = mass;
    radius_ = radius;
    orbit_period_ = orbit_period;
    rotation_period_ = rotation_period;
    return input;
}

bool Moon::tidallyLocked() const noexcept {
    return std::abs(orbit_period_ - rotation_period_) <
           epsilon * orbit_period_;
}
