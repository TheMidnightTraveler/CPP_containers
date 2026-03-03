#include <gtest/gtest.h>

#include "s21_list.h"

namespace {

void ExpectListEq(const s21::list<int>& lst,
                  std::initializer_list<int> expected) {
  auto it_list = lst.begin();
  auto it_exp = expected.begin();
  while (it_list != lst.end() && it_exp != expected.end()) {
    EXPECT_EQ(*it_list, *it_exp);
    ++it_list;
    ++it_exp;
  }
  EXPECT_TRUE(it_list == lst.end());
  EXPECT_TRUE(it_exp == expected.end());
}

}  // namespace

TEST(ListCtor, Default) {
  // Тест на конструктор по умолчанию: ожидается пустой список и size = 0.
  s21::list<int> l;
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0U);
}

TEST(ListCtor, Sized) {
  // Тест на конструктор с размером: вход n=4, ожидается 4 элемента со значением 0.
  s21::list<int> l(4);
  EXPECT_EQ(l.size(), 4U);
  ExpectListEq(l, {0, 0, 0, 0});
}

TEST(ListCtor, InitializerList) {
  // Тест на initializer_list конструктор: вход {1,2,3}, ожидается тот же порядок и size = 3.
  s21::list<int> l{1, 2, 3};
  EXPECT_EQ(l.size(), 3U);
  ExpectListEq(l, {1, 2, 3});
}

TEST(ListCtor, Copy) {
  // Тест на copy-конструктор: копия не должна зависеть от последующих изменений оригинала.
  s21::list<int> a{1, 2, 3};
  s21::list<int> b(a);
  a.push_back(4);
  ExpectListEq(b, {1, 2, 3});
  ExpectListEq(a, {1, 2, 3, 4});
}

TEST(ListCtor, Move) {
  // Тест на move-конструктор: данные переходят в новый список, исходный становится пустым.
  s21::list<int> a{5, 6, 7};
  s21::list<int> b(std::move(a));
  ExpectListEq(b, {5, 6, 7});
  EXPECT_TRUE(a.empty());
}

TEST(ListAccess, FrontBackAndThrows) {
  // Тест на front/back и исключения: для пустого списка ожидается out_of_range.
  s21::list<int> l{9, 8, 7};
  EXPECT_EQ(l.front(), 9);
  EXPECT_EQ(l.back(), 7);

  s21::list<int> e;
  EXPECT_THROW(e.front(), std::out_of_range);
  EXPECT_THROW(e.back(), std::out_of_range);
}

TEST(ListModifiers, PushPopBack) {
  // Тест на push_back/pop_back: проверяется порядок, очистка и исключение на пустом списке.
  s21::list<int> l;
  l.push_back(1);
  l.push_back(2);
  l.push_back(3);
  ExpectListEq(l, {1, 2, 3});

  l.pop_back();
  ExpectListEq(l, {1, 2});
  l.pop_back();
  l.pop_back();
  EXPECT_TRUE(l.empty());
  EXPECT_THROW(l.pop_back(), std::out_of_range);
}

TEST(ListModifiers, PushPopFront) {
  // Тест на push_front/pop_front: проверяется порядок, очистка и исключение на пустом списке.
  s21::list<int> l;
  l.push_front(2);
  l.push_front(1);
  l.push_front(0);
  ExpectListEq(l, {0, 1, 2});

  l.pop_front();
  ExpectListEq(l, {1, 2});
  l.pop_front();
  l.pop_front();
  EXPECT_TRUE(l.empty());
  EXPECT_THROW(l.pop_front(), std::out_of_range);
}

TEST(ListModifiers, InsertBeginMiddleEnd) {
  // Тест на insert в начало/середину/конец: ожидаемый итог {0,1,2,3,4}.
  s21::list<int> l{1, 3};
  auto it = l.begin();
  l.insert(it, 0);

  it = l.begin();
  ++it;
  ++it;
  l.insert(it, 2);

  l.insert(l.end(), 4);
  ExpectListEq(l, {0, 1, 2, 3, 4});
}

TEST(ListModifiers, EraseCasesAndThrows) {
  // Тест на erase для начала/середины/конца и на исключения при некорректном удалении.
  s21::list<int> l{1, 2, 3, 4};

  auto it = l.begin();
  l.erase(it);  // erase first

  it = l.begin();
  ++it;
  l.erase(it);  // erase middle

  it = l.begin();
  ++it;
  l.erase(it);  // erase last

  ExpectListEq(l, {2});

  EXPECT_THROW(l.erase(l.end()), std::logic_error);

  s21::list<int> e;
  EXPECT_THROW(e.erase(e.begin()), std::out_of_range);
}

TEST(ListModifiers, Clear) {
  // Тест на clear: после очистки список пустой, size = 0.
  s21::list<int> l{1, 2, 3};
  l.clear();
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0U);
}

TEST(ListModifiers, Swap) {
  // Тест на swap: ожидается полный обмен содержимого двух списков.
  s21::list<int> a{1, 2};
  s21::list<int> b{8, 9, 10};
  a.swap(b);
  ExpectListEq(a, {8, 9, 10});
  ExpectListEq(b, {1, 2});
}

TEST(ListAlgorithms, MergeSorted) {
  // Тест на merge отсортированных списков: ожидается объединённый отсортированный список и пустой второй.
  s21::list<int> a{1, 3, 5};
  s21::list<int> b{2, 4, 6};
  a.merge(b);
  ExpectListEq(a, {1, 2, 3, 4, 5, 6});
  EXPECT_TRUE(b.empty());
}

TEST(ListAlgorithms, SpliceWhole) {
  // Тест на splice всего списка: элементы второго вставляются в позицию первого, второй становится пустым.
  s21::list<int> a{1, 4};
  s21::list<int> b{2, 3};

  const s21::list<int>& ca = a;
  auto pos = ca.begin();
  ++pos;
  a.splice(pos, b);

  ExpectListEq(a, {1, 2, 3, 4});
  EXPECT_TRUE(b.empty());
}

TEST(ListAlgorithms, SpliceRange) {
  // Тест на splice диапазона [first,last): перенос {2,3} в другой список с сохранением порядка.
  s21::list<int> dst{100};
  s21::list<int> src{1, 2, 3, 4, 5};

  const s21::list<int>& cdst = dst;
  const s21::list<int>& csrc = src;
  auto first = csrc.begin();
  ++first;               // 2
  auto last = first;
  ++last;
  ++last;                // points to 4, range is [2, 4) => 2,3

  dst.splice(cdst.begin(), src, first, last);

  ExpectListEq(dst, {2, 3, 100});
  ExpectListEq(src, {1, 4, 5});
}

TEST(ListAlgorithms, ReverseEdgeCases) {
  // Тест на reverse: пустой/одноэлементный/обычный случаи.
  s21::list<int> e;
  e.reverse();
  EXPECT_TRUE(e.empty());

  s21::list<int> one{7};
  one.reverse();
  ExpectListEq(one, {7});

  s21::list<int> many{1, 2, 3, 4};
  many.reverse();
  ExpectListEq(many, {4, 3, 2, 1});
}

TEST(ListAlgorithms, UniqueAdjacentOnly) {
  // Тест на unique: удаляются только соседние дубликаты, несоседние сохраняются.
  s21::list<int> l{1, 1, 2, 2, 2, 3, 1, 1};
  l.unique();
  ExpectListEq(l, {1, 2, 3, 1});
}

TEST(ListAlgorithms, SortBasic) {
  // Тест на сортировку смешанного списка: ожидается неубывающий порядок.
  s21::list<int> l{4, 1, 3, 2, 3, 0};
  l.sort();
  ExpectListEq(l, {0, 1, 2, 3, 3, 4});
}

TEST(ListAlgorithms, SortAlreadyAndReverseOrdered) {
  // Тест на сортировку уже отсортированного и обратного списка.
  s21::list<int> a{1, 2, 3, 4};
  a.sort();
  ExpectListEq(a, {1, 2, 3, 4});

  s21::list<int> b{4, 3, 2, 1};
  b.sort();
  ExpectListEq(b, {1, 2, 3, 4});
}

TEST(ListIterators, IteratorOps) {
  // Тест на iterator операции ++/-- и post-increment.
  s21::list<int> l{10, 20, 30};
  auto it = l.begin();
  EXPECT_EQ(*it, 10);

  ++it;
  EXPECT_EQ(*it, 20);

  auto it_post = it++;
  EXPECT_EQ(*it_post, 20);
  EXPECT_EQ(*it, 30);

  --it;
  EXPECT_EQ(*it, 20);
}

TEST(ListIterators, ConstIteratorOps) {
  // Тест на const_iterator: чтение значений и переход к следующему элементу.
  s21::list<int> l{11, 22, 33};
  const s21::list<int>& cl = l;
  auto it = cl.begin();
  EXPECT_EQ(*it, 11);
  ++it;
  EXPECT_EQ(*it, 22);
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
