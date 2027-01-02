#pragma once
#ifdef HK_XMLPACKFILEREADER_INTERNAL
class hkXmlPackfileUpdateTracker : public hkPackfileObjectUpdateTracker
{
public:
    hkXmlPackfileUpdateTracker(hkPackfileData * data, hkRefPtr<hkChainedClassNameRegistry> & packfileClassRegistry);

    virtual void replaceObject(void * oldObject, void * newObject, hkClass const * newClass);
    virtual void removeFinish(void * object);

    void setDirty();
    int isDirty();
    int addPendingValue(void * loc, int nextIndex);
    void realizePendingPointer(void * obj, int index);
    void fixAndTrackVariantAndHomogeneousClasses(
        hkArray<hkVariant> & objects,
        hkPointerMap<void const *, hkClass const *> const & objectToClassMap);

private:
    void setVariantClassPointers(
        hkVariant * variants,
        int numVariants,
        hkPointerMap<void const *, hkClass const *> const & objectToClassMap);

    void retrackVariantAndHomogeneousClasses(
        void * object,
        hkClass const & klass,
        hkPointerMap<void const *, hkClass const *> const & objectToClassMap,
        int count);

    int m_dirty;
    hkRefPtr<hkChainedClassNameRegistry> & m_packfileClassRegistry;
};

#endif
