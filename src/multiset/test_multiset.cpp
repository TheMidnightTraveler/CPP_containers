#include <gtest/gtest.h>

#include "s21_multiset.h"

using namespace std;

TEST(multiset, standart_constructor) {
  multiset<int> ms;
  s21::multiset<int> s21ms;

  EXPECT_EQ(ms.empty(), s21ms.empty());
  EXPECT_EQ(ms.size(), s21ms.size());
}

TEST(multiset, initializer_list_constructor) {
  {
    multiset<int> ms = {1, 2, 3};
    s21::multiset<int> s21ms = {1, 2, 3};

    EXPECT_EQ(ms.size(), s21ms.size());

    auto it = ms.begin();
    auto s21it = s21ms.begin();
    while (it != ms.end()) EXPECT_EQ(*(it++), *(s21it++));
  }
  {
    multiset<int> ms = {1, 1, 1};
    s21::multiset<int> s21ms = {1, 1, 1};

    EXPECT_EQ(ms.size(), s21ms.size());

    auto it = ms.begin();
    auto s21it = s21ms.begin();
    while (it != ms.end()) EXPECT_EQ(*(it++), *(s21it++));
  }
  {
    multiset<int> ms = {3, 2, 1};
    s21::multiset<int> s21ms = {3, 2, 1};

    EXPECT_EQ(ms.size(), s21ms.size());

    auto it = ms.begin();
    auto s21it = s21ms.begin();
    while (it != ms.end()) EXPECT_EQ(*(it++), *(s21it++));
  }
}

TEST(multiset, copy_constructor) {
  s21::multiset<int> s21ms = {1, 2, 3};
  s21::multiset<int> s21ms_copy = s21ms;

  EXPECT_EQ(s21ms.size(), s21ms_copy.size());

  auto s21it = s21ms.begin();
  auto s21it_copy = s21ms_copy.begin();
  while (s21it != s21ms.end()) EXPECT_EQ(*(s21it++), *(s21it_copy++));
}

TEST(multiset, move_constructor) {
  s21::multiset<int> s21ms = {1, 2, 3};
  s21::multiset<int> s21ms_move(std::move(s21ms));

  EXPECT_TRUE(s21ms.empty());
  EXPECT_EQ(s21ms_move.size(), 3u);

  auto s21it = s21ms_move.begin();
  EXPECT_EQ(*(s21it++), 1);
  EXPECT_EQ(*(s21it++), 2);
  EXPECT_EQ(*(s21it++), 3);
}

TEST(multiset, assignment_operator) {
  s21::multiset<int> s21ms = {1, 2, 3};
  s21::multiset<int> s21ms_move = std::move(s21ms);

  EXPECT_TRUE(s21ms.empty());
  EXPECT_EQ(s21ms_move.size(), 3u);

  auto s21it = s21ms_move.begin();
  EXPECT_EQ(*(s21it++), 1);
  EXPECT_EQ(*(s21it++), 2);
  EXPECT_EQ(*(s21it++), 3);
}

TEST(multiset, iterator) {
  multiset<int> ms = {1, 2, 3};
  s21::multiset<int> s21ms = {1, 2, 3};

  EXPECT_EQ(*ms.begin(), *s21ms.begin());
  EXPECT_EQ(*(--ms.end()), *(--s21ms.end()));
  EXPECT_EQ(*ms.cbegin(), *s21ms.cbegin());
  EXPECT_EQ(*(--ms.cend()), *(--s21ms.cend()));
}

TEST(multiset, empty) {
  {
    multiset<int> ms;
    s21::multiset<int> s21ms;

    EXPECT_EQ(ms.empty(), s21ms.empty());
  }
  {
    multiset<int> ms = {1, 2, 3};
    s21::multiset<int> s21ms = {1, 2, 3};

    EXPECT_EQ(ms.empty(), s21ms.empty());
  }
}

TEST(multiset, size) {
  {
    multiset<int> ms;
    s21::multiset<int> s21ms;

    EXPECT_EQ(ms.size(), s21ms.size());
  }
  {
    multiset<int> ms = {1, 2, 3};
    s21::multiset<int> s21ms = {1, 2, 3};

    EXPECT_EQ(ms.size(), s21ms.size());

    ms.clear();
    s21ms.clear();

    EXPECT_EQ(ms.size(), s21ms.size());
  }
}

TEST(multiset, clear) {
  multiset<int> ms = {1, 2, 3};
  s21::multiset<int> s21ms = {1, 2, 3};

  ms.clear();
  s21ms.clear();

  EXPECT_EQ(ms.size(), s21ms.size());
  EXPECT_EQ(ms.empty(), s21ms.empty());
  EXPECT_EQ(s21ms.begin(), s21ms.end());
}

TEST(multiset, insert) {
  multiset<int> ms;
  s21::multiset<int> s21ms;

  ms.insert(1);
  ms.insert(3);
  ms.insert(3);
  ms.insert(1);
  ms.insert(77);

  s21ms.insert(1);
  s21ms.insert(3);
  s21ms.insert(3);
  s21ms.insert(1);
  s21ms.insert(77);

  EXPECT_EQ(ms.size(), s21ms.size());
  EXPECT_EQ(ms.empty(), s21ms.empty());

  auto it = ms.begin();
  auto s21it = s21ms.begin();
  while (it != ms.end()) EXPECT_EQ(*(it++), *(s21it++));
}

TEST(multiset, erase) {
  multiset<int> ms = {1, 2, 3, 42, 42, 42};
  s21::multiset<int> s21ms = {1, 2, 3, 42, 42, 42};

  ms.erase(ms.find(1));
  ms.erase(ms.find(42));
  ms.erase(ms.find(42));

  s21ms.erase(s21ms.find(1));
  s21ms.erase(s21ms.find(42));
  s21ms.erase(s21ms.find(42));

  EXPECT_EQ(ms.size(), s21ms.size());
  EXPECT_EQ(ms.empty(), s21ms.empty());

  auto it = ms.begin();
  auto s21it = s21ms.begin();
  while (it != ms.end()) EXPECT_EQ(*(it++), *(s21it++));
}

TEST(multiset, count) {
  multiset<int> ms = {1, 2, 3, 42, 42, 42};
  s21::multiset<int> s21ms = {1, 2, 3, 42, 42, 42};

  EXPECT_EQ(ms.count(77), s21ms.count(77));
  EXPECT_EQ(ms.count(1), s21ms.count(1));
  EXPECT_EQ(ms.count(3), s21ms.count(3));
  EXPECT_EQ(ms.count(42), s21ms.count(42));
}

TEST(multiset, find) {
  multiset<int> ms = {1, 2, 3, 42, 42, 42};
  s21::multiset<int> s21ms = {1, 2, 3, 42, 42, 42};

  EXPECT_EQ(*ms.find(3), *s21ms.find(3));
  EXPECT_EQ(*ms.find(1), *s21ms.find(1));
  EXPECT_EQ(*(--ms.find(77)), *(--s21ms.find(77)));
}

TEST(multiset, contains) {
  multiset<int> ms = {1, 2, 3, 42, 42, 42};
  s21::multiset<int> s21ms = {1, 2, 3, 42, 42, 42};

  EXPECT_EQ(ms.contains(1), s21ms.contains(1));
  EXPECT_EQ(ms.contains(42), s21ms.contains(42));
  EXPECT_EQ(ms.contains(77), s21ms.contains(77));
}

TEST(multiset, equal_range) {
  multiset<int> ms = {1, 2, 3, 42, 42, 42, 77};
  s21::multiset<int> s21ms = {1, 2, 3, 42, 42, 42, 77};

  EXPECT_EQ(*ms.equal_range(1).first, *s21ms.equal_range(1).first);
  EXPECT_EQ(*ms.equal_range(42).first, *s21ms.equal_range(42).first);
  EXPECT_EQ(*ms.equal_range(1).second, *s21ms.equal_range(1).second);
  EXPECT_EQ(*ms.equal_range(42).second, *s21ms.equal_range(42).second);
}

TEST(multiset, lower_bound) {
  multiset<int> ms = {1, 2, 3, 42, 42, 42};
  s21::multiset<int> s21ms = {1, 2, 3, 42, 42, 42};

  EXPECT_EQ(*ms.lower_bound(1), *s21ms.lower_bound(1));
  EXPECT_EQ(*ms.lower_bound(42), *s21ms.lower_bound(42));
}

TEST(multiset, upper_bound) {
  multiset<int> ms = {1, 2, 3, 42, 42, 42, 77};
  s21::multiset<int> s21ms = {1, 2, 3, 42, 42, 42, 77};

  EXPECT_EQ(*ms.upper_bound(1), *s21ms.upper_bound(1));
  EXPECT_EQ(*ms.upper_bound(42), *s21ms.upper_bound(42));
}

TEST(multiset, insert_many) {
  s21::multiset<int> s21ms = {1, 2, 3};

  EXPECT_EQ(s21ms.insert_many(4, 5, 6).size(), 3u);
  EXPECT_EQ(s21ms.size(), 6u);

  EXPECT_EQ(*((s21ms.insert_many(7, 8, 9))[0]), 7);
  EXPECT_EQ(*((s21ms.insert_many(13, 42, 777))[2]), 777);

  EXPECT_EQ(*s21ms.find(4), 4);
  EXPECT_EQ(*s21ms.find(5), 5);
  EXPECT_EQ(*s21ms.find(6), 6);
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
