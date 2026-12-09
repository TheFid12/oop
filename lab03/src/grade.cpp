#include "grade.h"

Grade::Grade(int student_id, int grade) noexcept
    : student_id_(student_id), grade_(grade) {}

int Grade::student_id() const noexcept {
    return student_id_;
}

int Grade::grade() const noexcept {
    return grade_;
}

bool Grade::operator==(const Grade& other) const noexcept {
    return student_id_ == other.student_id_ && grade_ == other.grade_;
}

bool Grade::operator!=(const Grade& other) const noexcept {
    return !(*this == other);
}
