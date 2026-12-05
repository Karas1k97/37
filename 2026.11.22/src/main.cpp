#include "sort.hpp"

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <limits>

int main() {
    const int sizes[] = {10000, 100000};
    const int sort_count = 17;

    const char* names[] = {
        "Пузырёк классический",
        "Пузырёк с выходом без обменов",
        "Пузырёк с границей последнего обмена",
        "Шейкерная",
        "Шейкерная с оптимизацией правой границы",
        "Чёт-нечет",
        "Расчёска",
        "Выбором",
        "Вставками классическая",
        "Вставками с бинарным поиском",
        "Шелла",
        "Быстрая сортировка",
        "Слиянием",
        "Пирамидальная",
        "Introsort",
        "MSD",
        "LSD"
    };

    void (*sorts[])(int*, const int) = {
        biv::bubble_sort_classic,
        biv::bubble_sort_no_swaped_opt,
        biv::bubble_sort_last_swap_opt,
        biv::shaker_sort,
        biv::shaker_sort_last_swap_opt,
        biv::odd_even_sort,
        biv::comb_sort,
        biv::selection_sort,
        biv::insertion_sort,
        biv::binary_insertion_sort,
        biv::shell_sort,
        [](int* arr, const int size) {
            biv::quick_sort(arr, 0, size - 1);
        },
        [](int* arr, const int size) {
            int* buf = new int[size];
            biv::merge_recursive(arr, buf, 0, size - 1);
            delete[] buf;
        },
        biv::heap_sort,
        [](int* arr, const int size) {
            int depth = 0;
            for (int length = size; length > 1; length /= 2) {
                depth += 2;
            }
            biv::intro_sort(arr, 0, size - 1, depth);
        },
        [](int* arr, const int size) {
            const int most_significant_digit = std::numeric_limits<unsigned int>::digits10;
            biv::msd_sort(arr, 0, size - 1, most_significant_digit);
        },
        [](int* arr, const int size) {
            const int radix = 10;
            const int max_digits = std::numeric_limits<unsigned int>::digits10 + 1;
            biv::lsd_sort(arr, size, radix, max_digits);
        }
    };

    static_assert(sizeof(names) / sizeof(names[0]) == sort_count);
    static_assert(sizeof(sorts) / sizeof(sorts[0]) == sort_count);

    std::ofstream report("results.md");
    if (!report) {
        return 1;
    }

    report << "# Результаты замеров\n\n";
    report << "| Сортировка | Размер | Время, мс |\n";
    report << "|---|---:|---:|\n";

    std::srand(42);

    for (const int size : sizes) {
        int* original = new int[size];

        for (int i = 0; i < size; i++) {
            original[i] = std::rand() % 100000 - 50000;
        }

        for (int sort_number = 0; sort_number < sort_count; sort_number++) {
            int* actual = new int[size];
            for (int i = 0; i < size; i++) {
                actual[i] = original[i];
            }

            const auto start = std::chrono::steady_clock::now();
            sorts[sort_number](actual, size);
            const auto finish = std::chrono::steady_clock::now();

            const double milliseconds =
                std::chrono::duration<double, std::milli>(finish - start).count();

            report << "| " << names[sort_number] << " | " << size << " | "
                   << milliseconds << " |\n";

            delete[] actual;
        }

        delete[] original;
    }

    report.close();
    return report ? 0 : 1;
}
