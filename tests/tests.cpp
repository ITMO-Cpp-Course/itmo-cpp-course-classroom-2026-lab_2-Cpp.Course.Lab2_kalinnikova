#include "lab2/series/series.hpp"
#include <catch2/catch_all.hpp>

using namespace lab2::series;

TEST_CASE("Basic stats (min, max, mean)", "[stats]")
{
    // Создаем серию на 5 элементов
    MeasurementSeries s(5);

    // Заполняем её вручную
    s.data[0] = 1.0;
    s.data[1] = 2.0;
    s.data[2] = 3.0;
    s.data[3] = 4.0;
    s.data[4] = 5.0;

    REQUIRE(min(s) == 1.0);
    REQUIRE(max(s) == 5.0);
    REQUIRE(mean(s) == 3.0);
}

TEST_CASE("Greater", "[greater]")
{
    MeasurementSeries s(3);
    s.data[0] = 10.0;
    s.data[1] = 20.0;
    s.data[2] = 30.0;

    REQUIRE(greater(s, 15.0) == 2);
}

TEST_CASE("Shift", "[shift]")
{
    MeasurementSeries s(3);
    s.data[0] = 10.0;
    s.data[1] = 20.0;
    s.data[2] = 30.0;

    // Прибавим 5 ко всем элементам
    shift(s, 5.0);

    REQUIRE(s.data[0] == 15.0);
    REQUIRE(s.data[1] == 25.0);
    REQUIRE(s.data[2] == 35.0);
}

TEST_CASE("Filter creates new series", "[filter]")
{
    MeasurementSeries s(4);
    s.data[0] = 1.0;
    s.data[1] = 5.0;
    s.data[2] = 2.0;
    s.data[3] = 8.0;

    // Создаём новую серию с помощью фильтра
    MeasurementSeries result = filter(s, 3.0);

    // Проверяем размер новой серии
    REQUIRE(result.size == 2);
    REQUIRE(result.data[0] == 5.0);
    REQUIRE(result.data[1] == 8.0);

    // Проверяем, что исходная серия НЕ изменилась
    REQUIRE(s.size == 4);
    REQUIRE(s.data[0] == 1.0);
}

TEST_CASE("Normalize", "[normalize]")
{
    MeasurementSeries s(3);
    s.data[0] = 1.0;
    s.data[1] = 2.0;
    s.data[2] = 3.0;

    normalize(s);

    // После нормализации среднее должно стать 0, а stddev = 1.
    // Проверим, что числа изменились и стали дробными.
    REQUIRE(mean(s) < 0.0001);   // среднее почти 0
    REQUIRE(stddev(s) > 0.9999); // stddev почти 1
}

TEST_CASE("Empty series throws exceptions", "[edge_case][exceptions]")
{
    MeasurementSeries s; // По умолчанию создается пустая серия (size = 0)

    // Проверяем, что функции выбрасывают исключение при пустой серии
    REQUIRE_THROWS(min(s));
    REQUIRE_THROWS(max(s));
    REQUIRE_THROWS(mean(s));
    REQUIRE_THROWS(stddev(s));

    // greater на пустой серии не должен выбрасывать исключение,
    // он должен просто вернуть 0
    REQUIRE(greater(s, 5.0) == 0);

    // normalize на пустой серии тоже не должен падать, просто ничего не делает
    REQUIRE_NOTHROW(normalize(s));
}

TEST_CASE("Filter returns empty series when nothing matches", "[edge_case][filter]")
{
    MeasurementSeries s(3);
    s.data[0] = 1.0;
    s.data[1] = 2.0;
    s.data[2] = 3.0;

    // Фильтруем так, что ни одно число не подходит
    MeasurementSeries result = filter(s, 100.0);

    // Новая серия должна быть пустой
    REQUIRE(result.size == 0);
    REQUIRE(result.data == nullptr); // Память не должна выделяться

    // Исходная серия должна остаться прежней
    REQUIRE(s.size == 3);
}

TEST_CASE("Normalize does nothing when stddev is zero", "[edge_case][normalize]")
{
    // Серия, где все числа одинаковые
    MeasurementSeries s(3);
    s.data[0] = 5.0;
    s.data[1] = 5.0;
    s.data[2] = 5.0;

    normalize(s);

    // Все числа должны остаться прежними, тк делить на 0 нельзя
    REQUIRE(s.data[0] == 5.0);
    REQUIRE(s.data[1] == 5.0);
    REQUIRE(s.data[2] == 5.0);
}
// trigger