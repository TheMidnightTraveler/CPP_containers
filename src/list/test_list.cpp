#include <gtest/gtest.h>

#include <utility>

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
  // Тест на конструктор с размером: вход n=4, ожидается 4 элемента со значением
  // 0.
  s21::list<int> l(4);
  EXPECT_EQ(l.size(), 4U);
  ExpectListEq(l, {0, 0, 0, 0});
}

TEST(ListCtor, SizedZero) {
  // Крайний случай для size-конструктора: n=0, ожидается пустой список.
  s21::list<int> l(0);
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0U);
}

TEST(ListCtor, InitializerList) {
  // Тест на initializer_list конструктор: вход {1,2,3}, ожидается тот же
  // порядок и size = 3.
  s21::list<int> l{1, 2, 3};
  EXPECT_EQ(l.size(), 3U);
  ExpectListEq(l, {1, 2, 3});
}

TEST(ListCtor, Copy) {
  // Тест на copy-конструктор: копия не должна зависеть от последующих изменений
  // оригинала.
  s21::list<int> a{1, 2, 3};
  s21::list<int> b(a);
  a.push_back(4);
  ExpectListEq(b, {1, 2, 3});
  ExpectListEq(a, {1, 2, 3, 4});
}

TEST(ListCtor, CopyEmpty) {
  // Крайний случай copy-конструктора: копирование пустого списка.
  s21::list<int> a;
  s21::list<int> b(a);
  EXPECT_TRUE(b.empty());
  EXPECT_EQ(b.size(), 0U);
}

TEST(ListCtor, Move) {
  // Тест на move-конструктор: данные переходят в новый список, исходный
  // становится пустым.
  s21::list<int> a{5, 6, 7};
  s21::list<int> b(std::move(a));
  ExpectListEq(b, {5, 6, 7});
  EXPECT_TRUE(a.empty());
}

TEST(ListCtor, MoveEmpty) {
  // Крайний случай move-конструктора: перемещение пустого списка.
  s21::list<int> a;
  s21::list<int> b(std::move(a));
  EXPECT_TRUE(a.empty());
  EXPECT_TRUE(b.empty());
}

TEST(ListAssign, MoveAssignmentBasic) {
  // Тест на move-оператор=: содержимое переносится, целевой список получает
  // элементы.
  s21::list<int> src{1, 2, 3};
  s21::list<int> dst{9, 9};
  dst = std::move(src);
  ExpectListEq(dst, {1, 2, 3});
  EXPECT_TRUE(src.empty());
}

TEST(ListAssign, MoveAssignmentToEmpty) {
  // Крайний случай move-оператора=: присваивание в пустой список.
  s21::list<int> src{7, 8};
  s21::list<int> dst;
  dst = std::move(src);
  ExpectListEq(dst, {7, 8});
  EXPECT_TRUE(src.empty());
}

TEST(ListAssign, MoveAssignmentFromEmptySource) {
  // Крайний случай move-оператора=: присваивание из пустого источника очищает
  // целевой список.
  s21::list<int> src;
  s21::list<int> dst{4, 5, 6};
  dst = std::move(src);
  EXPECT_TRUE(dst.empty());
  EXPECT_TRUE(src.empty());
}

TEST(ListIterators, BeginEndOnEmptyAndNonEmpty) {
  // Тест begin/end: в пустом списке begin==end, в непустом begin указывает на
  // первый элемент.
  s21::list<int> e;
  EXPECT_TRUE(e.begin() == e.end());

  s21::list<int> l{42, 43};
  EXPECT_TRUE(l.begin() != l.end());
  EXPECT_EQ(*l.begin(), 42);
}

TEST(ListIterators, ConstBeginEndOnEmptyAndNonEmpty) {
  // Тест const begin/end: проверка корректности для пустого и непустого
  // списков.
  const s21::list<int> e;
  EXPECT_TRUE(e.begin() == e.end());

  const s21::list<int> l{10, 20};
  EXPECT_TRUE(l.begin() != l.end());
  EXPECT_EQ(*l.begin(), 10);
}

TEST(ListCapacity, EmptyAndSizeTransitions) {
  // Тест empty/size на переходах состояний списка.
  s21::list<int> l;
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0U);

  l.push_back(1);
  EXPECT_FALSE(l.empty());
  EXPECT_EQ(l.size(), 1U);

  l.pop_back();
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0U);
}

TEST(ListCapacity, MaxSizeIsPositiveAndStable) {
  // Тест max_size: значение должно быть положительным и не меняться между
  // вызовами.
  s21::list<int> l;
  auto m1 = l.max_size();
  auto m2 = l.max_size();
  EXPECT_GT(m1, 0U);
  EXPECT_EQ(m1, m2);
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
  // Тест на push_back/pop_back: проверяется порядок, очистка и исключение на
  // пустом списке.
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
  // Тест на push_front/pop_front: проверяется порядок, очистка и исключение на
  // пустом списке.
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

TEST(ListModifiers, InsertIntoEmpty) {
  // Крайний случай insert: вставка в пустой список через end().
  s21::list<int> l;
  auto it = l.insert(l.end(), 99);
  EXPECT_EQ(*it, 99);
  ExpectListEq(l, {99});
}

TEST(ListModifiers, InsertBeforeBegin) {
  // Крайний случай insert: вставка перед begin() должна менять head.
  s21::list<int> l{2, 3};
  l.insert(l.begin(), 1);
  ExpectListEq(l, {1, 2, 3});
  EXPECT_EQ(l.front(), 1);
}

TEST(ListModifiers, EraseCasesAndThrows) {
  // Тест на erase для начала/середины/конца и на исключения при некорректном
  // удалении.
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

TEST(ListModifiers, EraseSingleElement) {
  // Крайний случай erase: удаление единственного элемента должно делать список
  // пустым.
  s21::list<int> l{7};
  l.erase(l.begin());
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0U);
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

TEST(ListModifiers, SwapWithEmpty) {
  // Крайний случай swap: обмен непустого и пустого списков.
  s21::list<int> a{1, 2, 3};
  s21::list<int> b;
  a.swap(b);
  EXPECT_TRUE(a.empty());
  ExpectListEq(b, {1, 2, 3});
}

TEST(ListModifiers, InsertManyAtBegin) {
  // Тест insert_many в начало: порядок вставляемых элементов должен
  // сохраняться.
  s21::list<int> l{10, 20};
  auto it = l.insert_many(l.begin(), 1, 2, 3);
  EXPECT_EQ(*it, 1);
  ExpectListEq(l, {1, 2, 3, 10, 20});
}

TEST(ListModifiers, InsertManyAtMiddle) {
  // Тест insert_many в середину списка.
  s21::list<int> l{1, 4};
  auto pos = l.begin();
  ++pos;
  auto it = l.insert_many(pos, 2, 3);
  EXPECT_EQ(*it, 2);
  ExpectListEq(l, {1, 2, 3, 4});
}

TEST(ListModifiers, InsertManyAtEnd) {
  // Тест insert_many в конец через end().
  s21::list<int> l{1, 2};
  auto it = l.insert_many(l.end(), 3, 4, 5);
  EXPECT_EQ(*it, 3);
  ExpectListEq(l, {1, 2, 3, 4, 5});
}

TEST(ListModifiers, InsertManyEmptyArgsNoOp) {
  // Крайний случай insert_many: пустой набор аргументов не меняет список.
  s21::list<int> l{7, 8};
  auto pos = l.begin();
  ++pos;
  auto it = l.insert_many(pos);
  EXPECT_EQ(*it, 8);
  ExpectListEq(l, {7, 8});
}

TEST(ListModifiers, InsertManyIntoEmptyAtEnd) {
  // Крайний случай insert_many: вставка в пустой список через end().
  s21::list<int> l;
  auto it = l.insert_many(l.end(), 11, 12);
  EXPECT_EQ(*it, 11);
  ExpectListEq(l, {11, 12});
}

TEST(ListModifiers, InsertManyBackBasic) {
  // Тест insert_many_back: элементы добавляются в хвост в исходном порядке.
  s21::list<int> l{1};
  l.insert_many_back(2, 3, 4);
  ExpectListEq(l, {1, 2, 3, 4});
}

TEST(ListModifiers, InsertManyBackIntoEmpty) {
  // Крайний случай insert_many_back: вставка в пустой список.
  s21::list<int> l;
  l.insert_many_back(5, 6);
  ExpectListEq(l, {5, 6});
}

TEST(ListModifiers, InsertManyBackSingleArg) {
  // Тест insert_many_back с одним аргументом.
  s21::list<int> l{1, 2};
  l.insert_many_back(3);
  ExpectListEq(l, {1, 2, 3});
}

TEST(ListModifiers, InsertManyBackNoArgs) {
  // Крайний случай insert_many_back: пустой набор аргументов.
  s21::list<int> l{1, 2};
  l.insert_many_back();
  ExpectListEq(l, {1, 2});
}

TEST(ListModifiers, InsertManyBackAfterClear) {
  // Тест insert_many_back после clear().
  s21::list<int> l{1, 2, 3};
  l.clear();
  l.insert_many_back(9, 10);
  ExpectListEq(l, {9, 10});
}

TEST(ListModifiers, InsertManyFrontBasic) {
  // Тест insert_many_front: элементы добавляются в голову.
  s21::list<int> l{3};
  l.insert_many_front(1, 2);
  // При реализации через последовательные push_front порядок будет {2,1,3}.
  ExpectListEq(l, {2, 1, 3});
}

TEST(ListModifiers, InsertManyFrontIntoEmpty) {
  // Крайний случай insert_many_front: вставка в пустой список.
  s21::list<int> l;
  l.insert_many_front(7, 8);
  ExpectListEq(l, {8, 7});
}

TEST(ListModifiers, InsertManyFrontSingleArg) {
  // Тест insert_many_front с одним аргументом.
  s21::list<int> l{2, 3};
  l.insert_many_front(1);
  ExpectListEq(l, {1, 2, 3});
}

TEST(ListModifiers, InsertManyFrontNoArgs) {
  // Крайний случай insert_many_front: пустой набор аргументов.
  s21::list<int> l{1, 2};
  l.insert_many_front();
  ExpectListEq(l, {1, 2});
}

TEST(ListModifiers, InsertManyFrontAfterPopFront) {
  // Тест insert_many_front после изменения головы списка.
  s21::list<int> l{5, 6};
  l.pop_front();
  l.insert_many_front(1, 2, 3);
  ExpectListEq(l, {3, 2, 1, 6});
}

TEST(ListAlgorithms, MergeSorted) {
  // Тест на merge отсортированных списков: ожидается объединённый
  // отсортированный список и пустой второй.
  s21::list<int> a{1, 3, 5};
  s21::list<int> b{2, 4, 6};
  a.merge(b);
  ExpectListEq(a, {1, 2, 3, 4, 5, 6});
  EXPECT_TRUE(b.empty());
}

TEST(ListAlgorithms, MergeWithEmptyOther) {
  // Крайний случай merge: второй список пустой, первый не меняется.
  s21::list<int> a{1, 2, 3};
  s21::list<int> b;
  a.merge(b);
  ExpectListEq(a, {1, 2, 3});
  EXPECT_TRUE(b.empty());
}

TEST(ListAlgorithms, MergeIntoEmptyThis) {
  // Крайний случай merge: первый список пустой, элементы полностью переезжают
  // из второго.
  s21::list<int> a;
  s21::list<int> b{1, 2, 3};
  a.merge(b);
  ExpectListEq(a, {1, 2, 3});
  EXPECT_TRUE(b.empty());
}

TEST(ListAlgorithms, MergeWithDuplicates) {
  // Тест merge с дубликатами: ожидается корректный неубывающий итог.
  s21::list<int> a{1, 2, 2};
  s21::list<int> b{2, 2, 3};
  a.merge(b);
  ExpectListEq(a, {1, 2, 2, 2, 2, 3});
  EXPECT_TRUE(b.empty());
}

TEST(ListAlgorithms, SpliceWhole) {
  // Тест на splice всего списка: элементы второго вставляются в позицию
  // первого, второй становится пустым.
  s21::list<int> a{1, 4};
  s21::list<int> b{2, 3};

  const s21::list<int>& ca = a;
  auto pos = ca.begin();
  ++pos;
  a.splice(pos, b);

  ExpectListEq(a, {1, 2, 3, 4});
  EXPECT_TRUE(b.empty());
}

TEST(ListAlgorithms, SpliceWholeToEnd) {
  // Тест splice всего списка в конец (pos=end()).
  s21::list<int> a{1, 2};
  s21::list<int> b{3, 4};

  const s21::list<int>& ca = a;
  a.splice(ca.end(), b);

  ExpectListEq(a, {1, 2, 3, 4});
  EXPECT_TRUE(b.empty());
}

TEST(ListAlgorithms, SpliceWholeIntoEmpty) {
  // Крайний случай splice всего списка: вставка в пустой список.
  s21::list<int> a;
  s21::list<int> b{5, 6};

  const s21::list<int>& ca = a;
  a.splice(ca.begin(), b);

  ExpectListEq(a, {5, 6});
  EXPECT_TRUE(b.empty());
}

TEST(ListAlgorithms, SpliceRange) {
  // Тест на splice диапазона [first,last): перенос {2,3} в другой список с
  // сохранением порядка.
  s21::list<int> dst{100};
  s21::list<int> src{1, 2, 3, 4, 5};

  const s21::list<int>& cdst = dst;
  const s21::list<int>& csrc = src;
  auto first = csrc.begin();
  ++first;  // 2
  auto last = first;
  ++last;
  ++last;  // points to 4, range is [2, 4) => 2,3

  dst.splice(cdst.begin(), src, first, last);

  ExpectListEq(dst, {2, 3, 100});
  ExpectListEq(src, {1, 4, 5});
}

TEST(ListAlgorithms, SpliceRangeNoOpWhenFirstEqualsLast) {
  // Крайний случай splice диапазона: пустой диапазон [first, first) не меняет
  // списки.
  s21::list<int> dst{10};
  s21::list<int> src{1, 2, 3};

  const s21::list<int>& cdst = dst;
  const s21::list<int>& csrc = src;
  auto first = csrc.begin();

  dst.splice(cdst.begin(), src, first, first);

  ExpectListEq(dst, {10});
  ExpectListEq(src, {1, 2, 3});
}

TEST(ListAlgorithms, SpliceRangeAllElements) {
  // Тест splice диапазона всех элементов: донор должен стать пустым.
  s21::list<int> dst{9};
  s21::list<int> src{1, 2, 3};

  const s21::list<int>& cdst = dst;
  const s21::list<int>& csrc = src;
  dst.splice(cdst.end(), src, csrc.begin(), csrc.end());

  ExpectListEq(dst, {9, 1, 2, 3});
  EXPECT_TRUE(src.empty());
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
  // Тест на unique: удаляются только соседние дубликаты, несоседние
  // сохраняются.
  s21::list<int> l{1, 1, 2, 2, 2, 3, 1, 1};
  l.unique();
  ExpectListEq(l, {1, 2, 3, 1});
}

TEST(ListAlgorithms, UniqueOnEmptyAndSingle) {
  // Крайние случаи unique: пустой и одноэлементный списки остаются без
  // изменений.
  s21::list<int> e;
  e.unique();
  EXPECT_TRUE(e.empty());

  s21::list<int> one{7};
  one.unique();
  ExpectListEq(one, {7});
}

TEST(ListAlgorithms, UniqueNoDuplicates) {
  // Тест unique без соседних дубликатов: список не должен измениться.
  s21::list<int> l{1, 2, 3, 4};
  l.unique();
  ExpectListEq(l, {1, 2, 3, 4});
}

TEST(ListAlgorithms, UniqueAllDuplicates) {
  // Крайний случай unique: все элементы одинаковые, остаётся один.
  s21::list<int> l{5, 5, 5, 5};
  l.unique();
  ExpectListEq(l, {5});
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

TEST(ListAlgorithms, SortEmptyAndSingle) {
  // Крайние случаи sort: пустой и одноэлементный списки не должны меняться.
  s21::list<int> e;
  e.sort();
  EXPECT_TRUE(e.empty());

  s21::list<int> one{42};
  one.sort();
  ExpectListEq(one, {42});
}

TEST(ListAlgorithms, SortWithNegativeValues) {
  // Тест sort с отрицательными значениями и нулём.
  s21::list<int> l{0, -3, 2, -1, 2};
  l.sort();
  ExpectListEq(l, {-3, -1, 0, 2, 2});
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

TEST(ListIterators, IteratorArrowAndComparisons) {
  // Тест operator-> и сравнения iterator-ов.
  s21::list<std::pair<int, int>> l{{1, 10}, {2, 20}};
  auto it1 = l.begin();
  auto it2 = l.begin();
  EXPECT_TRUE(it1 == it2);
  EXPECT_EQ(it1->first, 1);
  ++it2;
  EXPECT_TRUE(it1 != it2);
}

TEST(ListIterators, IteratorPostDecrement) {
  // Тест post-decrement: возвращается старое значение итератора.
  s21::list<int> l{1, 2, 3};
  auto it = l.begin();
  ++it;
  ++it;  // указывает на 3

  auto prev = it--;
  EXPECT_EQ(*prev, 3);
  EXPECT_EQ(*it, 2);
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

TEST(ListIterators, ConstIteratorPostIncrementAndCompare) {
  // Тест post-increment и сравнения const_iterator-ов.
  s21::list<int> l{3, 4, 5};
  const s21::list<int>& cl = l;
  auto it = cl.begin();
  auto old = it++;
  EXPECT_EQ(*old, 3);
  EXPECT_EQ(*it, 4);
  EXPECT_TRUE(it != cl.end());
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
