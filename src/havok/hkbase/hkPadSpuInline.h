#pragma once

#include "havok/hkbase/hkMemoryRouter.h"

template<typename T>
inline hkPadSpu<T>::operator T() const
{
    return val();
}
