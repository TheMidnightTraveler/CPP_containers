#include <gtest/gtest.h>

#include "s21_map.h"

using std::map;

TEST(map, default_constructor) {
  {
    map<int, int> m;
    s21::map<int, int> s21m;

    EXPECT_EQ(s21m.empty(), m.empty());

    EXPECT_TRUE(m.begin() == m.end());
    EXPECT_TRUE(s21m.begin() == s21m.end());
    EXPECT_TRUE(m.cbegin() == m.cend());
    EXPECT_TRUE(s21m.cbegin() == s21m.cend());

    EXPECT_EQ(s21m.size(), m.size());
    EXPECT_EQ(s21m.max_size(), m.max_size());
  }
  {
    const map<int, int> m;
    const s21::map<int, int> s21m;

    EXPECT_EQ(s21m.empty(), m.empty());

    EXPECT_TRUE(m.begin() == m.end());
    EXPECT_TRUE(s21m.begin() == s21m.end());
    EXPECT_TRUE(m.cbegin() == m.cend());
    EXPECT_TRUE(s21m.cbegin() == s21m.cend());

    EXPECT_EQ(s21m.size(), m.size());
    EXPECT_EQ(s21m.max_size(), m.max_size());
  }
}

TEST(map, list_constructor) {
  const std::initializer_list<std::pair<const int, char>> l{
      {1, 'a'}, {2, 'b'}, {3, 'c'}};

  map<int, char> m(l);
  s21::map<int, char> s21m(l);

  EXPECT_EQ(s21m.size(), m.size());

  for (size_t i = 1; i <= 3; ++i) {
    EXPECT_EQ(m.at(i), s21m.at(i));
  }
}

TEST(map, copy_constructor) {
  s21::map<int, char> s21m_1{{1, 'a'}, {2, 'b'}, {3, 'c'}};
  s21::map<int, char> s21m_2 = s21m_1;

  EXPECT_EQ(s21m_1.size(), s21m_2.size());

  for (size_t i = 1; i <= 3; ++i) {
    EXPECT_EQ(s21m_1.at(i), s21m_2.at(i));
  }
}

TEST(map, move_constructor) {
  const std::initializer_list<std::pair<const int, char>> l{
      {1, 'a'}, {2, 'b'}, {3, 'c'}};
  s21::map<int, char> s21m_1(l);
  s21::map<int, char> s21m_2(std::move(s21m_1));

  EXPECT_TRUE(s21m_1.empty());
  EXPECT_EQ(s21m_2.size(), l.size());

  auto s21_it = s21m_2.begin();
  auto l_it = l.begin();
  while (s21_it != s21m_2.end() && l_it != l.end()) {
    EXPECT_EQ(s21_it->first, l_it->first);
    EXPECT_EQ(s21_it->second, l_it->second);
    ++s21_it;
    ++l_it;
  }
}

TEST(map, assignment_operator) {
  const std::initializer_list<std::pair<const int, char>> l{
      {1, 'a'}, {2, 'b'}, {3, 'c'}};
  s21::map<int, char> s21m_1(l);
  s21::map<int, char> s21m_2;
  s21m_2 = std::move(s21m_1);

  EXPECT_TRUE(s21m_1.empty());
  EXPECT_EQ(s21m_2.size(), l.size());

  auto s21_it = s21m_2.begin();
  auto l_it = l.begin();
  while (s21_it != s21m_2.end() && l_it != l.end()) {
    EXPECT_EQ(s21_it->first, l_it->first);
    EXPECT_EQ(s21_it->second, l_it->second);
    ++s21_it;
    ++l_it;
  }
}

TEST(map, at) {
  s21::map<int, char> s21m{{1, 'a'}, {2, 'b'}, {3, 'c'}};
  EXPECT_EQ(s21m.at(1), 'a');
  EXPECT_EQ(s21m.at(2), 'b');
  EXPECT_EQ(s21m.at(3), 'c');

  EXPECT_THROW(s21m.at(0), std::out_of_range);
}

TEST(map, square_braces_operator) {
  const std::initializer_list<std::pair<const int, char>> l{
      {1, 'a'}, {2, 'b'}, {3, 'c'}};
  s21::map<int, char> s21m(l);
  std::map<int, char> m(l);

  EXPECT_EQ(s21m.size(), m.size());

  for (size_t i = 1; i <= 4; ++i) {
    EXPECT_EQ(s21m[i], m[i]);
  }

  EXPECT_EQ(s21m.size(), m.size());
}

TEST(map, begin) {
  const std::initializer_list<std::pair<const int, char>> l{{3, 'c'}, {2, 'b'}};
  {
    s21::map<int, char> s21m(l);
    std::map<int, char> m(l);

    EXPECT_EQ(*s21m.begin(), *m.begin());
    EXPECT_EQ(*s21m.cbegin(), *m.cbegin());

    s21m.insert({1, 'a'});
    m.insert({1, 'a'});

    EXPECT_EQ(*s21m.begin(), *m.begin());
    EXPECT_EQ(*s21m.cbegin(), *m.cbegin());
  }
  {
    const s21::map<int, char> s21m(l);
    const std::map<int, char> m(l);

    EXPECT_EQ(*s21m.begin(), *m.begin());
    EXPECT_EQ(*s21m.cbegin(), *m.cbegin());
  }
}

TEST(map, end) {
  const std::initializer_list<std::pair<const int, char>> l{{1, 'c'}, {2, 'b'}};

  {
    s21::map<int, char> s21m(l);
    std::map<int, char> m(l);

    EXPECT_EQ(*(--s21m.end()), *(--m.end()));
    EXPECT_EQ(*(--s21m.cend()), *(--m.cend()));

    s21m.insert({3, 'c'});
    m.insert({3, 'c'});

    EXPECT_EQ(*(--s21m.end()), *(--m.end()));
    EXPECT_EQ(*(--s21m.cend()), *(--m.cend()));
  }
  {
    const s21::map<int, char> s21m(l);
    const std::map<int, char> m(l);

    EXPECT_EQ(*(--s21m.end()), *(--m.end()));
    EXPECT_EQ(*(--s21m.cend()), *(--m.cend()));
  }
}

TEST(map, empty) {
  const std::initializer_list<std::pair<const int, char>> l{{1, 'c'}, {2, 'b'}};

  {
    s21::map<int, char> s21m(l);
    std::map<int, char> m(l);

    EXPECT_EQ(s21m.empty(), m.empty());
  }
  {
    s21::map<int, char> s21m;
    std::map<int, char> m;

    EXPECT_EQ(s21m.empty(), m.empty());
  }
}

TEST(map, size) {
  s21::map<int, char> s21_m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});
  std::map<int, char> m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});

  EXPECT_EQ(s21_m.size(), m.size());

  s21_m.insert({6, 'f'});
  m.insert({6, 'f'});
  EXPECT_EQ(s21_m.size(), m.size());

  s21_m.erase(s21_m.find(6));
  m.erase(m.find(6));
  EXPECT_EQ(s21_m.size(), m.size());

  s21_m.clear();
  m.clear();
  EXPECT_EQ(s21_m.size(), m.size());
}

TEST(map, max_size) {
  s21::map<int, char> s21m;
  std::map<int, char> m;

  EXPECT_EQ(m.max_size(), s21m.max_size());
}

TEST(map, clear) {
  s21::map<int, char> s21_m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});
  std::map<int, char> m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});

  s21_m.clear();
  m.clear();
  EXPECT_EQ(s21_m.size(), m.size());
  EXPECT_EQ(s21_m.empty(), m.empty());
  EXPECT_EQ(s21_m.begin(), s21_m.end());
}

TEST(map, insert) {
  s21::map<int, char> s21_m;
  std::map<int, char> m;

  s21_m.insert({3, 'c'});
  m.insert({3, 'c'});

  EXPECT_EQ(s21_m.size(), m.size());
  EXPECT_EQ(s21_m.empty(), m.empty());
  EXPECT_EQ(*s21_m.begin(), *m.begin());
  EXPECT_EQ(s21_m.at(3), m.at(3));
  EXPECT_EQ(s21_m[3], m[3]);

  s21_m.insert({2, 'b'});
  s21_m.insert({1, 'a'});
  m.insert({2, 'b'});
  m.insert({1, 'a'});

  EXPECT_EQ(s21_m.size(), m.size());
  EXPECT_EQ(s21_m.empty(), m.empty());

  auto s21_it = s21_m.begin();
  auto it = m.begin();
  while (it != m.end()) {
    EXPECT_EQ(*s21_it++, *it++);
  }

  s21_m.insert(4, 'd');
  m.insert({4, 'd'});

  EXPECT_EQ(s21_m.size(), m.size());
  EXPECT_EQ(s21_m.empty(), m.empty());

  s21_it = s21_m.begin();
  it = m.begin();
  while (it != m.end()) {
    EXPECT_EQ(*s21_it++, *it++);
  }
}

TEST(map, insert_or_assign) {
  s21::map<int, char> s21_m;
  std::map<int, char> m;

  s21_m.insert_or_assign(3, 'c');
  m.insert_or_assign(3, 'c');

  EXPECT_EQ(s21_m.size(), m.size());
  EXPECT_EQ(s21_m.empty(), m.empty());
  EXPECT_EQ(*s21_m.begin(), *m.begin());
  EXPECT_EQ(s21_m.at(3), m.at(3));
  EXPECT_EQ(s21_m[3], m[3]);

  s21_m.insert_or_assign(3, 'b');
  m.insert_or_assign(3, 'b');

  EXPECT_EQ(s21_m.size(), m.size());
  EXPECT_EQ(s21_m.empty(), m.empty());

  auto s21_it = s21_m.begin();
  auto it = m.begin();
  while (it != m.end()) {
    EXPECT_EQ(*s21_it++, *it++);
  }
}

TEST(map, swap) {
  s21::map<int, char> s21_m1({{1, 'c'}, {2, 'b'}});
  s21::map<int, char> s21_m2({{3, 'c'}, {4, 'd'}, {5, 'e'}});
  std::map<int, char> m1({{1, 'c'}, {2, 'b'}});
  std::map<int, char> m2({{3, 'c'}, {4, 'd'}, {5, 'e'}});

  m1.swap(m2);
  s21_m1.swap(s21_m2);

  EXPECT_EQ(m1.size(), s21_m1.size());
  EXPECT_EQ(m2.size(), s21_m2.size());

  auto s21_it = s21_m1.begin();
  for (auto it = m1.begin(); it != m1.end(); ++it, ++s21_it) {
    EXPECT_EQ(*it, *s21_it);
  }

  s21_it = s21_m2.begin();
  for (auto it = m2.begin(); it != m2.end(); ++it, ++s21_it) {
    EXPECT_EQ(*it, *s21_it);
  }
}

TEST(map, merge) {
  {
    s21::map<int, char> s21_m1({{1, 'c'}, {2, 'b'}});
    s21::map<int, char> s21_m2({{3, 'c'}, {4, 'd'}, {5, 'e'}});
    std::map<int, char> m1({{1, 'c'}, {2, 'b'}});
    std::map<int, char> m2({{3, 'c'}, {4, 'd'}, {5, 'e'}});

    m1.merge(m2);
    s21_m1.merge(s21_m2);

    EXPECT_EQ(m1.size(), s21_m1.size());
    EXPECT_EQ(m2.size(), s21_m2.size());

    auto s21_it = s21_m1.begin();
    for (auto it = m1.begin(); it != m1.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }
  }
  {
    s21::map<int, char> s21_m1({{1, 'c'}, {2, 'b'}});
    s21::map<int, char> s21_m2({{2, 'b'}, {3, 'c'}, {4, 'd'}});
    std::map<int, char> m1({{1, 'c'}, {2, 'b'}});
    std::map<int, char> m2({{2, 'b'}, {3, 'c'}, {4, 'd'}});

    m1.merge(m2);
    s21_m1.merge(s21_m2);

    EXPECT_EQ(m1.size(), s21_m1.size());
    EXPECT_EQ(m2.size(), s21_m2.size());

    auto s21_it = s21_m1.begin();
    for (auto it = m1.begin(); it != m1.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }

    s21_it = s21_m2.begin();
    for (auto it = m2.begin(); it != m2.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }
  }
  {
    s21::map<int, char> s21_m1({{1, 'c'}, {2, 'b'}});
    s21::map<int, char> s21_m2;
    std::map<int, char> m1({{1, 'c'}, {2, 'b'}});
    std::map<int, char> m2;

    m1.merge(m2);
    s21_m1.merge(s21_m2);

    EXPECT_EQ(m1.size(), s21_m1.size());
    EXPECT_EQ(m2.size(), s21_m2.size());

    auto s21_it = s21_m1.begin();
    for (auto it = m1.begin(); it != m1.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }
  }
}

TEST(map, erase) {
  {
    s21::map<int, char> s21_m(
        {{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});
    std::map<int, char> m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});

    s21_m.erase(s21_m.begin());
    m.erase(m.begin());
    EXPECT_EQ(m.size(), s21_m.size());

    auto s21_it = s21_m.begin();
    for (auto it = m.begin(); it != m.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }

    s21_m.erase(++s21_m.begin());
    m.erase(++m.begin());
    EXPECT_EQ(m.size(), s21_m.size());

    s21_it = s21_m.begin();
    for (auto it = m.begin(); it != m.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }

    s21_m.erase(--s21_m.end());
    m.erase(--m.end());
    EXPECT_EQ(m.size(), s21_m.size());

    s21_it = s21_m.begin();
    for (auto it = m.begin(); it != m.end(); ++it, ++s21_it) {
      EXPECT_EQ(*it, *s21_it);
    }
  }
  {
    s21::map<int, char> s21_m(
        {{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});
    std::map<int, char> m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});

    auto s21_it = s21_m.begin();
    auto it = m.begin();
    while (it != m.end()) {
      auto s21_next = s21_it;
      ++s21_next;

      auto next = it;
      ++next;

      s21_m.erase(s21_it);
      m.erase(it);

      it = next;
      s21_it = s21_next;
    }

    EXPECT_EQ(m.size(), s21_m.size());
    EXPECT_EQ(m.empty(), s21_m.empty());
  }
}

TEST(map, find) {
  s21::map<int, char> s21_m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});
  std::map<int, char> m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});

  EXPECT_EQ(*s21_m.find(3), *m.find(3));
  EXPECT_EQ(*s21_m.find(1), *m.find(1));
  EXPECT_EQ(*s21_m.find(5), *m.find(5));
  EXPECT_EQ(s21_m.find(0) == s21_m.end(), m.find(0) == m.end());
  EXPECT_EQ(s21_m.find(6) == s21_m.end(), m.find(6) == m.end());
}

TEST(map, contains) {
  s21::map<int, char> s21_m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});
  std::map<int, char> m({{1, 'c'}, {2, 'b'}, {3, 'c'}, {4, 'd'}, {5, 'e'}});

  EXPECT_EQ(m.contains(1), s21_m.contains(1));
  EXPECT_EQ(m.contains(5), s21_m.contains(5));
  EXPECT_EQ(m.contains(0), s21_m.contains(0));
}

TEST(map, insert_many) {
  {
    s21::map<int, char> m;
    auto results =
        m.insert_many(std::pair{1, 'a'}, std::pair{2, 'b'}, std::pair{3, 'c'});

    EXPECT_EQ(m.size(), 3u);
    EXPECT_EQ(results.size(), 3u);
    for (auto &result : results) {
      EXPECT_TRUE(result.second);
    }
  }
  {
    s21::map<int, char> m({{1, 'a'}, {2, 'b'}});
    auto results = m.insert_many(std::pair{2, 'x'}, std::pair{3, 'c'});

    EXPECT_EQ(m.size(), 3u);
    EXPECT_FALSE(results[0].second);
    EXPECT_TRUE(results[1].second);
  }
  {
    s21::map<int, char> m({{1, 'a'}, {2, 'b'}});
    auto results = m.insert_many(std::pair{1, 'x'}, std::pair{2, 'y'});

    EXPECT_EQ(m.size(), 2u);
    EXPECT_FALSE(results[0].second);
    EXPECT_FALSE(results[1].second);
  }
  {
    s21::map<int, char> m;
    auto results = m.insert_many(std::pair{1, 'a'});

    EXPECT_EQ(m.size(), 1u);
    EXPECT_TRUE(results[0].second);
  }
  {
    s21::map<int, char> m;
    auto results = m.insert_many();

    EXPECT_EQ(m.size(), 0u);
    EXPECT_TRUE(results.empty());
  }
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
