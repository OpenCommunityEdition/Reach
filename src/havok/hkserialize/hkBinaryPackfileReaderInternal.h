#pragma once
#ifndef __HKBINARYPACKFILEREADERINTERNAL_H__
#define __HKBINARYPACKFILEREADERINTERNAL_H__

#ifdef HK_BINARY_PACKFILE_READER_INTERNAL

namespace
{
    void resurrectVariantClassPointers(void * objP, hkClass const & klass, hkPointerMap<void const *, hkClass const *> const & map, int numElements);
    void setVariantClassPointers(hkVariant * variants, int numVariants, hkPointerMap<void const *, hkClass const *> const & map);

    class PackfileObjectsCollector : public hkObjectInspector::ObjectListener
    {
    public:
        enum Flags
        {
            SEEN = 1,
            DONE = 2
        };

        PackfileObjectsCollector(hkArray<hkVariant> & objectsOut, hkPointerMap<void const *, hkClass const *> const & finishMap, int fileVersion, char const * contentsVersion, hkPointerMap<hkClass const *, int> & classesDone)
            : m_objectsOut(objectsOut)
            , m_finishMap(finishMap)
            , m_fileVersion(fileVersion)
            , m_contentsVersion(contentsVersion)
            , m_classesDone(classesDone)
        {
        }

        virtual hkResult objectCallback(void const * objP, hkClass const & klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & containedPointers);

        hkArray<hkVariant> & m_objectsOut;
        hkPointerMap<void const *, hkClass const *> const & m_finishMap;
        hkPointerMap<void const *, Flags> m_seenObjects;
        int m_fileVersion;
        char const * m_contentsVersion;
        hkPointerMap<hkClass const *, int> & m_classesDone;
    };

    class PackfilePointersMapListener : public hkObjectInspector::ObjectListener
    {
    public:
        enum Flags
        {
            SEEN = 1,
            DONE = 2
        };

        PackfilePointersMapListener(hkPackfileObjectUpdateTracker & tracker, hkClassNameRegistry const & classReg, int fileVersion, char const * contentsVersion, hkPointerMap<hkClass const *, int> & classesDone)
            : m_tracker(tracker)
            , m_classReg(classReg)
            , m_fileVersion(fileVersion)
            , m_contentsVersion(contentsVersion)
            , m_classesDone(classesDone)
        {
        }

        virtual hkResult objectCallback(void const * objP, hkClass const & klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & containedPointers);

    private:
        void updateClassPointers(hkObjectInspector::Pointer & p);

        hkPackfileObjectUpdateTracker & m_tracker;
        hkClassNameRegistry const & m_classReg;
        int m_fileVersion;
        char const * m_contentsVersion;
        hkPointerMap<hkClass const *, int> & m_classesDone;
        hkPointerMap<void const *, Flags> m_seenObjects;
    };

    class PackfileCstringListener : public hkObjectInspector::ObjectListener
    {
    public:
        enum Flags
        {
            SEEN = 1,
            DONE = 2
        };

        PackfileCstringListener(hkPackfileObjectUpdateTracker & tracker, hkClassNameRegistry const & classReg)
            : m_tracker(tracker)
            , m_classReg(classReg)
        {
        }

        virtual hkResult objectCallback(void const * objP, hkClass const & klass, hkArray<hkObjectInspector::Pointer, hkContainerTempAllocator> & containedPointers);

    private:
        void checkAndReallocateCstrings(char ** strings, int numElements);
        void updateObjectCstrings(void * objP, hkClass const & klass, int numElements);

        hkPackfileObjectUpdateTracker & m_tracker;
        hkClassNameRegistry const & m_classReg;
        hkPointerMap<void const *, Flags> m_seenObjects;
    };

    class hkContentsUpdateTracker : public hkPackfileObjectUpdateTracker
    {
    public:
        hkContentsUpdateTracker(hkPackfileData * data, hkArray<hkVariant> & objects, hkRefPtr<hkChainedClassNameRegistry> & packfileClassRegistry);
        virtual void replaceObject(void * oldObject, void * newObject, hkClass const * newClass);
        virtual void removeFinish(void * object);
        void setDirty();
        int isDirty() { return m_dirty; }

    private:
        void retrackVariantAndHomogeneousClasses(void * objP, hkClass const & klass, int numElements);
        void retrackVariantClassPointers(hkVariant * variants, int numVariants);

        int m_dirty;
        hkRefPtr<hkChainedClassNameRegistry> & m_packfileClassRegistry;
    };

    class ClassUpdateTracker : public hkObjectUpdateTracker
    {
    public:
        ClassUpdateTracker(hkPackfileData * data)
            : m_data(data)
            , m_copy(HK_NULL)
        {
        }

        virtual void addAllocation(void * p);
        virtual void addChunk(void * p, int bytes, HK_MEMORY_CLASS memoryClass);
        virtual void objectPointedBy(void * obj, void * loc);
        virtual void replaceObject(void * oldObject, void * newObject, hkClass const * newClass);
        virtual void addFinish(void * newObject, char const * className) {}
        virtual void removeFinish(void * object) {}

        hkPackfileData * m_data;
        void * m_copy;
        int m_copySize;
        hkSerializeMultiMap<void *, void *> m_pointers;
    };
}

#endif // HK_BINARY_PACKFILE_READER_INTERNAL
#endif // __HKBINARYPACKFILEREADERINTERNAL_H__
