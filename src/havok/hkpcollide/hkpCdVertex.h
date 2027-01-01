#pragma once

#include "havok/hkbase/hkVector4.h"

class hkpCdVertex : public hkVector4
{
public:
    int getId() const;
    hkpCdVertex & operator=(hkpCdVertex const & other);
};
