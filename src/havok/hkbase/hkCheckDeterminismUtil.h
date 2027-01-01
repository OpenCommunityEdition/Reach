#pragma once

/* ---------- definitions */

class hkCheckDeterminismUtil
{
public:
    template<typename T>
    static void checkMt(int id, T const & value);

    template<typename T>
    static void checkMtCrc(int id, T const * data, int count);
};
