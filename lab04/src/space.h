#pragma once

#include "body.h"

class Star final : public CelestialBody {
public:
    Star() noexcept = default;
    Star(double mass, double radius, double temperature);
    double metric() const noexcept override;
    void print(std::ostream& output) const override;
    std::istream& read(std::istream& input) override;
    const char* stellarClass() const noexcept;
private:
    double mass_ = 0.0;
    double radius_ = 1.0;
    double temperature_ = 0.0;
};

class Planet final : public CelestialBody {
public:
    Planet() noexcept = default;
    Planet(double mass, double radius, double temperature);
    double metric() const noexcept override;
    void print(std::ostream& output) const override;
    std::istream& read(std::istream& input) override;
    bool isHabitable() const noexcept;
private:
    double mass_ = 0.0;
    double radius_ = 1.0;
    double temperature_ = 0.0;
};

class Moon final : public CelestialBody {
public:
    Moon() noexcept = default;
    Moon(double mass, double radius, double orbit_period, double rotation_period);
    double metric() const noexcept override;
    void print(std::ostream& output) const override;
    std::istream& read(std::istream& input) override;
    bool tidallyLocked() const noexcept;
private:
    double mass_ = 0.0;
    double radius_ = 1.0;
    double orbit_period_ = 1.0;
    double rotation_period_ = 1.0;
};
