#include "celestial_system.h"
#include "space_objects.h"

#include <gtest/gtest.h>

#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

class TrackedBody final : public CelestialBody {
public:
    explicit TrackedBody(int& destroyed) noexcept : destroyed_(destroyed) {}
    ~TrackedBody() override {
        ++destroyed_;
    }

    double metric() const noexcept override {
        return 1.0;
    }

    void print(std::ostream& output) const override {
        output << "TrackedBody";
    }

    std::istream& read(std::istream& input) override {
        return input;
    }

private:
    int& destroyed_;
};

}

TEST(CelestialBodyTest, ComputesStarSurfaceGravityAndClass) {
    const Star star(1.0 / CelestialBody::gravitational_constant, 1.0, 5800.0);
    EXPECT_NEAR(star.metric(), 1.0, 1e-12);
    EXPECT_STREQ(star.stellarClass(), "G");
}

TEST(CelestialBodyTest, ComputesPlanetSurfaceGravity) {
    const Planet planet(9.0 / CelestialBody::gravitational_constant, 1.0, 290.0);
    EXPECT_NEAR(planet.metric(), 9.0, 1e-12);
}

TEST(CelestialBodyTest, ComputesMoonSurfaceGravity) {
    const Moon moon(4.0 / CelestialBody::gravitational_constant, 2.0, 100.0, 100.0);
    EXPECT_NEAR(moon.metric(), 1.0, 1e-12);
}

TEST(CelestialBodyTest, DetectsHabitablePlanet) {
    const Planet planet(9.0 / CelestialBody::gravitational_constant, 1.0, 290.0);
    const Planet too_cold(9.0 / CelestialBody::gravitational_constant, 1.0, 229.0);
    EXPECT_TRUE(planet.isHabitable());
    EXPECT_FALSE(too_cold.isHabitable());
}

TEST(CelestialBodyTest, DetectsTidalLocking) {
    const Moon locked(1.0 / CelestialBody::gravitational_constant, 1.0,
                      100.0, 100.00005);
    const Moon unlocked(1.0 / CelestialBody::gravitational_constant, 1.0,
                        100.0, 100.01);
    EXPECT_TRUE(locked.tidallyLocked());
    EXPECT_FALSE(unlocked.tidallyLocked());
}

TEST(CelestialBodyTest, DynamicCastFindsCorrectAndRejectsWrongType) {
    Star star;
    CelestialBody& body = star;
    EXPECT_NE(dynamic_cast<Star*>(&body), nullptr);
    EXPECT_EQ(dynamic_cast<Planet*>(&body), nullptr);
}

TEST(CelestialSystemTest, SumsMetricsPolymorphically) {
    CelestialSystem system;
    system.add(std::make_unique<Star>(
        1.0 / CelestialBody::gravitational_constant, 1.0, 5800.0));
    system.add(std::make_unique<Planet>(
        9.0 / CelestialBody::gravitational_constant, 1.0, 290.0));
    system.add(std::make_unique<Moon>(
        4.0 / CelestialBody::gravitational_constant, 2.0, 100.0, 100.0));

    EXPECT_EQ(system.size(), 3U);
    EXPECT_NEAR(system.total_metric(), 11.0, 1e-12);
}

TEST(CelestialBodyTest, StreamOutputIncludesTypeAndFields) {
    const Star star(2.0, 3.0, 5800.0);
    std::ostringstream output;
    output << star;

    EXPECT_NE(output.str().find("Star:"), std::string::npos);
    EXPECT_NE(output.str().find("M=2"), std::string::npos);
    EXPECT_NE(output.str().find("R=3"), std::string::npos);
}

TEST(CelestialBodyTest, StreamInputReadsPlanetFields) {
    Planet planet;
    std::istringstream input("9 1 290");
    input >> planet;

    ASSERT_TRUE(input);
    EXPECT_NEAR(planet.metric(), 9.0 * CelestialBody::gravitational_constant, 1e-20);
    EXPECT_FALSE(planet.isHabitable());
}

TEST(CelestialBodyTest, StreamInputRejectsInvalidRadiusWithoutChangingObject) {
    Planet planet(9.0 / CelestialBody::gravitational_constant, 1.0, 290.0);
    std::istringstream input("10 0 300");
    input >> planet;

    EXPECT_FALSE(input);
    EXPECT_NEAR(planet.metric(), 9.0, 1e-12);
}

TEST(CelestialBodyTest, ComparesObjectsByMetricAndConvertsToDouble) {
    const Star star(1.0 / CelestialBody::gravitational_constant, 1.0, 5800.0);
    const Planet same_metric(4.0 / CelestialBody::gravitational_constant, 2.0, 290.0);
    const Moon different_metric(2.0 / CelestialBody::gravitational_constant,
                                1.0, 100.0, 100.0);

    EXPECT_TRUE(star == same_metric);
    EXPECT_TRUE(star != different_metric);
    EXPECT_NEAR(static_cast<double>(star), 1.0, 1e-12);
}

TEST(CelestialSystemTest, EmptySystemAndInvalidIndexesAreSafe) {
    CelestialSystem system;
    EXPECT_EQ(system.total_metric(), 0.0);
    EXPECT_EQ(system.at(0), nullptr);
    EXPECT_FALSE(system.remove(0));
}

TEST(CelestialBodyTest, RejectsInvalidPhysicalDimensions) {
    EXPECT_THROW(Star(1.0, 0.0, 5000.0), std::invalid_argument);
    EXPECT_THROW(Planet(1.0, -1.0, 290.0), std::invalid_argument);
    EXPECT_THROW(Moon(1.0, 1.0, 0.0, 1.0), std::invalid_argument);
    EXPECT_THROW(Planet(1.0, std::numeric_limits<double>::min(), 290.0),
                 std::invalid_argument);
}

TEST(CelestialSystemTest, RemovingOrDestroyingSystemDeletesOwnedObjects) {
    int destroyed = 0;
    {
        CelestialSystem system;
        system.add(std::make_unique<TrackedBody>(destroyed));
        system.add(std::make_unique<TrackedBody>(destroyed));

        EXPECT_TRUE(system.remove(0));
        EXPECT_EQ(destroyed, 1);
    }
    EXPECT_EQ(destroyed, 2);
}

TEST(CelestialSystemTest, RejectsNullOwnership) {
    CelestialSystem system;
    EXPECT_FALSE(system.add(nullptr));
    EXPECT_TRUE(system.size() == 0U);
}
