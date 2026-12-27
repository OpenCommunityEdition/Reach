#pragma once
#ifndef __HAVOK_BLAM_MEMORY_SYSTEM_H__
#define __HAVOK_BLAM_MEMORY_SYSTEM_H__

/* ---------- headers */

/* ---------- constants */

#define HK_NULL 0

enum
{
    HAVOK_MEMORY_HEAP_SIZE = 3670016,
    HAVOK_MEMORY_OVERFLOW_SIZE = 819200,
    HAVOK_MEMORY_SOLVER_SIZE = 409600,
    HAVOK_MEMORY_STACK_SIZE = 204800,
};

/* ---------- definitions */

typedef unsigned char hkUint8;
typedef signed char hkInt8;
typedef unsigned short hkUint16;
typedef short hkInt16;

class hkBool
{
public:
    inline hkBool()
    {
    }

    inline hkBool(bool b)
        : m_bool(b)
    {
    }

    inline operator bool() const
    {
        return m_bool;
    }

private:
    bool m_bool;
};

template<bool N>
struct hkTraitBool
{
    typedef hkTraitBool<N> type;
};

template<typename T>
struct hkIsPodType : public hkTraitBool<false>
{
};

template<>
struct hkIsPodType<unsigned char> : public hkTraitBool<true>
{
};

template<typename T>
struct hkIsPodType<T *> : public hkTraitBool<true>
{
};

enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1,
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;
    mutable signed short m_referenceCount;
};

template<typename T>
class hkSingleton
{
public:
    static T & getInstance();
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream(hkStreamWriter * sw);
    virtual ~hkOstream();
    hkOstream & operator<<(char const * s);

protected:
    hkStreamWriter * m_writer;
    hkBool m_isOk;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void * mem, int memSize);
    virtual ~hkErrStream();
};

class hkError : public hkReferencedObject
{
public:
    enum Message
    {
        MESSAGE_REPORT,
        MESSAGE_WARNING,
        MESSAGE_ASSERT,
        MESSAGE_ERROR
    };

    virtual ~hkError();
    virtual void setEnabled(int id, hkBool enabled) = 0;
    virtual hkBool isEnabled(int id) const = 0;
    virtual int message(Message m, int id, char const * description, char const * file, int line) = 0;
};

#define HK_ASSERT2(id, cond, msg) \
    do { \
        if (!(cond)) \
        { \
            char buf[512]; \
            hkErrStream ostr(buf, sizeof(buf)); \
            ostr << #cond << "\n"; \
            ostr << msg; \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, buf, __FILE_HAVOK__, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    inline hkFlags(STORAGE f = 0)
        : m_storage(f)
    {
    }

    inline STORAGE get(int mask) const
    {
        return m_storage & mask;
    }

private:
    STORAGE m_storage;
};

class hkMemoryAllocator
{
public:
    struct MemoryStatistics;

    static inline void operator delete(void * p);

    hkMemoryAllocator();
    virtual ~hkMemoryAllocator();
    virtual void * blockAlloc(int numBytes) = 0;
    virtual void blockFree(void * p, int numBytes) = 0;
    virtual void * bufAlloc(int & reqNumBytesInOut, int elemSize);
    virtual void bufFree(void * p, int currentNumBytes, int elemSize);
    virtual void * bufRealloc(void * pold, int oldNumBytes, int & reqNumBytesInOut, int elemSize);
    virtual void blockAllocBatch(void ** ptrsOut, int numPtrs, int blockSize);
    virtual void blockFreeBatch(void ** ptrsIn, int numPtrs, int blockSize);
    virtual bool canAllocSingleBlock(int numBytes);
    virtual bool canAllocTotal(int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & u) = 0;
    virtual int getAllocatedSize(void const * obj, int nbytes) = 0;
    virtual void resetPeakMemoryStatistics();
};

struct hkStackMemory
{
    void initMemory(void * ptr, int size);

    char * m_start;
    char * m_next;
    char * m_end;
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter & getInstance();

    hkMemoryRouter();
    ~hkMemoryRouter();

    inline hkStackMemory & stack()
    {
        return m_stack;
    }

    inline void setTemp(hkMemoryAllocator * a)
    {
        m_temp = a;
    }

    inline void setHeap(hkMemoryAllocator * a)
    {
        m_heap = a;
    }

    inline void setDebug(hkMemoryAllocator * a)
    {
        m_debug = a;
    }

    inline void setSolver(hkMemoryAllocator * a)
    {
        m_solver = a;
    }

    inline void setGlobal(hkMemoryAllocator * a)
    {
        m_global = a;
    }

    inline hkMemoryAllocator & debug()
    {
        return *m_debug;
    }

    hkStackMemory m_stack;
    hkMemoryAllocator * m_temp;
    hkMemoryAllocator * m_heap;
    hkMemoryAllocator * m_debug;
    hkMemoryAllocator * m_solver;
    hkMemoryAllocator * m_global;
    void * m_userData;
};

struct hkContainerDebugAllocator
{
    inline hkMemoryAllocator & get(void * p)
    {
        return hkMemoryRouter::getInstance().debug();
    }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator & alloc, void * array, int reqElemSize);

    template<typename T>
    static void constructWithCopy(T * p, int numElem, T const & t, hkTraitBool<true>)
    {
        for (int i = 0; i < numElem; ++i)
        {
            p[i] = t;
        }
    }

    template<typename T>
    static void destruct(T * p, int numElem, hkTraitBool<true>)
    {
    }
};

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Container/Array/hkArray.inl"

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        FLAG_MASK = 0xC0000000,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    inline hkArrayBase()
        : m_data(HK_NULL)
        , m_size(0)
        , m_capacityAndFlags(DONT_DEALLOCATE_FLAG)
    {
    }

    inline ~hkArrayBase()
    {
#line 188
        HK_ASSERT2(0x1129f768, m_size==0, "Array elements not destructed");
        HK_ASSERT2(0x1129f769, m_capacityAndFlags&DONT_DEALLOCATE_FLAG, "Array memory not freed");
    }

    inline int getCapacity() const
    {
        return (m_capacityAndFlags & CAPACITY_MASK);
    }

    inline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    inline void _clearAndDeallocate(hkMemoryAllocator & alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity(), sizeof(T));
        }
        m_data = HK_NULL;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    inline void _pushBack(hkMemoryAllocator & alloc, T const & t)
    {
        if (m_size == getCapacity())
        {
#line 293
            HK_ASSERT2(0x76e453e4, ! ( ( &t >= m_data ) && ( &t < (m_data + m_size) ) ), "hkArrayBase::pushBack can't push back element of same array during resize");
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }

    T * m_data;
    int m_size;
    int m_capacityAndFlags;
};

#pragma pop_macro("__FILE_HAVOK__")

template<typename T, typename Allocator = hkContainerDebugAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    inline hkArray()
    {
    }

    inline ~hkArray()
    {
        clearAndDeallocate();
    }

    inline void clearAndDeallocate()
    {
        hkArrayBase<T>::_clearAndDeallocate(Allocator().get(this));
    }

    inline void pushBack(T const & t)
    {
        hkArrayBase<T>::_pushBack(Allocator().get(this), t);
    }
};

class hkMemoryBlockServer
{
public:
    static inline void operator delete(void * p) {}

    virtual ~hkMemoryBlockServer() {}
    virtual unsigned int getMinAllocSize() = 0;
    virtual void * allocate(unsigned int size, unsigned int & allocatedSize) = 0;
    virtual void free(void * data, unsigned int size) = 0;
    virtual bool resize(void * data, unsigned int oldSize, unsigned int newSize, unsigned int & newSizeOut) = 0;
    virtual unsigned int getTotalAvailableMemory() = 0;
    virtual unsigned int getMemoryLimit() = 0;
    virtual bool setMemoryLimit(unsigned int size) = 0;
    virtual void * criticalAlloc(unsigned int size, unsigned int & allocatedSize) = 0;
    virtual void criticalFree(void * data, unsigned int size) = 0;
    virtual bool canAllocate(unsigned int size) = 0;
};

class hkSystemMemoryBlockServer : public hkMemoryBlockServer
{
public:
    hkSystemMemoryBlockServer(hkMemoryAllocator * allocator, unsigned int minAllocSize);
    virtual unsigned int getMinAllocSize();
    virtual void * allocate(unsigned int size, unsigned int & allocatedSize);
    virtual void free(void * data, unsigned int size);
    virtual bool resize(void * data, unsigned int oldSize, unsigned int newSize, unsigned int & newSizeOut);
    virtual unsigned int getTotalAvailableMemory();
    virtual unsigned int getMemoryLimit();
    virtual bool setMemoryLimit(unsigned int size);
    virtual void * criticalAlloc(unsigned int size, unsigned int & allocatedSize);
    virtual void criticalFree(void * data, unsigned int size);
    virtual bool canAllocate(unsigned int size);

    unsigned int m_minAllocSize;
    unsigned int m_reserved[3];
};

class hkFreeListAllocator : public hkMemoryAllocator
{
public:
    hkFreeListAllocator(hkMemoryBlockServer * server);
    virtual ~hkFreeListAllocator();
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & u);
    virtual int getAllocatedSize(void const * obj, int nbytes);
    virtual void freeListSlot13();
    virtual void freeListSlot14();
    virtual void freeListSlot15();
    virtual void freeListSlot16();
    virtual void freeListSlot17();
    virtual void freeListSlot18();
    virtual void setSoftLimit(int limit);
    virtual int getSoftLimit();
    virtual void freeListSlot21();
    virtual void freeListSlot22();
    virtual hkResult walkMemory(void (*callback)(void *, unsigned int, hkBool, int, void *), void * userData);

    unsigned char m_storage[2720 - sizeof(void *)];
};

class hkThreadMemory : public hkMemoryAllocator
{
public:
    static inline void operator delete(void * p) {}

    hkThreadMemory();
    virtual ~hkThreadMemory()
    {
        releaseCachedMemory();
    }
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void * bufAlloc(int & reqNumBytesInOut, int elemSize);
    virtual void bufFree(void * p, int currentNumBytes, int elemSize);
    virtual void * bufRealloc(void * pold, int oldNumBytes, int & reqNumBytesInOut, int elemSize);
    virtual void blockAllocBatch(void ** ptrsOut, int numPtrs, int blockSize);
    virtual void blockFreeBatch(void ** ptrsIn, int numPtrs, int blockSize);
    virtual bool canAllocTotal(int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & u);
    virtual int getAllocatedSize(void const * obj, int nbytes);
    virtual void releaseCachedMemory();

    void setMemory(hkMemoryAllocator * allocator, int maxAllocSize);

    unsigned char m_storage[292 - sizeof(void *)];
};

class hkSolverAllocator : public hkMemoryAllocator
{
public:
    hkSolverAllocator();
    virtual ~hkSolverAllocator();
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & u);
    virtual int getAllocatedSize(void const * obj, int nbytes);

    void setBuffer(void * buffer, int size);

    unsigned char m_storage[320 - sizeof(void *)];
};

class hkDebugMemorySnapshot;

class hkMemorySystem
{
public:
    struct FrameInfo;
    struct MemoryStatistics;

    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2,
        FLAG_ALL = 3,
    };

    struct _PrintStatisticsInput
    {
        _PrintStatisticsInput()
            : m_heap(HK_NULL)
            , m_debug(HK_NULL)
            , m_softLimit(0)
        {
        }

        ~_PrintStatisticsInput()
        {
        }

        hkMemoryAllocator * m_heap;
        hkArray<hkThreadMemory *, hkContainerDebugAllocator> m_threadMemories;
        hkArray<hkStackMemory *, hkContainerDebugAllocator> m_stackMemories;
        hkMemoryAllocator * m_debug;
        int m_softLimit;
    };

    static inline void operator delete(void * p) {}

    hkMemorySystem() {}
    virtual ~hkMemorySystem();
    virtual hkMemoryRouter * mainInit(FrameInfo const & info, hkFlags<FlagBits, int> flags) = 0;
    virtual void mainQuit(hkFlags<FlagBits, int> flags) = 0;
    virtual void threadInit(hkMemoryRouter & router, char const * name, hkFlags<FlagBits, int> flags) = 0;
    virtual void threadQuit(hkMemoryRouter & router, hkFlags<FlagBits, int> flags) = 0;
    virtual void printStatistics(hkOstream & ostr) = 0;
    virtual hkResult walkMemory(void (*callback)(void *, unsigned int, hkBool, int, void *), void * userData) = 0;
    virtual void advanceFrame() {}
    virtual void const * debugFindBaseAddress(void const * p, int nbytes) { return HK_NULL; }
    virtual hkResult getMemorySnapshot(hkDebugMemorySnapshot & snapshot) { return HK_FAILURE; }
    virtual void debugLockBaseAddress(void const * p) {}
    virtual void debugUnlockBaseAddress(void const * p) {}
    virtual void debugTagAddress(void const * baseAddress, void const * tag) {}
    virtual void getMemoryStatistics(MemoryStatistics & stats) {}

protected:
    void _printStatistics(hkOstream & ostr, _PrintStatisticsInput const & input);
};

class c_havok_blam_memory_system;

class c_fixed_memory_allocator : public hkMemoryAllocator
{
public:
    enum e_allocation_type
    {
        _allocation_type_none = 0,
        _allocation_type_heap,
        _allocation_type_overflow,
        _allocation_type_out_of_memory,
        k_allocation_type_count
    };

    c_fixed_memory_allocator();
    virtual void * blockAlloc(int byte_count);
    virtual void blockFree(void * allocation, int byte_count);
    virtual void getMemoryStatistics(MemoryStatistics & statistics);
    virtual int getAllocatedSize(void const * obj, int nbytes);

    void init(c_havok_blam_memory_system * memory_system);
    bool using_overflow_memory();

private:
    bool m_havok_overflow_buffer_use_allowed;
    bool m_disposing;
    long m_allocation_type;
    c_havok_blam_memory_system * m_havok_blam_memory_system;
};

class c_havok_blam_memory_system : public hkMemorySystem
{
public:
    c_havok_blam_memory_system();
    virtual ~c_havok_blam_memory_system();
    virtual hkMemoryRouter * mainInit(FrameInfo const & info, hkFlags<FlagBits, int> flags);
    virtual void mainQuit(hkFlags<FlagBits, int> flags);
    virtual void threadInit(hkMemoryRouter & router, char const * name, hkFlags<FlagBits, int> flags);
    virtual void threadQuit(hkMemoryRouter & router, hkFlags<FlagBits, int> flags);
    virtual void printStatistics(hkOstream & ostr);
    virtual hkResult walkMemory(void (*callback)(void *, unsigned int, hkBool, int, void *), void * userData);

    hkSystemMemoryBlockServer * get_memory_server();

private:
    c_fixed_memory_allocator m_fixed_memory_allocator;
    hkSystemMemoryBlockServer m_memory_server;
    hkFreeListAllocator m_free_list_allocator;
    hkThreadMemory m_thread_memory;
    hkMemoryRouter m_memory_router;
    hkSolverAllocator m_solver_allocator;
};

struct s_havok_memory_system_globals
{
    unsigned char heap_buffer[HAVOK_MEMORY_HEAP_SIZE];
    unsigned char overflow_buffer[HAVOK_MEMORY_OVERFLOW_SIZE];
    unsigned char solver_buffer[HAVOK_MEMORY_SOLVER_SIZE];
    unsigned char stack_buffer[HAVOK_MEMORY_STACK_SIZE];
};

/* ---------- prototypes */

unsigned char * havok_memory_get_overflow_buffer(void);

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_BLAM_MEMORY_SYSTEM_H__


