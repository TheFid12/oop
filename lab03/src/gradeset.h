#pragma once

#include "grade.h"
#include <iostream>

class GradeSet final {
public:
    GradeSet() noexcept;
    GradeSet(const GradeSet& other);
    GradeSet(GradeSet&& other) noexcept;
    GradeSet& operator=(const GradeSet& other);
    GradeSet& operator=(GradeSet&& other) noexcept;
    ~GradeSet();
    void swap(GradeSet& other) noexcept;
    bool add(const Grade& grade);
    bool remove(const Grade& grade) noexcept;
    bool contains(const Grade& grade) const noexcept;
    bool operator()(const Grade& grade) const noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    GradeSet& operator+=(const Grade& grade);
    GradeSet& operator-=(const Grade& grade) noexcept;
    GradeSet operator|(const GradeSet& other) const;
    GradeSet operator&(const GradeSet& other) const;
    GradeSet operator-(const GradeSet& other) const;
    bool operator==(const GradeSet& other) const noexcept;
    bool operator!=(const GradeSet& other) const noexcept;
    friend std::ostream& operator<<(std::ostream& output, const GradeSet& set);
private:
    Grade* data_;
    std::size_t size_;
    std::size_t capacity_;
    std::size_t find_student(int student_id) const noexcept;
    void reserve(std::size_t new_capacity);
};
