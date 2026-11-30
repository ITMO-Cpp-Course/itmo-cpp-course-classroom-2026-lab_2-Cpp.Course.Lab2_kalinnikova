#include "lab2/series/series.hpp"
#include <iostream>  // для ввода/вывода (cin, cout)
#include <stdexcept> // для обработки ошибок
#include <string>    // для работы со строками

using namespace lab2::series;

// Функция для вывода серии в одну строку
void print_series(const MeasurementSeries& s) // тип void, тк фуекция ничего не возвращает, только печатает
{
    for (size_t i = 0; i < s.size; ++i)
    {
        std::cout << s.data[i]; // печатаем число

        // Если это не последнее число, печатаем пробел
        if (i + 1 < s.size)
        {
            std::cout << " ";
        }
    }
    std::cout << std::endl; // в конце переводим строку
}

int main(int argc, char** argv)
{
    // Если пользователь запустил программу вообще без команд
    if (argc < 2)
    {
        std::cerr << "Usage: series_cli <command> [args]" << std::endl; // std::cerr - вывод ошибок
        return 1;                                                       // ненулевой exitcode - ошибка
    }

    // Создаем пустую серию, которая будет жить до конца программы
    MeasurementSeries current_series;

    // Запоминаем первую команду
    std::string command = argv[1];

    try
    { // Загрузка серии данных
        if (command == "load")
        {
            if (argc != 3) // пользователь не ввел длину массива
            {
                std::cerr << "Error: load requires N argument" << std::endl;
                return 1;
            }
            int n = std::stoi(argv[2]); // записали в n длину массива
            if (n <= 0)
            {
                std::cerr << "Error: N must be positive" << std::endl;
                return 1;
            }

            current_series = MeasurementSeries(
                static_cast<size_t>(n)); // создали контейнер с местом на n чисел (+ привели n к ожидаемому формату)

            for (size_t i = 0; i < current_series.size; ++i)
            {
                std::cin >> current_series.data[i]; // кладем данные в наш контейнер

                if (!std::cin) // если в cin было что-нибудь неправильное (не double)
                {
                    std::cerr << "Error: failed to read " << n << " numbers" << std::endl;
                    return 1;
                }
            }
        }
        // Вывод загруженной серии данных
        else if (command == "print")
        {
            if (current_series.size == 0)
            {
                std::cerr << "Error: no series loaded" << std::endl;
                return 1;
            }
            print_series(current_series);
        }

        // Вывод количества значений больше порога
        else if (command == "greater")
        {
            if (argc != 3)
            {
                std::cerr << "Error: greater requires THRESHOLD argument" << std::endl;
                return 1;
            }
            if (current_series.size == 0)
            {
                std::cerr << "Error: no series loaded" << std::endl;
                return 1;
            }
            double threshold = std::stod(argv[2]); // std = string to double (если пользователь
                                                   // положит туда что-то другое, выйдем в catch
            std::cout << greater(current_series, threshold) << std::endl;
        }

        // Сдвиг серии на дельту
        else if (command == "shift")
        {
            if (argc != 3)
            {
                std::cerr << "Error: shift requires DELTA argument" << std::endl;
                return 1;
            }
            if (current_series.size == 0)
            {
                std::cerr << "Error: no series loaded" << std::endl;
                return 1;
            }
            double delta = std::stod(argv[2]);
            shift(current_series, delta);
        }

        // Нормализация
        else if (command == "normalize")
        {
            if (current_series.size == 0)
            {
                std::cerr << "Error: no series loaded" << std::endl;
                return 1;
            }
            normalize(current_series);
        }

        // Фильтр
        else if (command == "filter")
        {
            if (argc != 3)
            {
                std::cerr << "Error: filter requires THRESHOLD argument" << std::endl;
                return 1;
            }
            if (current_series.size == 0)
            {
                std::cerr << "Error: no series loaded" << std::endl;
                return 1;
            }
            double threshold = std::stod(argv[2]);
            MeasurementSeries filtered = filter(current_series, threshold);
            print_series(filtered);
        }

        // Неизвестная команда
        else
        {
            std::cerr << "Error: unknown command '" << command << "'" << std::endl;
            return 1;
        }
    }

    catch (const std::exception& e) // берём ошибку по ссылке и кладём в e
    {
        // Если произошла ошибка, ловим её и выводим понятный текст
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0; // если всё прошло успешно
}
