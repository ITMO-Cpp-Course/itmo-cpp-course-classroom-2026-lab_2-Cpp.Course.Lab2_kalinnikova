#include "lab2/series/series.hpp"
#include <cmath>
#include <stdexcept>

namespace lab2::series
{
// Конструктор: вызывается, когда мы создаем серию
MeasurementSeries::MeasurementSeries(size_t n)
{
    if (n == 0)
    {
        data = nullptr; // если размер 0, массив не нужен, указатель пустой
        size = 0;
    }
    else
    {
        data = new double[n]; // просим у системы n ячеек под числа double
        size = n;             // запоминаем размер

        // Изначально в памяти может быть "мусор", поэтому заполним нулями
        for (size_t i = 0; i < size; ++i)
        {
            data[i] = 0.0;
        }
    }
}

// Деструктор
MeasurementSeries::~MeasurementSeries()
{
    delete[] data; // освобождаем память
}

// Конструктор перемещения - нужен для фильтра
MeasurementSeries::MeasurementSeries(MeasurementSeries&& other) noexcept
{
    data = other.data;
    size = other.size;
    other.data = nullptr; // Обнуляем указатель старого объекта
    other.size = 0;
}

// Оператор перемещения
MeasurementSeries& MeasurementSeries::operator=(MeasurementSeries&& other) noexcept
{
    if (this != &other) // this - указатель на текущий объект, внутри которого мы находимся
                        // если ==, то это одинаковые объекты
    {
        delete[] data; // освобождаем старую память текущего объекта

        data = other.data;
        size = other.size;

        other.data = nullptr;
        other.size = 0;
    }
    return *this; // *this - уже сам объект
}

double min(const MeasurementSeries& s)
{
    // Если серия пустая, мы не можем найти минимум.
    // Проверим тут на пустую серию, но это дополнительная проверка -
    // основная в main
    if (s.size == 0)
    {
        throw std::runtime_error("Series is empty");
    }

    // Сначала считаем первый элемент минимумом
    double min_val = s.data[0];

    // Проходим по остальным элементам
    for (size_t i = 1; i < s.size; ++i)
    {
        if (s.data[i] < min_val)
        {
            min_val = s.data[i]; // если нашли меньше - поменяли
        }
    }

    return min_val;
}

double max(const MeasurementSeries& s)
{
    if (s.size == 0)
    {
        throw std::runtime_error("Series is empty");
    }

    double max_val = s.data[0];

    for (size_t i = 1; i < s.size; ++i)
    {
        if (s.data[i] > max_val)
        {
            max_val = s.data[i];
        }
    }

    return max_val;
}

double mean(const MeasurementSeries& s)
{
    if (s.size == 0)
    {
        throw std::runtime_error("Series is empty");
    }

    double sum = 0.0; // сумма всех чисел

    for (size_t i = 0; i < s.size; ++i)
    {
        sum += s.data[i]; // прибавляем каждое число к сумме
    }

    return sum / static_cast<double>(s.size); // делим сумму на количество элементов
}

// Средневадратичное отклонение
double stddev(const MeasurementSeries& s)
{
    if (s.size == 0)
    {
        throw std::runtime_error("Series is empty");
    }

    double m = mean(s);
    double sum_sq = 0.0; // сумма квадратов разностей

    for (size_t i = 0; i < s.size; ++i)
    {
        double diff = s.data[i] - m; // разница между числом и средним
        sum_sq += diff * diff;       // возводим в квадрат и добавляем к сумме
    }

    double variance = sum_sq / static_cast<double>(s.size); // дисперсия (среднее квадратов)
    return std::sqrt(variance);                             // корень из дисперсии — это stddev
}

// Количество чисел, больше заданного порога
size_t greater(const MeasurementSeries& s, double threshold)
{
    size_t count = 0; // счетчик

    for (size_t i = 0; i < s.size; ++i)
    {
        if (s.data[i] > threshold)
        {
            count++;
        }
    }

    return count;
}

// Прибавление дельты к каждому элементу
void shift(MeasurementSeries& s, double delta)
{
    for (size_t i = 0; i < s.size; ++i)
    {
        s.data[i] += delta;
    }
}

// Нормализация
void normalize(MeasurementSeries& s)
{
    if (s.size == 0) // если серия пустая, то ничего нормализовывать не нужно
    {
        return; // просто вышли
    }

    double m = mean(s);
    double sd = stddev(s);

    if (sd == 0.0) // если все числа одинаковые, то разброс будет 0
                   // нормализовывать тоже ничего не нужно
    {
        return;
    }

    for (size_t i = 0; i < s.size; ++i)
    {
        s.data[i] = (s.data[i] - m) / sd;
    }
}

MeasurementSeries filter(const MeasurementSeries& s, double threshold)
{
    size_t count = greater(s, threshold); // считаем, сколько элементов пройдут фильтр

    // Создаем новую серию нужного размера
    MeasurementSeries result(count);

    size_t j = 0; // индекс для новой серии

    for (size_t i = 0; i < s.size; ++i)
    {
        if (s.data[i] > threshold)
        {
            result.data[j] = s.data[i]; // копируем подходящее число
            j++;                        // сдвигаем индекс новой серии
        }
    }

    return result;
}

} // namespace lab2::series