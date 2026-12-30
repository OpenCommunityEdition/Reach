#ifndef __CUI_VECTOR_H__
#define __CUI_VECTOR_H__
#pragma once

/* ---------- headers */

#include <new>
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_element>
class c_cui_dynamic_allocator
{
};

template<typename t_element>
class c_cui_placement_allocator
{
public:
    void deallocate(t_element * pointer, unsigned int count);

private:
    t_element * m_storage;
    unsigned int m_capacity;
};

template<typename t_element, typename t_allocator>
class c_cui_vector
{
public:
    ~c_cui_vector();

    unsigned int capacity() const;
    unsigned int size() const;
    t_element * data();
    t_element const * data() const;
    t_element const * begin() const;
    t_element const * end() const;
    void push_back(t_element const & value);
    void pop_back();
    bool empty() const;
    bool full() const;
    t_element * begin();
    t_element * end();
    void clear();
    t_element * erase(t_element const * position);

    t_element & at(unsigned int index)
    {
        assert_decomp(index < size(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 177);
        return data()[index];
    }

    template<typename t_iterator>
    void assign(t_iterator first, t_iterator last)
    {
        assert_decomp(first <= last, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 351);
        unsigned int count = last - first;
        assert_decomp(count <= capacity(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 355);
        unsigned int copy_count = int_min(size(), count);
        unsigned int copy_index;
        for (copy_index = 0; copy_index < copy_count; copy_index++)
        {
            at(copy_index) = *first;
            first++;
        }
        for (; copy_index < count; copy_index++)
        {
            push_back(*first++);
        }
        while (size() > count)
        {
            pop_back();
        }
    }

private:
    t_element * get(unsigned int index);
    t_element * get_mutable_iterator(t_element const * position);
    bool position_valid(t_element const * position) const;
    t_element * collapse(t_element const * first, t_element const * last);

    t_allocator m_allocator;
    t_element * m_data;
    unsigned int m_capacity;
    unsigned int m_count;
};

template<typename t_element, unsigned int k_maximum_count>
class c_cui_static_vector
{
public:
    c_cui_static_vector(void)
    {
        m_count = 0;
    }

    c_cui_static_vector(c_cui_static_vector const & other)
    {
        m_count = 0;
        for (t_element const * element = other.begin(); element != other.end(); ++element)
        {
            push_back(*element);
        }
    }

    ~c_cui_static_vector(void)
    {
        clear();
    }

    c_cui_static_vector & operator=(c_cui_static_vector const & other)
    {
        t_element const * element = other.begin();
        unsigned int other_size = other.size();
        unsigned int overlap_count = int_min(size(), other_size);
        unsigned int copy_index;
        for (copy_index = 0; copy_index < overlap_count; copy_index++)
        {
            at(copy_index) = *element;
            element++;
        }
        for (; copy_index < other_size; copy_index++)
        {
            push_back(*element++);
        }
        while (size() > other_size)
        {
            pop_back();
        }
        return *this;
    }

    t_element * data(void)
    {
        return reinterpret_cast<t_element *>(m_storage);
    }

    t_element const * data(void) const
    {
        return reinterpret_cast<t_element const *>(m_storage);
    }

    unsigned int capacity(void) const
    {
        return k_maximum_count;
    }

    template<typename t_iterator>
    void assign(t_iterator first, t_iterator last)
    {
        assert_decomp(first <= last, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 815);
        unsigned int count = last - first;
        enum { Capacity = k_maximum_count };
        assert_decomp(count <= Capacity, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 819);
        unsigned int copy_count = int_min(size(), count);
        unsigned int copy_index;
        for (copy_index = 0; copy_index < copy_count; copy_index++)
        {
            at(copy_index) = *first;
            first++;
        }
        for (; copy_index < count; copy_index++)
        {
            push_back(*first++);
        }
        while (size() > count)
        {
            pop_back();
        }
    }

    unsigned int size(void) const
    {
        return m_count;
    }

    bool empty(void) const
    {
        return size() == 0;
    }

    bool full(void) const
    {
        return size() == k_maximum_count;
    }

    t_element * begin(void)
    {
        return data();
    }

    t_element const * begin(void) const
    {
        return data();
    }

    t_element * end(void)
    {
        return data() + size();
    }

    t_element const * end(void) const
    {
        return data() + size();
    }

    t_element & operator[](unsigned int index)
    {
        assert_decomp(index < size(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 697);
        return data()[index];
    }

    t_element const & operator[](unsigned int index) const
    {
        assert_decomp(index < size(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 698);
        return data()[index];
    }

    t_element & at(unsigned int index)
    {
        assert_decomp(index < size(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 700);
        return data()[index];
    }

    t_element & front(void)
    {
        assert_decomp(!empty(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 701);
        return *data();
    }

    t_element & back(void)
    {
        assert_decomp(!empty(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 703);
        return *(data() + size() - 1);
    }

    t_element * push_back(void)
    {
        assert_decomp(!full(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 879);
        return get(m_count++);
    }

    void push_back(t_element const & value)
    {
        assert_decomp(!full(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 870);
        new (get(m_count++)) t_element(value);
    }

    void pop_back(void)
    {
        assert_decomp(!empty(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 888);
        unsigned int last_index = m_count - 1;
        m_count--;
        get(last_index)->~t_element();
    }

    t_element * insert(t_element const * position, t_element const & value)
    {
        assert_decomp(iterator_valid(position), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 898);
        assert_decomp(!full(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 899);

        t_element * mutable_position = get_mutable_iterator(position);
        t_element * destination = end();
        for (t_element * source = end() - 1; source >= mutable_position; --source)
        {
            if (destination >= end())
            {
                new (destination--) t_element(*source);
            }
            else
            {
                *destination-- = *source;
            }
        }

        if (destination >= end())
        {
            new (destination) t_element(value);
        }
        else
        {
            *destination = value;
        }

        m_count++;
        return mutable_position;
    }

    void clear(void)
    {
        while (!empty())
        {
            pop_back();
        }
    }

    t_element * erase(t_element const * position)
    {
        assert_decomp(position_valid(position), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 1026);
        return collapse(position, position + 1);
    }

    t_element * erase(t_element const * first, t_element const * last)
    {
        assert_decomp(position_valid(first), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 1036);
        assert_decomp(iterator_valid(last), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 1037);
        assert_decomp(first <= last, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 1038);
        return collapse(first, last);
    }

private:
    t_element * get(unsigned int index)
    {
        return data() + index;
    }

    t_element * get_mutable_iterator(t_element const * position)
    {
        return const_cast<t_element *>(position);
    }

    bool iterator_valid(t_element const * position) const
    {
        return position >= begin() && position <= end();
    }

    bool position_valid(t_element const * position) const
    {
        return position >= begin() && position < end();
    }

    t_element * collapse(t_element const * first, t_element const * last)
    {
        unsigned int count = last - first;
        t_element * destination = get_mutable_iterator(first);
        t_element * result = destination;
        if (count != 0)
        {
            while (last != end())
            {
                *destination++ = *last++;
            }
            while (count != 0)
            {
                pop_back();
                count--;
            }
        }
        return result;
    }

    char m_storage[sizeof(t_element) * k_maximum_count];
    unsigned int m_count;
};

template<typename t_element, unsigned int k_maximum_count>
bool cui_static_vector_push_back(c_cui_static_vector<t_element, k_maximum_count> & vector, t_element const & value)
{
    bool result = false;
    if (!vector.full())
    {
        vector.push_back(value);
        result = true;
    }
    return result;
}

template<typename t_iterator, typename t_value>
t_iterator cui_find(t_iterator first, t_iterator last, t_value const & value)
{
    t_iterator iterator;
    for (iterator = first; iterator != last; ++iterator)
    {
        if (*iterator == value)
        {
            break;
        }
    }
    return iterator;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename t_element>
inline void c_cui_placement_allocator<t_element>::deallocate(t_element * pointer, unsigned int count)
{
}

template<typename t_element, typename t_allocator>
inline c_cui_vector<t_element, t_allocator>::~c_cui_vector()
{
    clear();
    if (m_data != 0)
    {
        m_allocator.deallocate(m_data, m_capacity);
    }
}

template<typename t_element, typename t_allocator>
inline unsigned int c_cui_vector<t_element, t_allocator>::capacity() const
{
    return m_capacity;
}

template<typename t_element, typename t_allocator>
inline unsigned int c_cui_vector<t_element, t_allocator>::size() const
{
    return m_count;
}

template<typename t_element, typename t_allocator>
inline bool c_cui_vector<t_element, t_allocator>::empty() const
{
    return size() == 0;
}

template<typename t_element, typename t_allocator>
inline bool c_cui_vector<t_element, t_allocator>::full() const
{
    return size() == capacity();
}

template<typename t_element, typename t_allocator>
inline t_element * c_cui_vector<t_element, t_allocator>::data()
{
    return m_data;
}

template<typename t_element, typename t_allocator>
inline t_element const * c_cui_vector<t_element, t_allocator>::data() const
{
    return m_data;
}

template<typename t_element, typename t_allocator>
inline t_element * c_cui_vector<t_element, t_allocator>::begin()
{
    return data();
}

template<typename t_element, typename t_allocator>
inline t_element const * c_cui_vector<t_element, t_allocator>::begin() const
{
    return data();
}

template<typename t_element, typename t_allocator>
inline t_element * c_cui_vector<t_element, t_allocator>::end()
{
    return data() + size();
}

template<typename t_element, typename t_allocator>
inline t_element const * c_cui_vector<t_element, t_allocator>::end() const
{
    return data() + size();
}

template<typename t_element, typename t_allocator>
inline void c_cui_vector<t_element, t_allocator>::push_back(t_element const & value)
{
    assert_decomp(!full(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 406);
    new (get(m_count++)) t_element(value);
}

template<typename t_element, typename t_allocator>
inline void c_cui_vector<t_element, t_allocator>::pop_back()
{
    assert_decomp(!empty(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 424);
    unsigned int last_index = m_count - 1;
    m_count--;
    get(last_index)->~t_element();
}

template<typename t_element, typename t_allocator>
inline void c_cui_vector<t_element, t_allocator>::clear()
{
    while (!empty())
    {
        pop_back();
    }
}

template<typename t_element, typename t_allocator>
inline t_element * c_cui_vector<t_element, t_allocator>::erase(t_element const * position)
{
    assert_decomp(position_valid(position), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_vector.h", 562);
    return collapse(position, position + 1);
}

template<typename t_element, typename t_allocator>
inline t_element * c_cui_vector<t_element, t_allocator>::get(unsigned int index)
{
    return data() + index;
}

template<typename t_element, typename t_allocator>
inline t_element * c_cui_vector<t_element, t_allocator>::get_mutable_iterator(t_element const * position)
{
    return const_cast<t_element *>(position);
}

template<typename t_element, typename t_allocator>
inline bool c_cui_vector<t_element, t_allocator>::position_valid(t_element const * position) const
{
    return position >= begin() && position < end();
}

template<typename t_element, typename t_allocator>
inline t_element * c_cui_vector<t_element, t_allocator>::collapse(t_element const * first, t_element const * last)
{
    unsigned int count = last - first;
    t_element * destination = get_mutable_iterator(first);
    t_element * result = destination;
    if (count != 0)
    {
        while (last != end())
        {
            *destination++ = *last++;
        }
        while (count != 0)
        {
            pop_back();
            count--;
        }
    }
    return result;
}

template<typename t_element, typename t_allocator>
bool cui_vector_push_back(c_cui_vector<t_element, t_allocator> & vector, t_element const & value)
{
    bool result = false;
    if (!vector.full())
    {
        vector.push_back(value);
        result = true;
    }
    return result;
}

#endif // __CUI_VECTOR_H__
