#pragma once
#ifndef __HKTREEBUNDLERAYCASTUTILINTERNAL_H__
#define __HKTREEBUNDLERAYCASTUTILINTERNAL_H__

#ifdef HK_TREE_BUNDLE_RAYCAST_UTIL_INTERNAL

struct int4
{
    int4()
    {
        for (int i = 0; i < 4; i++)
        {
            m_data[i] = 0;
        }
        m_counter = 0;
    }

    bool isFull() const
    {
        return m_counter >= 4;
    }

    int getSize() const
    {
        return m_counter;
    }

    int & operator[](int i)
    {
        return m_data[i];
    }

    int const & operator[](int i) const
    {
        return m_data[i];
    }

    void pushBack(int a)
    {
#line 45
        HK_ASSERT(0x33218a4c, m_counter < 4);
        m_data[m_counter] = a;
        m_counter++;
    }

    int m_data[4];
    int m_counter;
};

#endif // HK_TREE_BUNDLE_RAYCAST_UTIL_INTERNAL

#endif // __HKTREEBUNDLERAYCASTUTILINTERNAL_H__
