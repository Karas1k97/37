#pragma once

namespace biv {
    void bubble_sort_classic(int* arr, const int size);
    void bubble_sort_no_swaped_opt(int* arr, const int size);
    void bubble_sort_last_swap_opt(int* arr, const int size);
    void shaker_sort(int* arr, const int size);
    void shaker_sort_last_swap_opt(int* arr, const int size);
    void odd_even_sort(int* arr, const int size);
    void comb_sort(int* arr, const int size);
    void selection_sort(int* arr, const int size);
    void insertion_sort(int* arr, const int size);
    void binary_insertion_sort(int* arr, const int size);
    void shell_sort(int* arr, const int size);
    void quick_sort(int* arr, const int beg, const int end);
    void merge(int* arr, int* buf, const int beg, const int mid, const int end);
    void merge_recursive(int* arr, int* buf, const int beg, const int end);
    void heapify(int* arr, const int arr_size, const int current_root);
    void heap_sort(int* arr, const int arr_size);
    void intro_sort(int* arr, const int low, const int high, const int depth);
    int digit(const int num, const int d);
    void msd_sort(int* arr, const int beg, const int end, const int d);
    void lsd_sort(int* arr, const int size, const int k, const int max_digits);
}
