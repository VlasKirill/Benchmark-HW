#pragma once

#include <vector>
#include <algorithm>
#include <string>

namespace NBenchmark
{

    template<typename T>
    void BubbleSortClassic(std::vector<T>& arr)
    {
        size_t n = arr.size();
        for (size_t i = 0; i < n - 1; ++i)
        {
            for (size_t j = 0; j < n - 1; ++j)
            {
                if (arr[j] > arr[j + 1])
                {
                    std::swap(arr[j], arr[j + 1]);
                }
            }
        }
    }

    template<typename T>
    void OddEvenSort(std::vector<T>& arr)
    {
        size_t n = arr.size();
        bool sorted = false;

        while (!sorted)
        {
            sorted = true;

            for (size_t i = 1; i < n - 1; i += 2)
            {
                if (arr[i] > arr[i + 1])
                {
                    std::swap(arr[i], arr[i + 1]);
                    sorted = false;
                }
            }

            for (size_t i = 0; i < n - 1; i += 2)
            {
                if (arr[i] > arr[i + 1])
                {
                    std::swap(arr[i], arr[i + 1]);
                    sorted = false;
                }
            }
        }
    }

    template<typename T>
    void Heapify(std::vector<T>& arr, size_t n, size_t i)
    {
        size_t largest = i;
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;

        if (left < n && arr[left] > arr[largest])
            largest = left;

        if (right < n && arr[right] > arr[largest])
            largest = right;

        if (largest != i)
        {
            std::swap(arr[i], arr[largest]);
            Heapify(arr, n, largest);
        }
    }

    template<typename T>
    void HeapSort(std::vector<T>& arr)
    {
        size_t n = arr.size();
        if (n <= 1) return;

        for (size_t i = n / 2 - 1; i < n; --i)
        {
            Heapify(arr, n, i);
        }

        for (size_t i = n - 1; i > 0; --i)
        {
            std::swap(arr[0], arr[i]);
            Heapify(arr, i, 0);
        }
    }

    template<typename T>
    void StdSort(std::vector<T>& arr)
    {
        std::sort(arr.begin(), arr.end());
    }

} // namespace NBenchmark