#pragma once

#include <cstddef>
#include <iosfwd>

class Polynomial final {
public:
    Polynomial() noexcept;
    Polynomial(const double* coefficients, int degree);
    Polynomial(const Polynomial& other);
    Polynomial(Polynomial&& other) noexcept;
    Polynomial& operator=(Polynomial other);
    ~Polynomial();
    void swap(Polynomial& other) noexcept;
    int degree() const noexcept;
    double coefficient(std::size_t power) const noexcept;
    double evaluate(double x) const noexcept;
    void add(const Polynomial& other);
    void mul(const Polynomial& other);
    void print(std::ostream& output) const;
    Polynomial derivative() const;
    Polynomial integral() const;
    double definite_integral(double a, double b) const noexcept;
private:
    int degree_;
    double* coefficients_;
    void trim() noexcept;
};