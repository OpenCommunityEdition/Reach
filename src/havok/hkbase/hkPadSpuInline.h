#pragma once

#include "havok/hkbase/hkMemoryRouter.h"

template<typename T>
inline hkPadSpu<T>::hkPadSpu(T value) : m_value(value)
{
}

template<typename T>
inline hkPadSpu<T>::operator T() const
{
    return val();
}

template<typename T>
inline T hkPadSpu<T>::operator->() const
{
    return m_value;
}
