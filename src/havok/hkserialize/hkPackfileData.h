#pragma once
#ifndef __HKPACKFILEDATA_H__
#define __HKPACKFILEDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkStringMap.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkserialize/hkResource.h"

enum HK_MEMORY_CLASS;
class hkClassNameRegistry;
class hkTypeInfo;

class hkPackfileData : public hkResource
{
public:
    struct Chunk
    {
        Chunk() {}
        Chunk(void * p, int n, HK_MEMORY_CLASS c) : m_data(p), m_size(n), m_class(c) {}
        void * m_data;
        int m_size;
        HK_MEMORY_CLASS m_class;
    };

    hkPackfileData();
    virtual ~hkPackfileData();
    virtual void callDestructors();
    void setName(char const * name);
    void addExport(char const * name, void * data);
    void removeExport(void * data);
    void addImport(char const * name, void ** location);
    void removeImport(void ** location);
    int finishedObjects() const;
    void setContentsWithName(void * topLevelObject, char const * typeName);
    void setPackfileClassNameRegistry(hkClassNameRegistry const * registry);
    void addAllocation(void * p) { m_memory.pushBack(p); }
    bool isDirty() const { return m_topLevelObject || m_memory.getSize() > 0 || m_chunks.getSize() > 0 || m_exports.getSize() > 0 || m_imports.getSize() > 0; }
    void addChunk(void * p, int bytes, HK_MEMORY_CLASS memoryClass) { m_chunks.pushBack(Chunk(p, bytes, memoryClass)); }
    void trackObject(void * obj, char const * typeName) { m_trackedObjects.insert(obj, typeName); }
    void disableDestructors() { m_destructorsEnabled = 0; }
    virtual char const * getName() const { return m_topLevelClassName; }
    virtual void getImportsExports(hkArray<Import> & imports, hkArray<Export> & exports) const;
    virtual void * getContentsPointer(char const * typeName, hkTypeInfoRegistry const * registry) const;
    virtual char const * getContentsTypeName() const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

private:
    friend class hkPackfileObjectUpdateTracker;
    friend class Copier;
    friend class hkBinaryPackfileReader;
    typedef hkPointerMap<void *, char const *> ObjectMap;

    void * m_topLevelObject;
    char const * m_topLevelClassName;
    hkPointerMap<void *, char const *> m_trackedObjects;
    mutable hkStringMap<hkTypeInfo const *> m_typeInfos;
    hkRefPtr<hkClassNameRegistry const> m_packfileClassRegistry;
    int m_destructorsEnabled;
    hkArray<void *> m_memory;
    hkArray<Chunk> m_chunks;
    hkArray<Export> m_exports;
    hkArray<Import> m_imports;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPACKFILEDATA_H__

