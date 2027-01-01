#pragma once
#ifndef __HKLOADER_H__
#define __HKLOADER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"

class hkRootLevelContainer;
class hkPackfileData;
class hkStreamReader;
class hkTypeInfoRegistry;

extern hkClass const hkRootLevelContainerClass;

class hkLoader : public hkReferencedObject
{
public:
    friend class hkpHavokSnapshot;
    hkLoader() {}
    static void operator delete(void * p)
    {
        hkReferencedObject * b = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags);
    }
    virtual ~hkLoader();
    virtual hkRootLevelContainer * load(char const * filename);
    virtual hkRootLevelContainer * load(hkStreamReader * reader);
    virtual hkRootLevelContainer * load(char const * filename, hkTypeInfoRegistry * registry);
    virtual hkRootLevelContainer * load(hkStreamReader * reader, hkTypeInfoRegistry * registry);
    virtual void * load(char const * filename, hkClass const & expectedClass);
    virtual void * load(hkStreamReader * reader, hkClass const & expectedClass);
    virtual void * load(char const * filename, hkClass const & expectedClass, hkTypeInfoRegistry * registry);
    virtual void * load(hkStreamReader * reader, hkClass const & expectedClass, hkTypeInfoRegistry * registry);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

private:
    hkArray<hkPackfileData *> m_loadedData;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKLOADER_H__

