#include "polynomial.h"

#include <gtest/gtest.h>

#include <sstream>
#include <utility>

TEST(PolynomialTest, DefaultPolynomialIsZero) {
    Polynomial polynomial;
    EXPECT_EQ(polynomial.degree(), -1);
    EXPECT_DOUBLE_EQ(polynomial.evaluate(10.0), 0.0);
}

TEST(PolynomialTest, ConstructsFromCoefficients) {
    const double coefficients[] = {1.0, 2.0, 3.0};
    Polynomial polynomial(coefficients, 2);
    EXPECT_EQ(polynomial.degree(), 2);
    EXPECT_DOUBLE_EQ(polynomial.coefficient(0), 1.0);
    EXPECT_DOUBLE_EQ(polynomial.coefficient(2), 3.0);
}

TEST(PolynomialTest, RemovesLeadingZeroCoefficients) {
    const double coefficients[] = {1.0, 2.0, 0.0};
    Polynomial polynomial(coefficients, 2);
    EXPECT_EQ(polynomial.degree(), 1);
}

TEST(PolynomialTest, EvaluatesWithHornersMethod) {
    const double coefficients[] = {1.0, 2.0, 3.0};
    Polynomial polynomial(coefficients, 2);
    EXPECT_DOUBLE_EQ(polynomial.evaluate(2.0), 17.0);
}

TEST(PolynomialTest, CopyConstructorMakesDeepCopy) {
    const double coefficients[] = {1.0, 2.0};
    Polynomial original(coefficients, 1);
    Polynomial copy(original);
    original.add(original);
    EXPECT_DOUBLE_EQ(copy.evaluate(2.0), 5.0);
}

TEST(PolynomialTest, MoveConstructorClearsSource) {
    const double coefficients[] = {1.0, 2.0};
    Polynomial source(coefficients, 1);
    Polynomial moved(std::move(source));
    EXPECT_EQ(source.degree(), -1);
    EXPECT_DOUBLE_EQ(moved.evaluate(2.0), 5.0);
}

TEST(PolynomialTest, CopyAssignmentCopiesValue) {
    const double first[] = {1.0, 2.0};
    const double second[] = {4.0};
    Polynomial left(first, 1);
    Polynomial right(second, 0);
    left = right;
    right.add(right);
    EXPECT_DOUBLE_EQ(left.evaluate(3.0), 4.0);
}

TEST(PolynomialTest, SelfAssignmentIsSafe) {
    const double coefficients[] = {1.0, 2.0};
    Polynomial polynomial(coefficients, 1);
    polynomial = polynomial;
    EXPECT_DOUBLE_EQ(polynomial.evaluate(3.0), 7.0);
}

TEST(PolynomialTest, AddsPolynomials) {
    const double first[] = {1.0, 2.0};
    const double second[] = {0.0, 1.0, 1.0};
    Polynomial polynomial(first, 1);
    Polynomial other(second, 2);
    polynomial.add(other);
    EXPECT_EQ(polynomial.degree(), 2);
    EXPECT_DOUBLE_EQ(polynomial.evaluate(2.0), 11.0);
}

TEST(PolynomialTest, MultipliesPolynomials) {
    const double first[] = {1.0, 2.0};
    const double second[] = {0.0, 1.0, 1.0};
    Polynomial polynomial(first, 1);
    Polynomial other(second, 2);
    polynomial.mul(other);
    EXPECT_EQ(polynomial.degree(), 3);
    EXPECT_DOUBLE_EQ(polynomial.coefficient(1), 1.0);
    EXPECT_DOUBLE_EQ(polynomial.coefficient(2), 3.0);
    EXPECT_DOUBLE_EQ(polynomial.coefficient(3), 2.0);
}

TEST(PolynomialTest, DerivativeMatchesDefinition) {
    const double coefficients[] = {1.0, 2.0, 3.0};
    Polynomial polynomial(coefficients, 2);
    Polynomial derivative = polynomial.derivative();
    EXPECT_EQ(derivative.degree(), 1);
    EXPECT_DOUBLE_EQ(derivative.coefficient(0), 2.0);
    EXPECT_DOUBLE_EQ(derivative.coefficient(1), 6.0);
}

TEST(PolynomialTest, IntegralHasZeroConstantTerm) {
    const double coefficients[] = {0.0, 2.0};
    Polynomial polynomial(coefficients, 1);
    Polynomial integral = polynomial.integral();
    EXPECT_EQ(integral.degree(), 2);
    EXPECT_DOUBLE_EQ(integral.coefficient(0), 0.0);
    EXPECT_DOUBLE_EQ(integral.coefficient(2), 1.0);
}

TEST(PolynomialTest, DefiniteIntegralOfSquare) {
    const double coefficients[] = {0.0, 0.0, 1.0};
    Polynomial polynomial(coefficients, 2);
    EXPECT_NEAR(polynomial.definite_integral(0.0, 2.0), 8.0 / 3.0, 1e-12);
}

TEST(PolynomialTest, DefiniteIntegralUsesConstantTerm) {
    const double coefficients[] = {3.0};
    Polynomial polynomial(coefficients, 0);
    EXPECT_DOUBLE_EQ(polynomial.definite_integral(2.0, 5.0), 9.0);
}

TEST(PolynomialTest, DefiniteIntegralSupportsReversedBounds) {
    const double coefficients[] = {0.0, 0.0, 1.0};
    Polynomial polynomial(coefficients, 2);
    EXPECT_NEAR(polynomial.definite_integral(2.0, 0.0), -8.0 / 3.0, 1e-12);
}

TEST(PolynomialTest, OperationsWithZeroPolynomialAreValid) {
    const double coefficients[] = {0.0};
    Polynomial zero(coefficients, 0);
    Polynomial empty;
    zero.add(empty);
    zero.mul(empty);
    EXPECT_EQ(zero.degree(), -1);
    EXPECT_DOUBLE_EQ(zero.evaluate(4.0), 0.0);
}

TEST(PolynomialTest, PrintsWithoutZeroTerms) {
    const double coefficients[] = {1.0, 0.0, -2.0};
    Polynomial polynomial(coefficients, 2);
    std::ostringstream output;
    polynomial.print(output);
    EXPECT_EQ(output.str(), "-2x^2 + 1");
}