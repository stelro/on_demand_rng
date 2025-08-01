#include "rng.hpp"

#include <gtest/gtest.h>

TEST(RNGTest, GeneratesCorrectCountInt) {
    const size_t count = 100;
    const int low = 1;
    const int high = 6;
    RNG<int> rng(count, low, high);

    size_t seen = 0;
    for (int value : rng) {
        ++seen;
        EXPECT_GE(value, low);
        EXPECT_LE(value, high);
    }
    EXPECT_EQ(seen, count);
}

TEST(RNGTest, IndependentIterators) {
    const size_t count = 50;
    RNG<int> rng(count, 0, 10);

    size_t firstCount = 0;
    for (auto it = rng.begin(); it != rng.end(); ++it) {
        ++firstCount;
    }
    size_t secondCount = 0;
    for (auto it = rng.begin(); it != rng.end(); ++it) {
        ++secondCount;
    }

    EXPECT_EQ(firstCount, count);
    EXPECT_EQ(secondCount, count);
}

TEST(RNGTest, GeneratesCorrectCountDouble) {
    const size_t count = 200;
    const double low = -1.5;
    const double high = 2.5;
    RNG<double> rng(count, low, high);

    size_t seen = 0;
    for (double value : rng) {
        ++seen;
        EXPECT_GE(value, low);
        EXPECT_LE(value, high);
    }
    EXPECT_EQ(seen, count);
}

TEST(RNGTest, SequencesDiffer) {
    const size_t count = 1000;
    RNG<int> rng(count, 0, 100);

    std::vector<int> seq1;
    for (int v : rng) seq1.push_back(v);

    std::vector<int> seq2;
    for (int v : rng) seq2.push_back(v);

    // They should not be exactly the same
    bool all_equal = std::equal(seq1.begin(), seq1.end(), seq2.begin());
    EXPECT_FALSE(all_equal);
}

