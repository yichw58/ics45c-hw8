// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for split_odd_even. It is graded: the autograder runs it against a
// correct implementation and against several with one bug each. A test is worth something only
// when it passes on the correct implementation and fails on a broken one, so a test that always
// fails (or that tests nothing) earns nothing.
//
// One example is given. Add tests of your own: the order the numbers come out in, the format of
// each file, and the edges (no numbers at all, only odds, only evens, negative numbers).
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "process_numbers.hpp"

TEST(ProcessNumbersTests, EvensAreWrittenOneToALine) {
    std::istringstream numbers{"4 2 6"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(evens.str(), "2\n4\n6\n");
}

// ADD YOUR TESTS HERE:
TEST(ProcessNumbersTests, NumbersAreSorted) {
    std::istringstream numbers{"9 4 3 8 1 2 5"};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "1 3 5 9 \n" ||
                odds.str() == "1 3 5 9\n");
    EXPECT_TRUE(evens.str() == "2\n4\n8\n" ||
                evens.str() == "2\n4\n8");
}

TEST(ProcessNumbersTests, EmptyInput) {
    std::istringstream numbers{""};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_EQ(odds.str(), "\n");
    EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, OnlyOdds) {
    std::istringstream numbers{"5 1 3"};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "1 3 5 \n" ||
                odds.str() == "1 3 5\n");
    EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, OnlyEvens) {
    std::istringstream numbers{"6 2 4"};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_EQ(odds.str(), "\n");
    EXPECT_TRUE(evens.str() == "2\n4\n6\n" ||
                evens.str() == "2\n4\n6");
}

TEST(ProcessNumbersTests, NegativeNumbers) {
    std::istringstream numbers{"-3 -2 -5 -4 1 2"};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "-5 -3 1 \n" ||
                odds.str() == "-5 -3 1\n");
    EXPECT_TRUE(evens.str() == "-4\n-2\n2\n" ||
                evens.str() == "-4\n-2\n2");
}

TEST(ProcessNumbersTests, DuplicatesArePreserved) {
    std::istringstream numbers{"3 2 3 2 1 1"};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "1 1 3 3 \n" ||
                odds.str() == "1 1 3 3\n");
    EXPECT_TRUE(evens.str() == "2\n2\n" ||
                evens.str() == "2\n2");
}

TEST(ProcessNumbersTests, ZeroIsEven) {
    std::istringstream numbers{"0"};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_EQ(odds.str(), "\n");
    EXPECT_TRUE(evens.str() == "0\n" ||
                evens.str() == "0");
}

TEST(ProcessNumbersTests, WhitespaceOnly) {
    std::istringstream numbers{" \n\t "};
    std::ostringstream odds;
    std::ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_EQ(odds.str(), "\n");
    EXPECT_EQ(evens.str(), "");
}
