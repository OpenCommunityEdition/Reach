#pragma once
#ifndef __HKPCOLLISIONQUERYJOBS_H__
#define __HKPCOLLISIONQUERYJOBS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpPairLinearCastJob
{
public:
    void setRunsOnSpuOrPpu();
};

class hkpWorldLinearCastJob
{
public:
    void setRunsOnSpuOrPpu();
};

class hkpPairGetClosestPointsJob
{
public:
    void setRunsOnSpuOrPpu();
};

class hkpWorldGetClosestPointsJob
{
public:
    void setRunsOnSpuOrPpu();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONQUERYJOBS_H__

