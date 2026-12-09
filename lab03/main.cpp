#include "gradeset.h"

#include <iostream>

int main() {
    GradeSet grades;
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n1. Добавить или обновить оценку\n"
                  << "2. Удалить оценку студента\n"
                  << "3. Проверить наличие студента\n"
                  << "4. Напечатать множество\n"
                  << "0. Выход\n"
                  << "Введите команду: ";
        if (!(std::cin >> choice)) {
            return 1;
        }
        if (choice == 1) {
            int student_id = 0;
            int grade = 0;
            std::cout << "ID студента и оценка: ";
            if (!(std::cin >> student_id >> grade)) {
                return 1;
            }
            std::cout << (grades.add(Grade(student_id, grade))
                              ? "Множество обновлено\n"
                              : "Оценка не изменилась\n");
        } else if (choice == 2) {
            int student_id = 0;
            std::cout << "ID студента: ";
            if (!(std::cin >> student_id)) {
                return 1;
            }
            std::cout << (grades.remove(Grade(student_id, 0))
                              ? "Оценка удалена\n"
                              : "Студент не найден\n");
        } else if (choice == 3) {
            int student_id = 0;
            std::cout << "ID студента: ";
            if (!(std::cin >> student_id)) {
                return 1;
            }
            std::cout << (grades(Grade(student_id, 0))
                              ? "Студент найден\n"
                              : "Студент не найден\n");
        } else if (choice == 4) {
            std::cout << grades << '\n';
        }
    }
    return 0;
}
