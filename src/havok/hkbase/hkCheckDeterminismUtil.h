#pragma once

/* ---------- definitions */

class hkCheckDeterminismUtil
{
public:
    template<typename T>
    static void checkMt(int id, T const & value);
};
