#include <gtest/gtest.h>

#include "s21_stack.h"

TEST(StackTest, DefaultConstructor) {
  s21::stack<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0U);
}

TEST(StackTest, InitListConstructor) {
  s21::stack<int> s = {1, 2, 3};
  EXPECT_EQ(s.size(), 3U);
  EXPECT_EQ(s.top(), 3);
}

TEST(StackTest, CopyConstructor) {
  s21::stack<int> s1 = {1, 2, 3};
  s21::stack<int> s2(s1);
  EXPECT_EQ(s2.size(), 3U);
  EXPECT_EQ(s2.top(), 3);
  s1.pop();
  EXPECT_EQ(s1.top(), 2);
  EXPECT_EQ(s2.top(), 3); 
}

TEST(StackTest, MoveConstructor) {
  s21::stack<int> s1 = {1, 2, 3};
  s21::stack<int> s2(std::move(s1));
  EXPECT_EQ(s2.size(), 3U);
  EXPECT_EQ(s2.top(), 3);
  EXPECT_TRUE(s1.empty());
}

TEST(StackTest, MoveAssignment) {
  s21::stack<int> s1 = {1, 2};
  s21::stack<int> s2 = {3, 4, 5};
  s2 = std::move(s1);
  EXPECT_EQ(s2.size(), 2U);
  EXPECT_EQ(s2.top(), 2);
  EXPECT_TRUE(s1.empty());
}

TEST(StackTest, PushPopTopExceptions) {
  s21::stack<int> s;
  EXPECT_THROW(s.top(), std::out_of_range);
  EXPECT_THROW(s.pop(), std::out_of_range);

  s.push(10);
  s.push(20);
  EXPECT_EQ(s.top(), 20);
  EXPECT_EQ(s.size(), 2U);

  s.pop();
  EXPECT_EQ(s.top(), 10);
  EXPECT_EQ(s.size(), 1U);
}

TEST(StackTest, Swap) {
  s21::stack<int> s1 = {1, 2};
  s21::stack<int> s2 = {3, 4, 5};
  s1.swap(s2);
  EXPECT_EQ(s1.size(), 3U);
  EXPECT_EQ(s1.top(), 5);
  EXPECT_EQ(s2.size(), 2U);
  EXPECT_EQ(s2.top(), 2);
}

TEST(StackTest, InsertManyBackEmpty) {
  s21::stack<int> s;
  s.insert_many_back(1, 2, 3);
  EXPECT_EQ(s.size(), 3U);
  EXPECT_EQ(s.top(), 3);
  s.pop();
  EXPECT_EQ(s.top(), 2);
  s.pop();
  EXPECT_EQ(s.top(), 1);
}

TEST(StackTest, InsertManyBackSingle) {
  s21::stack<int> s;
  s.insert_many_back(42);
  EXPECT_EQ(s.size(), 1U);
  EXPECT_EQ(s.top(), 42);
}

TEST(StackTest, InsertManyBackonNonEmpty) {
  s21::stack<int> s;
  s.push(10);
  s.insert_many_back(20, 30);
  EXPECT_EQ(s.size(), 3U);
  EXPECT_EQ(s.top(), 30);
  s.pop();
  EXPECT_EQ(s.top(), 20);
  s.pop();
  EXPECT_EQ(s.top(), 10);
}

TEST(StackTest, InsertManyBackWithLvalues) {
  int a = 5, b = 6, c = 7;
  s21::stack<int> s;
  s.insert_many_back(a, b, c);
  EXPECT_EQ(s.size(), 3U);
  EXPECT_EQ(s.top(), 7);
}

TEST(StackTest, InsertManyBackNoArgs) {
  s21::stack<int> s;
  s.insert_many_back(); 
  EXPECT_TRUE(s.empty());
  s.push(1);
  s.insert_many_back();
  EXPECT_EQ(s.size(), 1U);
  EXPECT_EQ(s.top(), 1);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
