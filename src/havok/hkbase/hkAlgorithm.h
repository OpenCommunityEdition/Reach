#pragma once

namespace hkAlgorithm
{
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
    restart:
        {
            right = hi;
            int left = lo;
            T pivot;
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
                        T & a = array[right];
                        T & b = array[left];
                        T temp;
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
}
