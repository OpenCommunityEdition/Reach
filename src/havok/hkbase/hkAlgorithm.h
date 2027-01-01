#pragma once

namespace hkAlgorithm
{

    template<typename T>
    void swap(T & a, T & b);
    template<typename T>
    class less
    {
    public:
        int operator()(T const & a, T const & b)
        {
            return a < b;
        }
    };

    template<typename T, typename Less>
    void quickSortRecursive(T * array, int lo, int hi, Less lessThan)
    {
        int right;
        {
            T pivot;
        restart:
            right = hi;
            int left = lo;
            pivot = array[(lo + hi) >> 1];

            do
            {
                while (lessThan(array[left], pivot))
                {
                    ++left;
                }
                while (lessThan(pivot, array[right]))
                {
                    --right;
                }
                if (right >= left)
                {
                    if (right != left)
                    {
                        T temp;
                        T & a = array[right];
                        T & b = array[left];
                        temp = a;
                        a = b;
                        b = temp;
                    }
                    --right;
                    ++left;
                }
            } while (left <= right);

            if (lo < right)
            {
                quickSortRecursive(array, lo, right, lessThan);
            }
            if (left < hi)
            {
                lo = left;
                goto restart;
            }
        }
    }

    template<typename T, typename Less>
    void quickSort(T * array, int size, Less lessThan)
    {
        if (size > 1)
        {
            int start = 0;
            int end = size - 1;
            quickSortRecursive(array, start, end, lessThan);
        }
    }

    template<typename T>
    void quickSort(T * array, int size)
    {
        quickSort(array, size, less<T>());
    }

    // Heap indices are one-based, array indices are zero-based.
    template<typename T, typename Compare>
    inline void downHeap(T * data, int k, int n, Compare less)
    {
        T value = data[k - 1];
        while (k <= n / 2)
        {
            int child = k * 2;
            if (child < n && less(data[child - 1], data[child]))
            {
                ++child;
            }
            if (less(value, data[child - 1]))
            {
                data[k - 1] = data[child - 1];
                k = child;
            }
            else
            {
                break;
            }
        }
        data[k - 1] = value;
    }

    template<typename T, typename Compare>
    inline void heapSort(T * data, int count, Compare less)
    {
        int n = count;
        for (int k = n / 2; k > 0; --k)
        {
            downHeap(data, k, n, less);
        }

        while (n >= 1)
        {
            T temp = data[0];
            data[0] = data[n - 1];
            data[n - 1] = temp;
            --n;
            downHeap(data, 1, n, less);
        }
    }
}
