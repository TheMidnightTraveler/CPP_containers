#include <gtest/gtest.h>

#include "s21_array.h"

using namespace std;

TEST(array, empty_constructor) {
  array<int, 0> stlArray;
  s21::array<int, 0> s21Array;

  EXPECT_TRUE(stlArray.data() == nullptr);
  EXPECT_TRUE(s21Array.data() == nullptr);

  EXPECT_TRUE(stlArray.begin() == nullptr);
  EXPECT_TRUE(s21Array.begin() == nullptr);

  EXPECT_TRUE(stlArray.end() == nullptr);
  EXPECT_TRUE(s21Array.end() == nullptr);

  EXPECT_EQ(s21Array.size(), stlArray.size());
  EXPECT_EQ(s21Array.max_size(), stlArray.max_size());

  EXPECT_EQ(s21Array.empty(), stlArray.empty());
}

TEST(array, standart_constructor) {
  array<int, 3> stlArray;
  s21::array<int, 3> s21Array;

  EXPECT_EQ(s21Array.size(), stlArray.size());

  for (auto i = 0; i < 3; i++) s21Array[i] = i + 1;

  EXPECT_EQ(s21Array[0], 1);
  EXPECT_EQ(s21Array[1], 2);
  EXPECT_EQ(s21Array[2], 3);
}

TEST(array, initializer_list_constructor) {
  {
    s21::array<int, 3> s21Array = {1, 2, 3};

    EXPECT_EQ(s21Array[0], 1);
    EXPECT_EQ(s21Array[1], 2);
    EXPECT_EQ(s21Array[2], 3);
    EXPECT_EQ(s21Array.size(), 3u);
  }
  {
    array<int, 3> stlArray = {1, 2};
    s21::array<int, 3> s21Array = {1, 2};

    EXPECT_EQ(s21Array.size(), stlArray.size());
    EXPECT_EQ(s21Array[0], stlArray[0]);
    EXPECT_EQ(s21Array[1], stlArray[1]);
    EXPECT_EQ(s21Array[2], stlArray[2]);
  }
  {
    array<int, 3> stlArray = {1, 2, 3};
    s21::array<int, 3> s21Array = {1, 2, 3, 4};

    EXPECT_EQ(s21Array.size(), stlArray.size());
    EXPECT_EQ(s21Array[0], stlArray[0]);
    EXPECT_EQ(s21Array[1], stlArray[1]);
    EXPECT_EQ(s21Array[2], stlArray[2]);
  }
}

TEST(array, copy_constructor) {
  s21::array<int, 3> s21Array = {1, 2, 3};
  s21::array<int, 3> s21ArrayCopy(s21Array);

  EXPECT_EQ(s21ArrayCopy.size(), s21Array.size());
  EXPECT_EQ(s21ArrayCopy[0], s21Array[0]);
  EXPECT_EQ(s21ArrayCopy[1], s21Array[1]);
  EXPECT_EQ(s21ArrayCopy[2], s21Array[2]);
}

TEST(array, move_constructor) {
  s21::array<int, 3> s21ArrayMove = {1, 2, 3};
  s21::array<int, 3> s21Array(std::move(s21ArrayMove));

  EXPECT_EQ(s21Array[0], 1);
  EXPECT_EQ(s21Array[1], 2);
  EXPECT_EQ(s21Array[2], 3);
}

TEST(array, assignment_operator) {
  {
    s21::array<int, 3> s21Array = {1, 2, 3};
    s21::array<int, 3> s21ArrayCopy = s21Array;

    EXPECT_EQ(s21ArrayCopy[0], s21Array[0]);
    EXPECT_EQ(s21ArrayCopy[1], s21Array[1]);
    EXPECT_EQ(s21ArrayCopy[2], s21Array[2]);
  }
  {
    s21::array<int, 3> s21ArrayMove = {1, 2, 3};
    s21::array<int, 3> s21Array = std::move(s21ArrayMove);

    EXPECT_TRUE(s21ArrayMove.empty());

    EXPECT_EQ(s21Array[0], 1);
    EXPECT_EQ(s21Array[1], 2);
    EXPECT_EQ(s21Array[2], 3);
  }
}

TEST(array, at) {
  s21::array<int, 2> s21Array = {1, 2};
  EXPECT_EQ(s21Array.at(0), 1);
  EXPECT_EQ(s21Array.at(1), 2);
  ASSERT_ANY_THROW(s21Array.at(7));
  ASSERT_ANY_THROW(s21Array.at(-4));

  try {
    s21Array.at(4);
  } catch (std::exception& ex) {
    EXPECT_EQ(ex.what(), string("Index is out of range"));
  }
}

TEST(array, front_back) {
  array<int, 3> stlArray = {1, 2, 3};
  s21::array<int, 3> s21Array = {1, 22, 3};

  EXPECT_EQ(s21Array.front(), stlArray.front());
  EXPECT_EQ(s21Array.back(), stlArray.back());
}

TEST(array, data) {
  array<int, 3> stlArray = {1, 2, 3};
  s21::array<int, 3> s21Array = {1, 2, 3};

  int* data = s21Array.data();
  for (size_t i = 0; i < s21Array.size(); i++) {
    EXPECT_EQ(s21Array[i], data[i]);
  }

  EXPECT_EQ(s21Array.data(), &s21Array[0]);
  EXPECT_EQ(stlArray.data(), &stlArray[0]);
}

TEST(array, iterator) {
  array<int, 3> stlArray = {1, 2, 3};
  s21::array<int, 3> s21Array = {1, 2, 3};

  EXPECT_EQ(*s21Array.begin(), *stlArray.begin());

  int* stl = stlArray.end();
  int* s21 = s21Array.end();

  EXPECT_EQ(*(--s21), *(--stl));

  EXPECT_EQ(*s21Array.cbegin(), *stlArray.cbegin());

  const int* cstl = stlArray.cend();
  const int* cs21 = s21Array.cend();

  EXPECT_EQ(*(--cs21), *(--cstl));
}

TEST(array, empty) {
  {
    array<int, 3> stlArray = {1, 2, 3};
    s21::array<int, 3> s21Array = {1, 2, 3};

    EXPECT_EQ(s21Array.empty(), stlArray.empty());
  }
  {
    array<int, 0> stlArray;
    s21::array<int, 0> s21Array;

    EXPECT_EQ(s21Array.empty(), stlArray.empty());
  }
}

TEST(array, size_max_size) {
  {
    array<int, 3> stlArray = {1, 2, 3};
    s21::array<int, 3> s21Array = {1, 2, 3};

    EXPECT_EQ(stlArray.size(), s21Array.size());
    EXPECT_EQ(stlArray.max_size(), s21Array.max_size());
  }
  {
    array<int, 0> stlArray;
    s21::array<int, 0> s21Array;

    EXPECT_EQ(stlArray.size(), s21Array.size());
    EXPECT_EQ(stlArray.max_size(), s21Array.max_size());
  }
}

TEST(array, swap) {
  array<int, 3> stlArray = {1, 2, 3};
  array<int, 3> stlArray2 = {4, 5, 6};
  s21::array<int, 3> s21Array = {1, 2, 3};
  s21::array<int, 3> s21Array2 = {4, 5, 6};

  stlArray.swap(stlArray2);
  s21Array.swap(s21Array2);

  EXPECT_EQ(s21Array[0], stlArray[0]);
  EXPECT_EQ(s21Array[1], stlArray[1]);
  EXPECT_EQ(s21Array[2], stlArray[2]);

  EXPECT_EQ(s21Array2[0], stlArray2[0]);
  EXPECT_EQ(s21Array2[1], stlArray2[1]);
  EXPECT_EQ(s21Array2[2], stlArray2[2]);
}

TEST(array, fill) {
  array<int, 3> stlArray = {1, 2, 3};
  s21::array<int, 3> s21Array = {1, 2, 3};

  stlArray.fill(5);
  s21Array.fill(5);

  EXPECT_EQ(s21Array[0], stlArray[0]);
  EXPECT_EQ(s21Array[1], stlArray[1]);
  EXPECT_EQ(s21Array[2], stlArray[2]);
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
