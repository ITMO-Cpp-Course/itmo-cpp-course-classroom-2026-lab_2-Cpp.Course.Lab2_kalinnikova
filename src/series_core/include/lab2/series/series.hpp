#pragma once

#include <cstddef> // эта штука нужна для size_t - типа данных для размера массива

namespace lab2::series
{

struct MeasurementSeries
{
    double* data = nullptr; // указатель на массив чисел: тк мы не знаем, сколько чисел нам дадут,
                            // указываем адрес начала массива, а потом будем обращаться по индексу
    size_t size = 0;        // размер массива (надо для циклов)

    // Конструктор по умолчанию (создает пустую серию)
    MeasurementSeries() = default;

    // Конструктор с размером (выделяет память под N чисел)
    explicit MeasurementSeries(size_t n);

    // Запрещаем копирование, чтобы случайно не удалить память дважды
    MeasurementSeries(const MeasurementSeries&) = delete;
    MeasurementSeries& operator=(const MeasurementSeries&) = delete;
    // Конструктор перемещения (для возврата из функции filter)
    MeasurementSeries(
        MeasurementSeries&& other) noexcept; // позволяем скопировать временные переменные, потому что
                                             // место в памяти для них всё равно удалится, поэтому мы точно не
                                             // попытаемся удалить информацию по одной ссылке дважды
    MeasurementSeries& operator=(MeasurementSeries&& other) noexcept;

    // Деструктор (освобождает память, когда серия удаляется)
    ~MeasurementSeries();
};

// функции, не меняющие данные, но что-то возвращающие

// минимальное значение
double min(const MeasurementSeries& s);

// максимальное значение
double max(const MeasurementSeries& s);

// среднее арифметическое
double mean(const MeasurementSeries& s);

// стандартное отклонение
double stddev(const MeasurementSeries& s);

// количество элементов, превышающих threshold
size_t greater(const MeasurementSeries& s, double threshold);

// фугкции, которые меняют сами данные, но ничего не возвращают (void)

// прибавляет delta ко всем элементам
void shift(MeasurementSeries& s, double delta);

// нормализует значения: (x - mean) / stddev
void normalize(MeasurementSeries& s);

// возвращает новую серию, содержащую только элементы > threshold
MeasurementSeries filter(const MeasurementSeries& s, double threshold);

} // namespace lab2::series
