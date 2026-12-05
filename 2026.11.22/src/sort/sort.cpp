#include "sort.hpp"

#include <limits>
#include <utility>

void biv::bubble_sort_classic(int* arr, const int size) {
    for (int right = size - 1; right > 0; --right) {
        for (int i = 0; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
            }
        }
    }
}

void biv::bubble_sort_no_swaped_opt(int* arr, const int size) {
    for (int right = size - 1; right > 0; --right) {
        bool swapped = false;
        for (int i = 0; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            return;
        }
    }
}

void biv::bubble_sort_last_swap_opt(int* arr, const int size) {
    int right = size - 1;
    while (right > 0) {
        int last_swap = 0;
        for (int i = 0; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                last_swap = i;
            }
        }
        right = last_swap;
    }
}

void biv::shaker_sort(int* arr, const int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        bool swapped = false;
        for (int i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            return;
        }
        --right;
        swapped = false;
        for (int i = right; i > left; --i) {
            if (arr[i - 1] > arr[i]) {
                std::swap(arr[i - 1], arr[i]);
                swapped = true;
            }
        }
        if (!swapped) {
            return;
        }
        ++left;
    }
}

void biv::shaker_sort_last_swap_opt(int* arr, const int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        int last_swap = left;
        for (int i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                last_swap = i;
            }
        }
        right = last_swap;
        bool swapped = false;
        for (int i = right; i > left; --i) {
            if (arr[i - 1] > arr[i]) {
                std::swap(arr[i - 1], arr[i]);
                swapped = true;
            }
        }
        if (!swapped) {
            return;
        }
        ++left;
    }
}

void biv::odd_even_sort(int* arr, const int size) {
    bool sorted = false;
    while (!sorted) {
        sorted = true;
        for (int parity = 0; parity < 2; ++parity) {
            for (int i = parity; i < size - 1; i += 2) {
                if (arr[i] > arr[i + 1]) {
                    std::swap(arr[i], arr[i + 1]);
                    sorted = false;
                }
            }
        }
    }
}

void biv::comb_sort(int* arr, const int size) {
    int gap = size;
    bool swapped = true;
    while (gap > 1 || swapped) {
        gap = int(gap / 1.3);
        if (gap < 1) {
            gap = 1;
        }
        swapped = false;
        for (int i = 0; i < size - gap; ++i) {
            if (arr[i] > arr[i + gap]) {
                std::swap(arr[i], arr[i + gap]);
                swapped = true;
            }
        }
    }
}

void biv::selection_sort(int* arr, const int size) {
    for (int i = 0; i < size - 1; ++i) {
        int min_index = i;
        for (int j = i + 1; j < size; ++j) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            std::swap(arr[i], arr[min_index]);
        }
    }
}

void biv::insertion_sort(int* arr, const int size) {
    for (int i = 1; i < size; ++i) {
        const int value = arr[i];
        int j = i;
        while (j > 0 && arr[j - 1] > value) {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = value;
    }
}

void biv::binary_insertion_sort(int* arr, const int size) {
    for (int i = 1; i < size; ++i) {
        const int value = arr[i];
        int left = 0;
        int right = i;
        while (left < right) {
            const int middle = left + (right - left) / 2;
            if (arr[middle] <= value) {
                left = middle + 1;
            } else {
                right = middle;
            }
        }
        for (int j = i; j > left; --j) {
            arr[j] = arr[j - 1];
        }
        arr[left] = value;
    }
}

void biv::shell_sort(int* arr, const int size) {
    for (int gap = size / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < size; ++i) {
            const int value = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > value) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = value;
        }
    }
}

void biv::quick_sort(int* arr, const int beg, const int end) {
    if (beg >= end) return;

    int pivot = arr[(beg + end) / 2];

    int i = beg, j = end;
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) std::swap(arr[i++], arr[j--]);
    }

    quick_sort(arr, beg, j);
    quick_sort(arr, i, end);
}

void biv::merge(int* arr, int* buf, const int beg, const int mid, const int end) {
    int i = beg, j = mid + 1, k = beg;

    while (i <= mid && j <= end) {
        if (arr[i] < arr[j]) buf[k++] = arr[i++];
        else buf[k++] = arr[j++];
    }

    if (i > mid) {
        while (j <= end) buf[k++] = arr[j++];
    } else {
        while (i <= mid) buf[k++] = arr[i++];
    }

    for (i = beg; i <= end; i++) arr[i] = buf[i];
}

void biv::merge_recursive(int* arr, int* buf, const int beg, const int end) {
    if (beg >= end) return;

    int mid = (beg + end) / 2;

    merge_recursive(arr, buf, beg, mid);
    merge_recursive(arr, buf, mid + 1, end);

    merge(arr, buf, beg, mid, end);
}

void biv::heapify(int* arr, const int arr_size, const int current_root) {
    if (current_root >= arr_size / 2) return;

    int max = current_root;
    int left = 2 * current_root + 1;
    int right = 2 * current_root + 2;

    if (arr[left] > arr[max]) {
        max = left;
    }

    if (right < arr_size && arr[right] > arr[max]) {
        max = right;
    }

    if (max != current_root) {
        std::swap(arr[current_root], arr[max]);
        heapify(arr, arr_size, max);
    }
}

void biv::heap_sort(int* arr, const int arr_size) {
    if (arr_size < 2) return;

    for (int i = arr_size / 2 - 1; i >= 0; i--) {
        heapify(arr, arr_size, i);
    }

    for (int i = arr_size - 1; i > 0; i--) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

void biv::intro_sort(int* arr, const int low, const int high, const int depth) {
    if (low >= high) return;

    const int size = high - low + 1;
    const int insertion_threshold = 16;
    if (size <= insertion_threshold) {
        insertion_sort(arr + low, size);
        return;
    }

    if (depth == 0) {
        heap_sort(arr + low, size);
        return;
    }

    int mid = low + (high - low) / 2;
    if (arr[mid] < arr[low]) std::swap(arr[low], arr[mid]);
    if (arr[high] < arr[low]) std::swap(arr[low], arr[high]);
    if (arr[high] < arr[mid]) std::swap(arr[mid], arr[high]);
    int pivot = arr[mid];

    int i = low, j = high;
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) std::swap(arr[i++], arr[j--]);
    }

    intro_sort(arr, low, j, depth - 1);
    intro_sort(arr, i, high, depth - 1);
}

int biv::digit(const int num, const int d) {
    unsigned int key = static_cast<unsigned int>(num)
        - static_cast<unsigned int>(std::numeric_limits<int>::min());

    for (int i = 0; i < d && key != 0; i++) {
        key /= 10;
    }
    return static_cast<int>(key % 10);
}

void biv::msd_sort(int* arr, const int beg, const int end, const int d) {
    if (beg >= end || d < 0) return;

    const int k = 10;
    int count[k + 1] = {};

    for (int i = beg; i <= end; i++) {
        int dig = digit(arr[i], d);
        count[dig + 1]++;
    }

    for (int i = 0; i < k; i++) {
        count[i + 1] += count[i];
    }

    int* arr_copy = new int[end - beg + 1];
    for (int i = beg; i <= end; i++) {
        int dig = digit(arr[i], d);
        arr_copy[count[dig]++] = arr[i];
    }

    for (int i = beg; i <= end; i++) {
        arr[i] = arr_copy[i - beg];
    }
    delete[] arr_copy;

    int start = beg;
    for (int i = 0; i < k; i++) {
        int bucket_end = beg + count[i] - 1;
        msd_sort(arr, start, bucket_end, d - 1);
        start = bucket_end + 1;
    }
}

void biv::lsd_sort(int* arr, const int size, const int k, const int max_digits) {
    const int radix = 10;
    if (size < 2 || k != radix || max_digits <= 0) return;

    int* arr_copy = new int[size];

    for (int d = 0; d < max_digits; d++) {
        int count[radix + 1] = {};

        for (int i = 0; i < size; i++) {
            count[digit(arr[i], d) + 1]++;
        }

        for (int i = 0; i < k; i++) {
            count[i + 1] += count[i];
        }

        for (int i = 0; i < size; i++) {
            int dig = digit(arr[i], d);
            arr_copy[count[dig]++] = arr[i];
        }

        for (int i = 0; i < size; i++) {
            arr[i] = arr_copy[i];
        }
    }

    delete[] arr_copy;
}
