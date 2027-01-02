#pragma once
#ifndef __HKTAGFILEWRITER_H__
#define __HKTAGFILEWRITER_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkserialize/hkDataObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkStreamWriter;

class hkTagfileWriter : public hkReferencedObject
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    public:
        virtual hkDataObject addDataObjectCallback(hkDataObject const & obj) = 0;
    };

    virtual hkResult save(hkDataObject const & obj, hkStreamWriter * stream, AddDataObjectListener * listener) = 0;
};

class hkBinaryTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(hkDataObject const & obj, hkStreamWriter * stream, AddDataObjectListener * listener);
};

class hkTextTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(hkDataObject const & obj, hkStreamWriter * stream, AddDataObjectListener * listener);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKTAGFILEWRITER_H__
