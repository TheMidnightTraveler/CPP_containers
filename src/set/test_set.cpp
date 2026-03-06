#include <gtest/gtest.h>

#include "s21_set.h"

using std::set;

TEST(set, default_constructor) {
  {
    set<int> s;
    s21::set<int> s21s;

    EXPECT_EQ(s21s.empty(), s.empty());

    EXPECT_TRUE(s.begin() == s.end());
    EXPECT_TRUE(s21s.begin() == s21s.end());
    EXPECT_TRUE(s.cbegin() == s.cend());
    EXPECT_TRUE(s21s.cbegin() == s21s.cend());

    EXPECT_EQ(s21s.size(), s.size());
    EXPECT_GT(s21s.max_size(), s.max_size());
  }
  {
    const set<int> s;
    const s21::set<int> s21s;

    EXPECT_EQ(s21s.empty(), s.empty());

    EXPECT_TRUE(s.begin() == s.end());
    EXPECT_TRUE(s21s.begin() == s21s.end());
    EXPECT_TRUE(s.cbegin() == s.cend());
    EXPECT_TRUE(s21s.cbegin() == s21s.cend());

    EXPECT_EQ(s21s.size(), s.size());
    EXPECT_GT(s21s.max_size(), s.max_size());
  }
}

TEST(set, list_constructor) {
  const std::initializer_list<int> l{1, 2, 3};

  set<int> s(l);
  s21::set<int> s21s(l);

  EXPECT_EQ(s21s.size(), s.size());

  auto s_it = s21s.begin();
  for (auto it = s.begin(); it != s.end(); ++it, ++s_it) {
    EXPECT_EQ(*it, *s_it);
  }
}

TEST(set, copy_constructor) {
  s21::set<int> s21s_1{1, 2, 3};
  s21::set<int> s21s_2 = s21s_1;

  EXPECT_EQ(s21s_1.size(), s21s_2.size());

  auto s1_it = s21s_1.begin();
  for (auto s2_it = s21s_2.begin(); s2_it != s21s_2.end(); ++s2_it, ++s1_it) {
    EXPECT_EQ(*s2_it, *s1_it);
  }
}

TEST(set, move_constructor) {
  const std::initializer_list<int> l{1, 2, 3};
  s21::set<int> s21s_1(l);
  s21::set<int> s21s_2(std::move(s21s_1));

  EXPECT_TRUE(s21s_1.empty());
  EXPECT_EQ(s21s_2.size(), l.size());

  auto s21_it = s21s_2.begin();
  auto l_it = l.begin();
  while (s21_it != s21s_2.end() && l_it != l.end()) {
    EXPECT_EQ(*s21_it, *l_it);
    ++s21_it;
    ++l_it;
  }
}

TEST(set, assignment_operator) {
  const std::initializer_list<int> l{1, 2, 3};
  s21::set<int> s21s_1(l);
  s21::set<int> s21s_2;
  s21s_2 = std::move(s21s_1);

  EXPECT_TRUE(s21s_1.empty());
  EXPECT_EQ(s21s_2.size(), l.size());

  auto s21_it = s21s_2.begin();
  auto l_it = l.begin();
  while (s21_it != s21s_2.end() && l_it != l.end()) {
    EXPECT_EQ(*s21_it, *l_it);
    ++s21_it;
    ++l_it;
  }
}

TEST(set, begin) {
  const std::initializer_list<int> l{3, 2};
  {
    s21::set<int> s21s(l);
    std::set<int> s(l);

    EXPECT_EQ(*s21s.begin(), *s.begin());
    EXPECT_EQ(*s21s.cbegin(), *s.cbegin());

    s21s.insert(1);
    s.insert(1);

    EXPECT_EQ(*s21s.begin(), *s.begin());
    EXPECT_EQ(*s21s.cbegin(), *s.cbegin());
  }
  {
    const s21::set<int> s21s(l);
    const std::set<int> s(l);

    EXPECT_EQ(*s21s.begin(), *s.begin());
    EXPECT_EQ(*s21s.cbegin(), *s.cbegin());
  }
}

TEST(set, end) {
  const std::initializer_list<int> l{1, 2};

  {
    s21::set<int> s21s(l);
    std::set<int> s(l);

    EXPECT_EQ(*(--s21s.end()), *(--s.end()));
    EXPECT_EQ(*(--s21s.cend()), *(--s.cend()));

    s21s.insert(3);
    s.insert(3);

    EXPECT_EQ(*(--s21s.end()), *(--s.end()));
    EXPECT_EQ(*(--s21s.cend()), *(--s.cend()));
  }
  {
    const s21::set<int> s21s(l);
    const std::set<int> s(l);

    EXPECT_EQ(*(--s21s.end()), *(--s.end()));
    EXPECT_EQ(*(--s21s.cend()), *(--s.cend()));
  }
}

TEST(set, empty) {
  const std::initializer_list<int> l{1, 2};

  {
    s21::set<int> s21s(l);
    std::set<int> s(l);

    EXPECT_EQ(s21s.empty(), s.empty());
  }
  {
    s21::set<int> s21s;
    std::set<int> s;

    EXPECT_EQ(s21s.empty(), s.empty());
  }
}

TEST(set, size) {
  s21::set<int> s21_s({1, 2, 3, 4, 5});
  std::set<int> s({1, 2, 3, 4, 5});

  EXPECT_EQ(s21_s.size(), s.size());

  s21_s.insert(6);
  s.insert(6);
  EXPECT_EQ(s21_s.size(), s.size());

  s21_s.erase(s21_s.find(6));
  s.erase(s.find(6));
  EXPECT_EQ(s21_s.size(), s.size());

  s21_s.clear();
  s.clear();
  EXPECT_EQ(s21_s.size(), s.size());
}

TEST(set, max_size) {
  s21::set<int> s21s;
  std::set<int> s;

  EXPECT_GT(s21s.max_size(), s.max_size());
}

TEST(set, clear) {
  s21::set<int> s21_s({1, 2, 3, 4, 5});
  std::set<int> s({1, 2, 3, 4, 5});

  s21_s.clear();
  s.clear();
  EXPECT_EQ(s21_s.size(), s.size());
  EXPECT_EQ(s21_s.empty(), s.empty());
  EXPECT_EQ(s21_s.begin(), s21_s.end());
}

TEST(set, insert) {
  s21::set<int> s21_s;
  std::set<int> s;

  s21_s.insert(3);
  s.insert(3);

  EXPECT_EQ(s21_s.size(), s.size());
  EXPECT_EQ(s21_s.empty(), s.empty());
  EXPECT_EQ(*s21_s.begin(), *s.begin());
  EXPECT_EQ(s21_s.find(3) != s21_s.end(), s.find(3) != s.end());

  s21_s.insert(2);
  s21_s.insert(1);
  s.insert(2);
  s.insert(1);

  EXPECT_EQ(s21_s.size(), s.size());
  EXPECT_EQ(s21_s.empty(), s.empty());

  auto s21_it = s21_s.begin();
  auto it = s.begin();
  while (it != s.end()) {
    EXPECT_EQ(*s21_it++, *it++);
  }

  s21_s.insert(4);
  s.insert({4});

  EXPECT_EQ(s21_s.size(), s.size());
  EXPECT_EQ(s21_s.empty(), s.empty());

  s21_it = s21_s.begin();
  it = s.begin();
  while (it != s.end()) {
    EXPECT_EQ(*s21_it++, *it++);
  }
}

TEST(set, swap) {
  s21::set<int> s21_s1({1, 2});
  s21::set<int> s21_s2({3, 4, 5});
  std::set<int> m1({1, 2});
  std::set<int> m2({3, 4, 5});

  m1.swap(m2);
  s21_s1.swap(s21_s2);

  EXPECT_EQ(m1.size(), s21_s1.size());
  EXPECT_EQ(m2.size(), s21_s2.size());

  auto s21_it = s21_s1.begin();
  for (auto it = m1.begin(); it != m1.end(); ++it, ++s21_it) {
    EXPECT_EQ(*it, *s21_it);
  }

  s21_it = s21_s2.begin();
  for (auto it = m2.begin(); it != m2.end(); ++it, ++s21_it) {
    EXPECT_EQ(*it, *s21_it);
  }
}

TEST(set, merge) {
  {
    s21::set<int> s21_s1({1, 2});
    s21::set<int> s21_s2({3, 4, 5});
    std::set<int> m1({1, 2});
    std::set<int> m2({3, 4, 5});

    m1.merge(m2);
    s21_s1.merge(s21_s2);

    EXPECT_EQ(m1.size(), s21_s1.size());
    EXPECT_EQ(m2.size(), s21_s2.size());

    auto s21_it = s21_s1.begin();
    for (auto it = m1.begin(); it != m1.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }
  }
  {
    s21::set<int> s21_s1({1, 2});
    s21::set<int> s21_s2({2, 3, {4}});
    std::set<int> m1({1, 2});
    std::set<int> m2({2, 3, {4}});

    m1.merge(m2);
    s21_s1.merge(s21_s2);

    EXPECT_EQ(m1.size(), s21_s1.size());
    EXPECT_EQ(m2.size(), s21_s2.size());

    auto s21_it = s21_s1.begin();
    for (auto it = m1.begin(); it != m1.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }

    s21_it = s21_s2.begin();
    for (auto it = m2.begin(); it != m2.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }
  }
  {
    s21::set<int> s21_s1({1, 2});
    s21::set<int> s21_s2;
    std::set<int> m1({1, 2});
    std::set<int> m2;

    m1.merge(m2);
    s21_s1.merge(s21_s2);

    EXPECT_EQ(m1.size(), s21_s1.size());
    EXPECT_EQ(m2.size(), s21_s2.size());

    auto s21_it = s21_s1.begin();
    for (auto it = m1.begin(); it != m1.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }
  }
}

TEST(set, erase) {
  {
    s21::set<int> s21_s({1, 2, 3, 4, 5});
    std::set<int> s({1, 2, 3, 4, 5});

    s21_s.erase(s21_s.begin());
    s.erase(s.begin());
    EXPECT_EQ(s.size(), s21_s.size());

    auto s21_it = s21_s.begin();
    for (auto it = s.begin(); it != s.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }

    s21_s.erase(++s21_s.begin());
    s.erase(++s.begin());
    EXPECT_EQ(s.size(), s21_s.size());

    s21_it = s21_s.begin();
    for (auto it = s.begin(); it != s.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }

    s21_s.erase(--s21_s.end());
    s.erase(--s.end());
    EXPECT_EQ(s.size(), s21_s.size());

    s21_it = s21_s.begin();
    for (auto it = s.begin(); it != s.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }
  }
  {
    s21::set<int> s21_s({1, 2, 3, 4, 5});
    std::set<int> s({1, 2, 3, 4, 5});

    auto s21_it = s21_s.begin();
    auto it = s.begin();
    while (it != s.end()) {
      auto s21_next = s21_it;
      ++s21_next;

      auto next = it;
      ++next;

      s21_s.erase(s21_it);
      s.erase(it);

      it = next;
      s21_it = s21_next;
    }

    EXPECT_EQ(s.size(), s21_s.size());
    EXPECT_EQ(s.empty(), s21_s.empty());
  }
}

TEST(set, find) {
  s21::set<int> s21_s({1, 2, 3, 4, 5});
  std::set<int> s({1, 2, 3, 4, 5});

  EXPECT_EQ(*s21_s.find(3), *s.find(3));
  EXPECT_EQ(*s21_s.find(1), *s.find(1));
  EXPECT_EQ(*s21_s.find(5), *s.find(5));
  EXPECT_EQ(s21_s.find(0) == s21_s.end(), s.find(0) == s.end());
  EXPECT_EQ(s21_s.find(6) == s21_s.end(), s.find(6) == s.end());
}

TEST(set, contains) {
  s21::set<int> s21_s({1, 2, 3, 4, 5});
  std::set<int> s({1, 2, 3, 4, 5});

  EXPECT_EQ(s.contains(1), s21_s.contains(1));
  EXPECT_EQ(s.contains(5), s21_s.contains(5));
  EXPECT_EQ(s.contains(0), s21_s.contains(0));
}

TEST(set, insert_many) {
  {
    s21::set<int> s;
    auto results = s.insert_many(1, 2, 3);

    EXPECT_EQ(s.size(), 3);
    for (auto& result : results) {
      EXPECT_TRUE(result.second);
    }
  }
  {
    s21::set<int> s({1, 2});
    auto results = s.insert_many(2, 3);

    EXPECT_EQ(s.size(), 3);
    EXPECT_FALSE(results[0].second);
    EXPECT_TRUE(results[1].second);
  }
  {
    s21::set<int> s;
    auto results = s.insert_many();

    EXPECT_TRUE(results.empty());
  }
  {
    s21::set<int> s;
    auto results = s.insert_many(1, 1, 1);

    EXPECT_EQ(s.size(), 1);
    EXPECT_TRUE(results[0].second);
    EXPECT_FALSE(results[1].second);
    EXPECT_FALSE(results[2].second);
  }
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
