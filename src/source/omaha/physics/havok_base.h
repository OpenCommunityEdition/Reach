#pragma once
#ifndef __HAVOK_BASE_H__
#define __HAVOK_BASE_H__

/* ---------- headers */

/* ---------- constants */

#define HK_ASSERT(ID, EXPRESSION) \
    do \
    { \
        if (!(EXPRESSION)) \
        { \
            if (hkError::getInstance().message(hkError::MESSAGE_ASSERT, ID, #EXPRESSION, HK_FILE, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

#define HK_ASSERT2(ID, EXPRESSION, TEXT) \
    do \
    { \
        if (!(EXPRESSION)) \
        { \
            char assert_buffer[512]; \
            hkErrStream assert_stream(assert_buffer, sizeof(assert_buffer)); \
            assert_stream << #EXPRESSION << "\n"; \
            assert_stream << TEXT; \
            if (hkError::getInstance().message(hkError::MESSAGE_ASSERT, ID, assert_buffer, HK_FILE, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

/* ---------- definitions */

#include <vectorintrinsics.h>

class __declspec(align(16)) hkVector4
{
public:
    hkVector4(void);
    float & operator()(int i);
    void set(float x, float y, float z, float w);
    float const & operator()(int i) const;
    void operator=(hkVector4 const & other);
    __vector4 & getQuad(void);
    __vector4 const & getQuad(void) const;
    void setZero4(void);
    void setAll(class hkSimdReal const & a);
    void setAdd4(hkVector4 const & a, hkVector4 const & b);
    void setSub4(hkVector4 const & a, hkVector4 const & b);
    void setNeg4(hkVector4 const & a);
    void add4(hkVector4 const & a);
    void mul4(class hkSimdReal const & a);
    void setMul4(hkVector4 const & a, hkVector4 const & b);
    void setMul4(class hkSimdReal const & s, hkVector4 const & v);
    void addMul4(hkVector4 const & a, hkVector4 const & b);
    void addMul4(class hkSimdReal const & s, hkVector4 const & b);
    void setAddMul4(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c);
    void subMul4(class hkSimdReal const & s, hkVector4 const & b);
    void setCross(hkVector4 const & a, hkVector4 const & b);
    void setXYZW(hkVector4 const & xyz, hkVector4 const & w);
    void setBroadcast(hkVector4 const & v, int i);
    void broadcast(int i);
    void setRotatedDir(class hkQuaternion const & q, hkVector4 const & v);
    class hkSimdReal getSimdAt(int i) const;
    class hkSimdReal dot3(hkVector4 const & a) const;
    class hkSimdReal dot4(hkVector4 const & a) const;
    class hkSimdReal length3(void) const;
    class hkSimdReal lengthSquared3(void) const;
    class hkSimdReal lengthInverse3(void) const;
    void setAll(float value);
    void normalize4(void);
    void mul4(hkVector4 const & v);
    void setInterpolate4(hkVector4 const & a, hkVector4 const & b, hkSimdReal const & t);
    void normalize3(void);
    class hkVector4Comparison compareLessThan4(hkVector4 const & a) const;

    float m_quad[4];
};

class hkSphere
{
public:
    hkSphere(hkVector4 const & center, float radius);

private:
    hkVector4 m_center_and_radius;
};

class hkStreamWriter;
class hkClass;
class hkStatisticsCollector;
class hkFinishLoadedObjectFlag;

class hkBaseObject
{
public:
    virtual ~hkBaseObject(void);
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject(void);
    hkReferencedObject(hkFinishLoadedObjectFlag flag);
    virtual ~hkReferencedObject(void);
    virtual hkClass const * getClassType(void) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    int getReferenceCount(void) const;
    void addReference(void) const;
    void removeReference(void) const;
    static void operator delete(void * pointer);
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkOstream : public hkReferencedObject
{
public:
    virtual ~hkOstream(void);
    hkOstream & operator<<(char const * string);
    hkOstream & operator<<(int value);

protected:
    hkStreamWriter * m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void * buffer, int buffer_size);
    virtual ~hkErrStream(void);
};

class hkBool
{
public:
    hkBool(void) {}
    hkBool(bool b);
    operator bool(void) const;
    hkBool & operator=(bool b);
    hkBool operator==(bool b) const;

private:
    char m_bool;
};

template<typename t_type>
class hkSingleton
{
public:
    static t_type & getInstance(void);

protected:
    hkSingleton(void)
    {
    }
};

class hkError : public hkReferencedObject, public hkSingleton<hkError>
{
public:
    enum Message
    {
        MESSAGE_REPORT = 0,
        MESSAGE_WARNING,
        MESSAGE_ASSERT,
        MESSAGE_ERROR
    };

    hkError(void);
    virtual int message(Message message, int id, char const * description, char const * file, int line) = 0;
    virtual void setEnabled(int id, hkBool enabled) = 0;
    virtual hkBool isEnabled(int id) = 0;
    virtual void enableAll(void) = 0;
    virtual void sectionBegin(int id, char const * sectionName)
    {
    }
    virtual void sectionEnd(void)
    {
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator(void);
    virtual void * blockAlloc(int size) = 0;
    virtual void blockFree(void * pointer, int size) = 0;
    virtual void * bufAlloc(int & size) = 0;
    virtual void bufFree(void * pointer, int count, int element_size) = 0;
    virtual void * bufRealloc(void * pold, int oldNumBytes, int & reqNumBytesInOut) = 0;
    virtual void blockAllocBatch(void ** ptrsOut, int numPtrs, int blockSize) = 0;
    virtual void blockFreeBatch(void ** ptrsIn, int numPtrs, int blockSize) = 0;
    virtual void getMemoryStatistics(void * u) = 0;
    virtual bool canAllocTotal(int numBytes) = 0;
};

struct hkContainerHeapAllocator
{
    hkMemoryAllocator & get(void * container);
};

class hkMemoryRouter
{
public:
    hkMemoryRouter(void);
    ~hkMemoryRouter(void);
    static hkMemoryRouter * getInstancePtr(void);
    static void replaceInstance(hkMemoryRouter * router);
    static hkMemoryRouter & getInstance(void);
    hkMemoryAllocator & heap(void);

private:
    unsigned long m_storage[9];
};

template<int k_value>
struct hkTraitBool
{
    enum { value = k_value };
};

class hkArrayUtil
{
public:
    template<typename t_type>
    static void destruct(t_type * elements, int count, hkTraitBool<0> is_pod)
    {
        for (int i = 0; i < count; i++)
        {
            elements[i].~t_type();
        }
    }
};

#pragma push_macro("HK_FILE")
#undef HK_FILE
#define HK_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Container/Array/hkArray.inl"

template<typename t_type>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    hkArrayBase(t_type * data, int size, int capacity) :
        m_data(data),
        m_size(size),
        m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG)
    {
#line 181
        HK_ASSERT2(0x23483be5, size >= 0 && capacity >= 0, "Array size and capacity must be non-negative.");
        HK_ASSERT2(0x4234325a, size <= capacity, "The size must be consistent with the capacity as memory will not be allocated in constructor. Use 'setSize' to allocate memory if inplace capacity too small.");
    }

    ~hkArrayBase(void)
    {
#line 188
        HK_ASSERT2(0x1129f768, m_size==0, "Array elements not destructed");
        HK_ASSERT2(0x1129f769, m_capacityAndFlags&DONT_DEALLOCATE_FLAG, "Array memory not freed");
    }

    t_type & operator[](int i)
    {
#line 14
        HK_ASSERT(0x394e9c6c, i >= 0 && i < m_size);
        return m_data[i];
    }

    t_type const & operator[](int i) const;

    int getSize(void) const
    {
        return m_size;
    }

    int getCapacity(void) const
    {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    void clear(void)
    {
        hkArrayUtil::destruct(m_data, m_size, hkTraitBool<0>());
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator & allocator)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            allocator.bufFree(m_data, getCapacity(), sizeof(t_type));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    t_type * m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename t_type, typename t_allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<t_type>
{
public:
    hkArray(void);
    hkArray(t_type * data, int size, int capacity) :
        hkArrayBase<t_type>(data, size, capacity)
    {
    }

    ~hkArray(void)
    {
        clearAndDeallocate();
    }

    void pushBack(t_type const & element);
    void clearAndDeallocate(void)
    {
        this->_clearAndDeallocate(t_allocator().get(this));
    }
};

template<typename t_type, unsigned int k_capacity, typename t_allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<t_type, t_allocator>
{
public:
    hkInplaceArray(int size = 0) :
        hkArray<t_type, t_allocator>(m_storage, size, k_capacity)
    {
    }

    ~hkInplaceArray(void)
    {
    }

private:
    t_type m_storage[k_capacity];
};

#pragma pop_macro("HK_FILE")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("HK_FILE")
#undef HK_FILE
#define HK_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Container/Array/hkArray.inl"
template<typename t_type>
inline t_type const & hkArrayBase<t_type>::operator[](int i) const
{
    if (i < 0 || i >= m_size)
    {
        if (hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT,
            0x264718F3,
            "i >= 0 && i < m_size",
            HK_FILE,
            21))
        {
            __debugbreak();
        }
    }
    return m_data[i];
}
#pragma pop_macro("HK_FILE")

#endif // __HAVOK_BASE_H__
