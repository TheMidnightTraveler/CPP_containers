#include <gtest/gtest.h>

#include <queue>

#include "s21_queue.h"

TEST(QueueTest, DefaultConstructor) {
  s21::queue<int> q;
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0U);
}

TEST(QueueTest, InitializerListConstructor) {
  s21::queue<int> q{1, 2, 3};
  EXPECT_FALSE(q.empty());
  EXPECT_EQ(q.size(), 3U);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);
}

TEST(QueueTest, CopyConstructor) {
  s21::queue<int> q1{1, 2, 3};
  s21::queue<int> q2(q1);
  EXPECT_EQ(q2.size(), 3U);
  EXPECT_EQ(q2.front(), 1);
  EXPECT_EQ(q2.back(), 3);
}

TEST(QueueTest, MoveConstructor) {
  s21::queue<int> q1{1, 2, 3};
  s21::queue<int> q2(std::move(q1));
  EXPECT_EQ(q2.size(), 3U);
  EXPECT_EQ(q2.front(), 1);
  EXPECT_EQ(q1.size(), 0U);
  EXPECT_TRUE(q1.empty());
}

TEST(QueueTest, MoveAssignment) {
  s21::queue<int> q1{1, 2, 3};
  s21::queue<int> q2;
  q2 = std::move(q1);
  EXPECT_EQ(q2.size(), 3U);
  EXPECT_EQ(q2.front(), 1);
  EXPECT_TRUE(q1.empty());
}

TEST(QueueTest, PushAndPop) {
  s21::queue<int> q;
  q.push(10);
  q.push(20);
  EXPECT_EQ(q.size(), 2U);
  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 20);

  q.pop();
  EXPECT_EQ(q.size(), 1U);
  EXPECT_EQ(q.front(), 20);
}

TEST(QueueTest, Swap) {
  s21::queue<int> q1{1, 2};
  s21::queue<int> q2{3, 4, 5};
  q1.swap(q2);
  EXPECT_EQ(q1.size(), 3U);
  EXPECT_EQ(q1.front(), 3);
  EXPECT_EQ(q2.size(), 2U);
  EXPECT_EQ(q2.front(), 1);
}

TEST(QueueTest, ExceptionHandling) {
  s21::queue<int> q;
  EXPECT_THROW(q.front(), std::out_of_range);
  EXPECT_THROW(q.back(), std::out_of_range);
  EXPECT_THROW(q.pop(), std::out_of_range);
}

TEST(queue, general) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> std_q;

  EXPECT_TRUE(s21_q.empty());

  s21_q.push("first");
  s21_q.push("second");
  std_q.push("first");
  std_q.push("second");

  EXPECT_EQ(s21_q.size(), 2U);
  EXPECT_EQ(s21_q.front(), "first");
  EXPECT_EQ(s21_q.back(), "second");

  s21_q.pop();
  std_q.pop();
  EXPECT_EQ(s21_q.front(), "second");

  s21::queue<std::string> s21_q_copy(s21_q);
  std::queue<std::string> std_q_copy(std_q);
  EXPECT_EQ(s21_q_copy.front(), std_q_copy.front());
}

TEST(QueueTest, InsertManyBackEmptyQueue) {
  s21::queue<int> q;
  q.insert_many_back(1, 2, 3, 4);

  EXPECT_EQ(q.size(), 4U);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 4);
}

TEST(QueueTest, InsertManyBackPopulatedQueue) {
  s21::queue<int> q = {10, 20};
  q.insert_many_back(30, 40, 50);

  EXPECT_EQ(q.size(), 5U);
  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 50);

  EXPECT_EQ(q.front(), 10);
  q.pop();
  EXPECT_EQ(q.front(), 20);
  q.pop();
  EXPECT_EQ(q.front(), 30);
  q.pop();
  EXPECT_EQ(q.front(), 40);
  q.pop();
  EXPECT_EQ(q.front(), 50);
  q.pop();
  EXPECT_TRUE(q.empty());
}

TEST(QueueTest, InsertManyBackDifferentTypes) {
  s21::queue<std::string> q;
  q.insert_many_back("erpoepor", "erfjker", "343fkjsnf");

  EXPECT_EQ(q.size(), 3U);
  EXPECT_EQ(q.front(), "erpoepor");
  EXPECT_EQ(q.back(), "343fkjsnf");
}

TEST(QueueTest, InsertManyBackZeroArgs) {
  s21::queue<int> q = {1};

  q.insert_many_back();

  EXPECT_EQ(q.size(), 1U);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 1);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
