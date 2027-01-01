#pragma once
#ifndef __HKPHAVOKSNAPSHOT_H__
#define __HKPHAVOKSNAPSHOT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkserialize/hkStructureLayout.h"
#include "havok/hkserialize/hkPackfileWriter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkpWorld;
class hkStreamWriter;
class hkStreamReader;
class hkpPhysicsData;
class hkPackfileData;
class hkClass;

class hkpHavokSnapshot
{
public:
    class ConvertListener : public hkPackfileWriter::AddObjectListener
    {
    public:
        virtual ~ConvertListener();
        virtual void addObjectCallback(void const * & object, hkClass const * & klass);
        hkArray<hkReferencedObject *> m_objects;
    };

    static hkpPhysicsData * load(hkStreamReader * reader, hkPackfileData ** allocatedData);
    static hkBool save(hkpWorld const * world, hkStreamWriter * writer, hkBool binary, hkStructureLayout::LayoutRules const * layout, bool saveContactPoints = false);
    static hkBool save(hkpPhysicsData const * data, hkStreamWriter * writer, hkBool binary, hkStructureLayout::LayoutRules const * layout = HK_NULL);
    static hkBool saveUnderRootLevel(void const * data, hkClass const & klass, hkStreamWriter * writer, hkBool binary, hkStructureLayout::LayoutRules const * layout = HK_NULL);
    static hkBool save(void const * data, hkClass const & klass, hkStreamWriter * writer, hkBool binary, hkStructureLayout::LayoutRules const * layout = HK_NULL, hkPackfileWriter::AddObjectListener * userListener = HK_NULL);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPHAVOKSNAPSHOT_H__

