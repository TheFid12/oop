#include "gradeset.h"

#include <gtest/gtest.h>

#include <sstream>
#include <utility>

TEST(GradeSetTest, EmptySetHasNoElements) {
    GradeSet set;
    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.size(), 0U);
    EXPECT_FALSE(set.contains(Grade(10, 5)));
    EXPECT_FALSE(set(Grade(10, 5)));
}

TEST(GradeSetTest, AddUpdatesGradeByStudentId) {
    GradeSet set;
    EXPECT_TRUE(set.add(Grade(10, 3)));
    EXPECT_FALSE(set.add(Grade(10, 3)));
    EXPECT_TRUE(set.add(Grade(10, 5)));

    GradeSet expected;
    expected.add(Grade(10, 5));
    EXPECT_EQ(set.size(), 1U);
    EXPECT_EQ(set, expected);
}

TEST(GradeSetTest, RemoveMatchesStudentId) {
    GradeSet set;
    set.add(Grade(10, 5));

    EXPECT_TRUE(set.remove(Grade(10, 2)));
    EXPECT_FALSE(set.remove(Grade(10, 5)));
    EXPECT_TRUE(set.empty());
}

TEST(GradeSetTest, CopyIsIndependentAndMoveClearsSource) {
    GradeSet original;
    original.add(Grade(1, 4));
    original.add(Grade(2, 5));

    GradeSet copy(original);
    copy.add(Grade(3, 3));
    EXPECT_EQ(original.size(), 2U);
    EXPECT_EQ(copy.size(), 3U);

    copy = copy;
    EXPECT_EQ(copy.size(), 3U);

    GradeSet moved(std::move(copy));
    EXPECT_TRUE(copy.empty());
    EXPECT_EQ(moved.size(), 3U);

    GradeSet assigned;
    assigned = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(assigned.size(), 3U);
    GradeSet* self = &assigned;
    assigned = std::move(*self);
    EXPECT_EQ(assigned.size(), 3U);
}

TEST(GradeSetTest, SetOperationsUseStudentIdsAndDefinedConflictPolicy) {
    GradeSet left;
    left.add(Grade(1, 2));
    left.add(Grade(2, 3));
    left.add(Grade(3, 4));

    GradeSet right;
    right.add(Grade(2, 5));
    right.add(Grade(3, 4));
    right.add(Grade(4, 5));

    GradeSet expected_union;
    expected_union.add(Grade(1, 2));
    expected_union.add(Grade(2, 5));
    expected_union.add(Grade(3, 4));
    expected_union.add(Grade(4, 5));

    GradeSet expected_intersection;
    expected_intersection.add(Grade(2, 3));
    expected_intersection.add(Grade(3, 4));

    GradeSet expected_difference;
    expected_difference.add(Grade(1, 2));

    EXPECT_EQ(left | right, expected_union);
    EXPECT_EQ(left & right, expected_intersection);
    EXPECT_EQ(left - right, expected_difference);
    EXPECT_EQ(left.size(), 3U);
    EXPECT_EQ(right.size(), 3U);
}

TEST(GradeSetTest, EqualityDoesNotDependOnStorageOrder) {
    GradeSet first;
    first.add(Grade(1, 2));
    first.add(Grade(2, 5));

    GradeSet reordered;
    reordered.add(Grade(2, 5));
    reordered.add(Grade(1, 2));

    GradeSet different_grade;
    different_grade.add(Grade(1, 2));
    different_grade.add(Grade(2, 4));

    EXPECT_EQ(first, reordered);
    EXPECT_FALSE(first != reordered);
    EXPECT_NE(first, different_grade);
}

TEST(GradeSetTest, OperatorsChainAndStreamUsesBracesAndCommas) {
    GradeSet set;
    set += Grade(1, 4);
    set += Grade(2, 5);
    set -= Grade(1, 0);

    std::ostringstream output;
    output << set;
    EXPECT_EQ(output.str(), "{ (2, 5) }");
}

TEST(GradeSetTest, StressAddKeepsOneGradePerStudent) {
    GradeSet set;
    for (int id = 0; id < 1000; ++id) {
        EXPECT_TRUE(set.add(Grade(id, id % 6)));
    }
    for (int id = 0; id < 1000; ++id) {
        EXPECT_FALSE(set.add(Grade(id, id % 6)));
    }

    EXPECT_EQ(set.size(), 1000U);
    EXPECT_TRUE(set.contains(Grade(999, 0)));
}
