#pragma once
#ifndef __HKVERSIONREPORTER_H__
#define __HKVERSIONREPORTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkStreamWriter.h"

class hkVersionReporter
{
public:
    static int m_protocolMinimumCompatible;
    static int m_protocolVersion;

    static hkResult sendVersionInformation(hkStreamWriter * writer);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVERSIONREPORTER_H__

