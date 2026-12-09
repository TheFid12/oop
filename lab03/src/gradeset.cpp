#include "gradeset.h"

#include <utility>

GradeSet::GradeSet() noexcept
    : data_(nullptr), size_(0), capacity_(0) {}

GradeSet::GradeSet(const GradeSet& other)
    : data_(nullptr), size_(other.size_), capacity_(other.size_) {
    if (capacity_ == 0) {
        return;
    }
    data_ = new Grade[capacity_];
    for (std::size_t index = 0; index < size_; ++index) {
        data_[index] = other.data_[index];
    }
}

GradeSet::GradeSet(GradeSet&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

GradeSet& GradeSet::operator=(const GradeSet& other) {
    if (this != &other) {
        GradeSet copy(other);
        swap(copy);
    }
    return *this;
}

GradeSet& GradeSet::operator=(GradeSet&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

GradeSet::~GradeSet() {
    delete[] data_;
}

void GradeSet::swap(GradeSet& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

bool GradeSet::add(const Grade& grade) {
    const std::size_t existing_index = find_student(grade.student_id());
    if (existing_index < size_) {
        if (data_[existing_index] == grade) {
            return false;
        }
        data_[existing_index] = grade;
        return true;
    }
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_] = grade;
    ++size_;
    return true;
}

bool GradeSet::remove(const Grade& grade) noexcept {
    const std::size_t index = find_student(grade.student_id());
    if (index == size_) {
        return false;
    }
    for (std::size_t current = index; current + 1 < size_; ++current) {
        data_[current] = data_[current + 1];
    }
    --size_;
    return true;
}

bool GradeSet::contains(const Grade& grade) const noexcept {
    return find_student(grade.student_id()) < size_;
}

bool GradeSet::operator()(const Grade& grade) const noexcept {
    return contains(grade);
}

std::size_t GradeSet::size() const noexcept {
    return size_;
}

bool GradeSet::empty() const noexcept {
    return size_ == 0;
}

GradeSet& GradeSet::operator+=(const Grade& grade) {
    add(grade);
    return *this;
}

GradeSet& GradeSet::operator-=(const Grade& grade) noexcept {
    remove(grade);
    return *this;
}

GradeSet GradeSet::operator|(const GradeSet& other) const {
    GradeSet result(*this);
    for (std::size_t index = 0; index < other.size_; ++index) {
        result.add(other.data_[index]);
    }
    return result;
}

GradeSet GradeSet::operator&(const GradeSet& other) const {
    GradeSet result;
    for (std::size_t index = 0; index < size_; ++index) {
        if (other.contains(data_[index])) {
            result.add(data_[index]);
        }
    }
    return result;
}

GradeSet GradeSet::operator-(const GradeSet& other) const {
    GradeSet result;
    for (std::size_t index = 0; index < size_; ++index) {
        if (!other.contains(data_[index])) {
            result.add(data_[index]);
        }
    }
    return result;
}

bool GradeSet::operator==(const GradeSet& other) const noexcept {
    if (size_ != other.size_) {
        return false;
    }
    for (std::size_t index = 0; index < size_; ++index) {
        const std::size_t other_index = other.find_student(data_[index].student_id());
        if (other_index == other.size_ || data_[index] != other.data_[other_index]) {
            return false;
        }
    }
    return true;
}

bool GradeSet::operator!=(const GradeSet& other) const noexcept {
    return !(*this == other);
}

std::size_t GradeSet::find_student(int student_id) const noexcept {
    for (std::size_t index = 0; index < size_; ++index) {
        if (data_[index].student_id() == student_id) {
            return index;
        }
    }
    return size_;
}

void GradeSet::reserve(std::size_t new_capacity) {
    Grade* new_data = new Grade[new_capacity];
    for (std::size_t index = 0; index < size_; ++index) {
        new_data[index] = data_[index];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

std::ostream& operator<<(std::ostream& output, const GradeSet& set) {
    output << '{';
    if (set.size_ > 0) {
        output << ' ';
    }
    for (std::size_t index = 0; index < set.size_; ++index) {
        if (index > 0) {
            output << ", ";
        }
        output << '(' << set.data_[index].student_id()
               << ", " << set.data_[index].grade() << ')';
    }
    if (set.size_ > 0) {
        output << ' ';
    }
    output << '}';
    return output;
}
