#include "polynomial.h"

#include <iostream>

Polynomial read_polynomial() {
    int degree = 0;
    std::cout << "Степень многочлена (-1 для нулевого): ";
    std::cin >> degree;
    if (degree < 0) {
        return Polynomial();
    }
    double* coefficients = new double[static_cast<std::size_t>(degree) + 1];
    for (int power = 0; power <= degree; ++power) {
        std::cout << "Коэффициент при x^" << power << ": ";
        std::cin >> coefficients[power];
    }
    Polynomial result(coefficients, degree);
    delete[] coefficients;
    return result;
}

void print_polynomial(const Polynomial& polynomial) {
    polynomial.print(std::cout);
    std::cout << '\n';
}

int main() {
    Polynomial polynomial;
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n1. Создать многочлен\n"
                  << "2. Напечатать\n"
                  << "3. Вычислить значение\n"
                  << "4. Сложить с многочленом\n"
                  << "5. Умножить на многочлен\n"
                  << "6. Производная\n"
                  << "7. Интеграл\n"
                  << "8. Определённый интеграл\n"
                  << "0. Выход\n"
                  << "Ваш выбор: ";
        if (!(std::cin >> choice)) {
            return 1;
        }
        if (choice == 1) {
            polynomial = read_polynomial();
        } else if (choice == 2) {
            print_polynomial(polynomial);
        } else if (choice == 3) {
            double x = 0.0;
            std::cout << "x = ";
            std::cin >> x;
            std::cout << polynomial.evaluate(x) << '\n';
        } else if (choice == 4) {
            Polynomial other = read_polynomial();
            polynomial.add(other);
        } else if (choice == 5) {
            Polynomial other = read_polynomial();
            polynomial.mul(other);
        } else if (choice == 6) {
            Polynomial result = polynomial.derivative();
            print_polynomial(result);
        } else if (choice == 7) {
            Polynomial result = polynomial.integral();
            print_polynomial(result);
        } else if (choice == 8) {
            double a = 0.0;
            double b = 0.0;
            std::cout << "a b = ";
            std::cin >> a >> b;
            std::cout << polynomial.definite_integral(a, b) << '\n';
        }
    }
    return 0;
}