#include "system.h"
#include "space.h"

#include <iostream>
#include <memory>
#include <utility>

namespace {
bool read_and_add(CelestialSystem& system, std::unique_ptr<CelestialBody> body) {
    std::cout << "Введите параметры объекта: ";
    if (!(std::cin >> *body)) {
        std::cerr << "Некорректные параметры объекта\n";
        return false;
    }
    return system.add(std::move(body));
}

void print_system(const CelestialSystem& system) {
    for (std::size_t index = 0; index < system.size(); ++index) {
        const CelestialBody* body = system.at(index);
        std::cout << index << ": " << *body << " metric=" << body->metric();
        if (const auto* star = dynamic_cast<const Star*>(body)) {
            std::cout << " class=" << star->stellarClass();
        } else if (const auto* planet = dynamic_cast<const Planet*>(body)) {
            std::cout << " habitable=" << (planet->isHabitable() ? "yes" : "no");
        } else if (const auto* moon = dynamic_cast<const Moon*>(body)) {
            std::cout << " tidally_locked="
                      << (moon->tidallyLocked() ? "yes" : "no");
        }
        std::cout << '\n';
    }
    std::cout << "Суммарное ускорение: " << system.total_metric() << '\n';
}
}

int main() {
    CelestialSystem system;
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n1. Добавить звезду\n"
                  << "2. Добавить планету\n"
                  << "3. Добавить спутник\n"
                  << "4. Показать систему\n"
                  << "5. Удалить объект по номеру\n"
                  << "0. Выход\n"
                  << "Ваш выбор: ";
        if (!(std::cin >> choice)) {
            return 1;
        }
        if (choice == 1) {
            if (!read_and_add(system, std::make_unique<Star>())) {
                return 1;
            }
        } else if (choice == 2) {
            if (!read_and_add(system, std::make_unique<Planet>())) {
                return 1;
            }
        } else if (choice == 3) {
            if (!read_and_add(system, std::make_unique<Moon>())) {
                return 1;
            }
        } else if (choice == 4) {
            print_system(system);
        } else if (choice == 5) {
            std::size_t index = 0;
            std::cout << "Номер объекта: ";
            if (!(std::cin >> index)) {
                return 1;
            }
            if (!system.remove(index)) {
                std::cout << "Объект не найден\n";
            }
        }
    }

    return 0;
}
