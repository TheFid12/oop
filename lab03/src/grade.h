#pragma once

class Grade final {
public:
    Grade() noexcept = default;
    Grade(int student_id, int grade) noexcept;
    int student_id() const noexcept;
    int grade() const noexcept;
    bool operator==(const Grade& other) const noexcept;
    bool operator!=(const Grade& other) const noexcept;
private:
    int student_id_ = 0;
    int grade_ = 0;
};
