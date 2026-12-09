#include "polynomial.h"

#include <cmath>
#include <ostream>
#include <utility>

Polynomial::Polynomial() noexcept
    : degree_(-1), coefficients_(nullptr) {}
    
Polynomial::Polynomial(const double* coefficients, int degree)
    : degree_(-1), coefficients_(nullptr) {
    if (coefficients == nullptr || degree < 0) {
        return;
    }
    degree_ = degree;
    coefficients_ = new double[static_cast<std::size_t>(degree_) + 1];
    for (int power = 0; power <= degree_; ++power) {
        coefficients_[power] = coefficients[power];
    }
    trim();
}

Polynomial::Polynomial(const Polynomial& other)
    : degree_(other.degree_), coefficients_(nullptr) {
    if (degree_ < 0) {
        return;
    }
    coefficients_ = new double[static_cast<std::size_t>(degree_) + 1];
    for (int power = 0; power <= degree_; ++power) {
        coefficients_[power] = other.coefficients_[power];
    }
}

Polynomial::Polynomial(Polynomial&& other) noexcept
    : degree_(other.degree_), coefficients_(other.coefficients_) {
    other.degree_ = -1;
    other.coefficients_ = nullptr;
}

Polynomial& Polynomial::operator=(Polynomial other) {
    swap(other);
    return *this;
}

Polynomial::~Polynomial() {
    delete[] coefficients_;
}

void Polynomial::swap(Polynomial& other) noexcept {
    std::swap(degree_, other.degree_);
    std::swap(coefficients_, other.coefficients_);
}

int Polynomial::degree() const noexcept {
    return degree_;
}

double Polynomial::coefficient(std::size_t power) const noexcept {
    if (degree_ < 0 || power > static_cast<std::size_t>(degree_)) {
        return 0.0;
    }
    return coefficients_[power];
}

double Polynomial::evaluate(double x) const noexcept {
    double result = 0.0;
    for (int power = degree_; power >= 0; --power) {
        result = result * x + coefficients_[power];
    }
    return result;
}

void Polynomial::add(const Polynomial& other) {
    const int result_degree = degree_ > other.degree_ ? degree_ : other.degree_;
    if (result_degree < 0) {
        return;
    }
    double* result = new double[static_cast<std::size_t>(result_degree) + 1];
    for (int power = 0; power <= result_degree; ++power) {
        result[power] = coefficient(static_cast<std::size_t>(power)) +
                        other.coefficient(static_cast<std::size_t>(power));
    }
    delete[] coefficients_;
    coefficients_ = result;
    degree_ = result_degree;
    trim();
}

void Polynomial::mul(const Polynomial& other) {
    if (degree_ < 0 || other.degree_ < 0) {
        delete[] coefficients_;
        coefficients_ = nullptr;
        degree_ = -1;
        return;
    }
    const int result_degree = degree_ + other.degree_;
    double* result = new double[static_cast<std::size_t>(result_degree) + 1]();
    for (int left_power = 0; left_power <= degree_; ++left_power) {
        for (int right_power = 0; right_power <= other.degree_; ++right_power) {
            result[left_power + right_power] +=
                coefficients_[left_power] * other.coefficients_[right_power];
        }
    }
    delete[] coefficients_;
    coefficients_ = result;
    degree_ = result_degree;
    trim();
}

void Polynomial::print(std::ostream& output) const {
    if (degree_ < 0) {
        output << "0";
        return;
    }
    bool has_term = false;
    for (int power = degree_; power >= 0; --power) {
        const double value = coefficients_[power];
        if (std::fpclassify(value) == FP_ZERO) {
            continue;
        }
        if (has_term) {
            output << (value < 0.0 ? " - " : " + ");
        } else if (value < 0.0) {
            output << "-";
        }
        output << (value < 0.0 ? -value : value);
        if (power > 0) {
            output << "x";
            if (power > 1) {
                output << "^" << power;
            }
        }
        has_term = true;
    }
}

Polynomial Polynomial::derivative() const {
    if (degree_ <= 0) {
        return Polynomial();
    }
    double* result = new double[static_cast<std::size_t>(degree_)];
    for (int power = 1; power <= degree_; ++power) {
        result[power - 1] = coefficients_[power] * power;
    }
    Polynomial derivative(result, degree_ - 1);
    delete[] result;
    return derivative;
}

Polynomial Polynomial::integral() const {
    if (degree_ < 0) {
        return Polynomial();
    }
    double* result = new double[static_cast<std::size_t>(degree_) + 2]();
    for (int power = 0; power <= degree_; ++power) {
        result[power + 1] = coefficients_[power] / (power + 1);
    }
    Polynomial integral(result, degree_ + 1);
    delete[] result;
    return integral;
}

double Polynomial::definite_integral(double a, double b) const noexcept {
    double upper = 0.0;
    double lower = 0.0;
    double upper_power = b;
    double lower_power = a;
    for (int power = 0; power <= degree_; ++power) {
        upper += coefficients_[power] * upper_power / (power + 1);
        lower += coefficients_[power] * lower_power / (power + 1);
        upper_power *= b;
        lower_power *= a;
    }
    return upper - lower;
}

void Polynomial::trim() noexcept {
    while (degree_ >= 0 && std::fpclassify(coefficients_[degree_]) == FP_ZERO) {
        --degree_;
    }
    if (degree_ < 0) {
        delete[] coefficients_;
        coefficients_ = nullptr;
    }
}