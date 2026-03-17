#include <gtest/gtest.h>

#include <utility>

#include "s21_vector.h"

namespace {

void ExpectVectorEq(s21::vector<int> &v, std::initializer_list<int> expected) {
  auto it_v = v.begin();
  auto it_e = expected.begin();
  while (it_v != v.end() && it_e != expected.end()) {
    EXPECT_EQ(*it_v, *it_e);
    ++it_v;
    ++it_e;
  }
  EXPECT_TRUE(it_v == v.end());
  EXPECT_TRUE(it_e == expected.end());
}

}  // namespace

// Тест на конструктор по умолчанию: ожидается пустой вектор, size = 0, capacity
// = 0 и data = nullptr.
TEST(VectorCtor, Default) {
  s21::vector<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0U);
  EXPECT_EQ(v.capacity(), 0U);
  EXPECT_EQ(v.data(), nullptr);
}

// Тест на конструктор с размером: создаётся вектор заданной длины, элементы
// инициализируются значением по умолчанию.
TEST(VectorCtor, Sized) {
  s21::vector<int> v(4);
  EXPECT_EQ(v.size(), 4U);
  EXPECT_EQ(v.capacity(), 4U);
  ExpectVectorEq(v, {0, 0, 0, 0});
}

// Крайний случай size-конструктора: при n=0 вектор должен быть пустым.
TEST(VectorCtor, SizedZero) {
  s21::vector<int> v(0);
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0U);
  EXPECT_EQ(v.capacity(), 0U);
}

// Тест на initializer_list конструктор: проверяется порядок элементов, size и
// достаточная capacity.
TEST(VectorCtor, InitializerList) {
  s21::vector<int> v{1, 2, 3, 4};
  EXPECT_EQ(v.size(), 4U);
  EXPECT_GE(v.capacity(), 4U);
  ExpectVectorEq(v, {1, 2, 3, 4});
}

// Тест на copy-конструктор: копия не должна зависеть от последующих изменений
// оригинала.
TEST(VectorCtor, Copy) {
  s21::vector<int> a{5, 6, 7};
  s21::vector<int> b(a);
  a[0] = 100;
  ExpectVectorEq(b, {5, 6, 7});
  ExpectVectorEq(a, {100, 6, 7});
}

// Тест на move-конструктор: данные переходят в новый вектор, исходный
// становится пустым.
TEST(VectorCtor, Move) {
  s21::vector<int> a{8, 9};
  s21::vector<int> b(std::move(a));
  ExpectVectorEq(b, {8, 9});
  EXPECT_TRUE(a.empty());
  EXPECT_EQ(a.size(), 0U);
}

// Тест на move-оператор=: содержимое переносится в целевой вектор.
TEST(VectorAssign, MoveAssignmentBasic) {
  s21::vector<int> src{1, 2, 3};
  s21::vector<int> dst{9, 9};
  dst = std::move(src);
  ExpectVectorEq(dst, {1, 2, 3});
  EXPECT_TRUE(src.empty());
}

// Крайний случай move-оператора=: присваивание из пустого источника очищает
// целевой вектор.
TEST(VectorAssign, MoveAssignmentFromEmpty) {
  s21::vector<int> src;
  s21::vector<int> dst{4, 5};
  dst = std::move(src);
  EXPECT_TRUE(dst.empty());
  EXPECT_TRUE(src.empty());
}

// Тест на доступ к элементам через at и operator[]: чтение и запись по индексу.
TEST(VectorAccess, AtAndOperatorIndex) {
  s21::vector<int> v{10, 20, 30};
  EXPECT_EQ(v.at(0), 10);
  EXPECT_EQ(v.at(2), 30);
  EXPECT_EQ(v[1], 20);
  v[1] = 99;
  EXPECT_EQ(v[1], 99);
}

// Тест на исключения at: при выходе за границы ожидается std::out_of_range.
TEST(VectorAccess, AtThrows) {
  s21::vector<int> v{1, 2};
  EXPECT_THROW(v.at(2), std::out_of_range);
  EXPECT_THROW(v.at(100), std::out_of_range);
}

// Тест на front/back для непустого вектора: возвращаются первый и последний
// элементы.
TEST(VectorAccess, FrontBack) {
  s21::vector<int> v{7, 8, 9};
  EXPECT_EQ(v.front(), 7);
  EXPECT_EQ(v.back(), 9);
}

// Крайний случай front/back: для пустого вектора ожидается std::out_of_range.
TEST(VectorAccess, FrontBackThrowOnEmpty) {
  s21::vector<int> v;
  EXPECT_THROW(v.front(), std::out_of_range);
  EXPECT_THROW(v.back(), std::out_of_range);
}

// Тест на data(): указатель должен быть валиден и вести к внутреннему массиву.
TEST(VectorAccess, DataPointer) {
  s21::vector<int> v{1, 2, 3};
  int *p = v.data();
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(p[0], 1);
  EXPECT_EQ(p[2], 3);
}

// Тест begin/end для пустого вектора: begin() должен быть равен end().
TEST(VectorIterators, BeginEndOnEmpty) {
  s21::vector<int> v;
  EXPECT_TRUE(v.begin() == v.end());
}

// Тест прямого обхода итераторами: проверяется корректный проход по всем
// элементам.
TEST(VectorIterators, IterateForward) {
  s21::vector<int> v{1, 2, 3};
  int sum = 0;
  for (auto it = v.begin(); it != v.end(); ++it) sum += *it;
  EXPECT_EQ(sum, 6);
}

// Тест iterator операций ++/-- и постинкремента.
TEST(VectorIterators, IteratorOps) {
  s21::vector<int> v{10, 20, 30};
  auto it = v.begin();
  EXPECT_EQ(*it, 10);
  ++it;
  EXPECT_EQ(*it, 20);
  auto old = it++;
  EXPECT_EQ(*old, 20);
  EXPECT_EQ(*it, 30);
  --it;
  EXPECT_EQ(*it, 20);
}

// Тест const_iterator операций чтения, ++ и постинкремента.
TEST(VectorIterators, ConstIteratorOps) {
  s21::vector<int> v{3, 4, 5};
  const s21::vector<int> &cv = v;
  auto it = cv.begin();
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  auto old = it++;
  EXPECT_EQ(*old, 4);
  EXPECT_EQ(*it, 5);
}

// Тест capacity-блока для пустого вектора: empty/size/capacity.
TEST(VectorCapacity, EmptySizeCapacity) {
  s21::vector<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0U);
  EXPECT_EQ(v.capacity(), 0U);
}

// Тест max_size: значение должно быть положительным и стабильным между
// вызовами.
TEST(VectorCapacity, MaxSizePositiveStable) {
  s21::vector<int> v;
  auto m1 = v.max_size();
  auto m2 = v.max_size();
  EXPECT_GT(m1, 0U);
  EXPECT_EQ(m1, m2);
}

// Тест reserve с увеличением: capacity растёт, существующие данные сохраняются.
TEST(VectorCapacity, ReserveGrow) {
  s21::vector<int> v{1, 2, 3};
  auto old_cap = v.capacity();
  v.reserve(old_cap + 10);
  EXPECT_GE(v.capacity(), old_cap + 10);
  ExpectVectorEq(v, {1, 2, 3});
}

// Тест reserve без роста: при меньшем аргументе capacity не должна уменьшаться.
TEST(VectorCapacity, ReserveNoShrink) {
  s21::vector<int> v{1, 2, 3};
  auto old_cap = v.capacity();
  v.reserve(1);
  EXPECT_EQ(v.capacity(), old_cap);
  ExpectVectorEq(v, {1, 2, 3});
}

// Крайний случай reserve: при размере больше max_size ожидается
// std::length_error.
TEST(VectorCapacity, ReserveThrowsOnTooBig) {
  s21::vector<int> v;
  EXPECT_THROW(v.reserve(v.max_size() + 1), std::length_error);
}

// Тест shrink_to_fit: capacity уменьшается до size без потери данных.
TEST(VectorCapacity, ShrinkToFitBasic) {
  s21::vector<int> v{1, 2, 3};
  v.reserve(20);
  ASSERT_GT(v.capacity(), v.size());
  v.shrink_to_fit();
  EXPECT_EQ(v.capacity(), v.size());
  ExpectVectorEq(v, {1, 2, 3});
}

// Крайний случай shrink_to_fit для пустого вектора после reserve: capacity
// должна стать 0.
TEST(VectorCapacity, ShrinkToFitEmpty) {
  s21::vector<int> v;
  v.reserve(15);
  ASSERT_GT(v.capacity(), 0U);
  v.shrink_to_fit();
  EXPECT_EQ(v.capacity(), 0U);
  EXPECT_TRUE(v.empty());
}

// Тест clear: после очистки вектор пуст, size/capacity сброшены, data =
// nullptr.
TEST(VectorModifiers, Clear) {
  s21::vector<int> v{1, 2, 3};
  v.clear();
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0U);
  EXPECT_EQ(v.capacity(), 0U);
  EXPECT_EQ(v.data(), nullptr);
}

// Тест push_back одного элемента: проверяются size, capacity и значение back().
TEST(VectorModifiers, PushBackSingle) {
  s21::vector<int> v;
  v.push_back(42);
  EXPECT_EQ(v.size(), 1U);
  EXPECT_GE(v.capacity(), 1U);
  EXPECT_EQ(v.back(), 42);
}

// Тест push_back нескольких элементов: проверяется порядок и итоговый размер.
TEST(VectorModifiers, PushBackMultiple) {
  s21::vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);
  v.push_back(4);
  v.push_back(5);
  ExpectVectorEq(v, {1, 2, 3, 4, 5});
  EXPECT_EQ(v.size(), 5U);
}

// Тест pop_back для непустого вектора: удаляется последний элемент, size
// уменьшается.
TEST(VectorModifiers, PopBackBasic) {
  s21::vector<int> v{1, 2, 3};
  v.pop_back();
  ExpectVectorEq(v, {1, 2});
  EXPECT_EQ(v.size(), 2U);
}

// Крайний случай pop_back: удаление единственного элемента делает вектор
// пустым.
TEST(VectorModifiers, PopBackToEmpty) {
  s21::vector<int> v{9};
  v.pop_back();
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0U);
}

// Тест pop_back на пустом векторе: ожидается std::out_of_range.
TEST(VectorModifiers, PopBackThrowsOnEmpty) {
  s21::vector<int> v;
  EXPECT_THROW(v.pop_back(), std::out_of_range);
}

// Тест insert в начало: элемент вставляется перед begin().
TEST(VectorModifiers, InsertAtBegin) {
  s21::vector<int> v{2, 3};
  auto it = v.insert(v.begin(), 1);
  EXPECT_EQ(*it, 1);
  ExpectVectorEq(v, {1, 2, 3});
}

// Тест insert в середину: проверяется корректный сдвиг хвоста и порядок.
TEST(VectorModifiers, InsertAtMiddle) {
  s21::vector<int> v{1, 3, 4};
  auto pos = v.begin();
  ++pos;
  auto it = v.insert(pos, 2);
  EXPECT_EQ(*it, 2);
  ExpectVectorEq(v, {1, 2, 3, 4});
}

// Тест insert в конец через end(): эквивалент вставки в хвост.
TEST(VectorModifiers, InsertAtEnd) {
  s21::vector<int> v{1, 2};
  auto it = v.insert(v.end(), 3);
  EXPECT_EQ(*it, 3);
  ExpectVectorEq(v, {1, 2, 3});
}

// Крайний случай insert в пустой вектор через end().
TEST(VectorModifiers, InsertIntoEmptyByEnd) {
  s21::vector<int> v;
  auto it = v.insert(v.end(), 99);
  EXPECT_EQ(*it, 99);
  ExpectVectorEq(v, {99});
}

// Тест insert с невалидным итератором: ожидается std::out_of_range.
TEST(VectorModifiers, InsertInvalidIteratorThrows) {
  s21::vector<int> v{1, 2};
  s21::vector<int>::iterator bad;
  EXPECT_THROW(v.insert(bad, 3), std::out_of_range);
}

// Тест erase первого элемента: оставшиеся элементы сдвигаются влево.
TEST(VectorModifiers, EraseBegin) {
  s21::vector<int> v{1, 2, 3};
  v.erase(v.begin());
  ExpectVectorEq(v, {2, 3});
}

// Тест erase элемента из середины: проверяется корректный сдвиг и порядок.
TEST(VectorModifiers, EraseMiddle) {
  s21::vector<int> v{1, 2, 3, 4};
  auto pos = v.begin();
  ++pos;
  ++pos;
  v.erase(pos);
  ExpectVectorEq(v, {1, 2, 4});
}

// Тест erase последнего элемента: размер уменьшается, предыдущие элементы
// сохраняются.
TEST(VectorModifiers, EraseLast) {
  s21::vector<int> v{5, 6, 7};
  auto pos = v.begin();
  ++pos;
  ++pos;
  v.erase(pos);
  ExpectVectorEq(v, {5, 6});
}

// Крайний случай erase: удаление единственного элемента делает вектор пустым.
TEST(VectorModifiers, EraseSingleElement) {
  s21::vector<int> v{11};
  v.erase(v.begin());
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0U);
}

// Тест erase с невалидным итератором (включая end()): ожидается
// std::out_of_range.
TEST(VectorModifiers, EraseInvalidIteratorThrows) {
  s21::vector<int> v{1, 2, 3};
  EXPECT_THROW(v.erase(v.end()), std::out_of_range);

  s21::vector<int>::iterator bad;
  EXPECT_THROW(v.erase(bad), std::out_of_range);
}

// Тест insert_many в начало: порядок вставляемых элементов должен сохраняться.
TEST(VectorModifiers, InsertManyAtBegin) {
  s21::vector<int> v{10, 20};
  auto it = v.insert_many(v.begin(), 1, 2, 3);
  EXPECT_EQ(*it, 1);
  ExpectVectorEq(v, {1, 2, 3, 10, 20});
}

// Тест insert_many в середину вектора.
TEST(VectorModifiers, InsertManyAtMiddle) {
  s21::vector<int> v{1, 4};
  auto pos = v.begin();
  ++pos;
  auto it = v.insert_many(pos, 2, 3);
  EXPECT_EQ(*it, 2);
  ExpectVectorEq(v, {1, 2, 3, 4});
}

// Тест insert_many в конец через end().
TEST(VectorModifiers, InsertManyAtEnd) {
  s21::vector<int> v{1, 2};
  auto it = v.insert_many(v.end(), 3, 4, 5);
  EXPECT_EQ(*it, 3);
  ExpectVectorEq(v, {1, 2, 3, 4, 5});
}

// Крайний случай insert_many: пустой набор аргументов не меняет контейнер.
TEST(VectorModifiers, InsertManyNoArgs) {
  s21::vector<int> v{7, 8};
  auto pos = v.begin();
  ++pos;
  auto it = v.insert_many(pos);
  EXPECT_EQ(*it, 8);
  ExpectVectorEq(v, {7, 8});
}

// Крайний случай insert_many: вставка в пустой вектор через end().
TEST(VectorModifiers, InsertManyIntoEmpty) {
  s21::vector<int> v;
  auto it = v.insert_many(v.end(), 11, 12);
  EXPECT_EQ(*it, 11);
  ExpectVectorEq(v, {11, 12});
}

// Тест insert_many_back: элементы добавляются в хвост в исходном порядке.
TEST(VectorModifiers, InsertManyBackBasic) {
  s21::vector<int> v{1};
  v.insert_many_back(2, 3, 4);
  ExpectVectorEq(v, {1, 2, 3, 4});
}

// Крайний случай insert_many_back: вставка в пустой вектор.
TEST(VectorModifiers, InsertManyBackIntoEmpty) {
  s21::vector<int> v;
  v.insert_many_back(5, 6);
  ExpectVectorEq(v, {5, 6});
}

// Тест insert_many_back с одним аргументом.
TEST(VectorModifiers, InsertManyBackSingleArg) {
  s21::vector<int> v{1, 2};
  v.insert_many_back(3);
  ExpectVectorEq(v, {1, 2, 3});
}

// Крайний случай insert_many_back: пустой набор аргументов.
TEST(VectorModifiers, InsertManyBackNoArgs) {
  s21::vector<int> v{1, 2};
  v.insert_many_back();
  ExpectVectorEq(v, {1, 2});
}

// Тест insert_many_back после clear().
TEST(VectorModifiers, InsertManyBackAfterClear) {
  s21::vector<int> v{1, 2, 3};
  v.clear();
  v.insert_many_back(9, 10);
  ExpectVectorEq(v, {9, 10});
}

// Тест swap двух непустых векторов: содержимое и метаданные меняются местами.
TEST(VectorModifiers, SwapBasic) {
  s21::vector<int> a{1, 2};
  s21::vector<int> b{7, 8, 9};
  a.swap(b);
  ExpectVectorEq(a, {7, 8, 9});
  ExpectVectorEq(b, {1, 2});
}

// Крайний случай swap непустого и пустого векторов.
TEST(VectorModifiers, SwapWithEmpty) {
  s21::vector<int> a{1, 2, 3};
  s21::vector<int> b;
  a.swap(b);
  EXPECT_TRUE(a.empty());
  ExpectVectorEq(b, {1, 2, 3});
}

// Крайний случай swap двух пустых векторов: состояние должно остаться
// корректным.
TEST(VectorModifiers, SwapEmptyWithEmpty) {
  s21::vector<int> a;
  s21::vector<int> b;
  a.swap(b);
  EXPECT_TRUE(a.empty());
  EXPECT_TRUE(b.empty());
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
