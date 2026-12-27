/* ---------- headers */

#include "omaha\physics\havok_blam_memory_system.h"

extern bool assert_handle(char const * expression, char const * file, long line);
extern bool assert_is_debugger_present(void);
extern void assert_halt(void);

/* ---------- constants */

#define HAVOK_BLAM_MEMORY_SYSTEM_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_blam_memory_system.cpp"

#define HAVOK_MEM_ASSERT(expression, message, line) \
    do { \
        if (!(expression) && !assert_handle(message, HAVOK_BLAM_MEMORY_SYSTEM_FILE, line)) \
        { \
            if (assert_is_debugger_present()) { __debugbreak(); } \
            else { assert_halt(); } \
        } \
    } while (0)

#define VALID_INDEX(index, count) (((index) >= 0) && ((index) < (count)))

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_havok_memory_system_globals g_havok_memory_system_globals;

/* ---------- public code */

c_havok_blam_memory_system::c_havok_blam_memory_system()
    : hkMemorySystem()
    , m_fixed_memory_allocator()
    , m_memory_server(&m_fixed_memory_allocator, HAVOK_MEMORY_HEAP_SIZE)
    , m_free_list_allocator(&m_memory_server)
    , m_thread_memory()
    , m_memory_router()
    , m_solver_allocator()
{
    m_fixed_memory_allocator.init(this);
    m_free_list_allocator.setSoftLimit(3119513);
}

c_havok_blam_memory_system::~c_havok_blam_memory_system()
{
}

hkMemoryRouter * c_havok_blam_memory_system::mainInit(FrameInfo const & info, hkFlags<FlagBits, int> flags)
{
    if (flags.get(FLAG_PERSISTENT))
    {
        threadInit(m_memory_router, "main", flags);
    }
    if (flags.get(FLAG_TEMPORARY))
    {
        m_solver_allocator.setBuffer(g_havok_memory_system_globals.solver_buffer, HAVOK_MEMORY_SOLVER_SIZE);
    }
    return &m_memory_router;
}

void c_havok_blam_memory_system::mainQuit(hkFlags<FlagBits, int> flags)
{
    if (flags.get(FLAG_TEMPORARY))
    {
        m_solver_allocator.setBuffer(HK_NULL, 0);
    }
    if (flags.get(FLAG_PERSISTENT))
    {
        threadQuit(m_memory_router, flags);
    }
}

void c_havok_blam_memory_system::threadInit(hkMemoryRouter & router, char const * name, hkFlags<FlagBits, int> flags)
{
    if (flags.get(FLAG_PERSISTENT))
    {
        m_thread_memory.setMemory(&m_free_list_allocator, 8);
        router.setHeap(&m_thread_memory);
        router.setGlobal(&m_free_list_allocator);
        router.setDebug(&m_thread_memory);
        router.setSolver(HK_NULL);
        router.stack().initMemory(HK_NULL, 0);
    }
    if (flags.get(FLAG_TEMPORARY))
    {
        router.stack().initMemory(g_havok_memory_system_globals.stack_buffer, HAVOK_MEMORY_STACK_SIZE);
        router.setTemp(&m_thread_memory);
        router.setSolver(&m_solver_allocator);
    }
}

void c_havok_blam_memory_system::threadQuit(hkMemoryRouter & router, hkFlags<FlagBits, int> flags)
{
    if (flags.get(FLAG_TEMPORARY))
    {
        router.stack().initMemory(HK_NULL, 0);
        router.setTemp(HK_NULL);
        router.setSolver(HK_NULL);
    }
    if (flags.get(FLAG_PERSISTENT))
    {
        m_thread_memory.releaseCachedMemory();
    }
}

hkResult c_havok_blam_memory_system::walkMemory(void (*callback)(void *, unsigned int, hkBool, int, void *), void * userData)
{
    return m_free_list_allocator.walkMemory(callback, userData);
}

void c_havok_blam_memory_system::printStatistics(hkOstream & ostr)
{
    ostr << "c_havok_blam_memory_system memory overview:\n";
    ostr << "===========================================\n\n";

    _PrintStatisticsInput input;
    input.m_softLimit = m_free_list_allocator.getSoftLimit();
    input.m_heap = &m_free_list_allocator;
    input.m_threadMemories.pushBack(&m_thread_memory);
    input.m_stackMemories.pushBack(&m_memory_router.stack());
    _printStatistics(ostr, input);
}

unsigned char * havok_memory_get_overflow_buffer(void)
{
    return g_havok_memory_system_globals.overflow_buffer;
}

c_fixed_memory_allocator::c_fixed_memory_allocator()
    : hkMemoryAllocator()
    , m_havok_overflow_buffer_use_allowed(false)
    , m_disposing(false)
    , m_allocation_type(_allocation_type_none)
    , m_havok_blam_memory_system(HK_NULL)
{
}

void c_fixed_memory_allocator::getMemoryStatistics(MemoryStatistics & statistics)
{
}

int c_fixed_memory_allocator::getAllocatedSize(void const * obj, int nbytes)
{
    return nbytes;
}

void c_fixed_memory_allocator::init(c_havok_blam_memory_system * memory_system)
{
    m_havok_blam_memory_system = memory_system;
}

void * c_fixed_memory_allocator::blockAlloc(int byte_count)
{
    void * allocation = HK_NULL;
    e_allocation_type next_allocation_type = static_cast<e_allocation_type>(m_allocation_type + 1);
    m_allocation_type = next_allocation_type;
    HAVOK_MEM_ASSERT(!m_disposing, "!m_disposing", 180);

    switch (m_allocation_type)
    {
    case _allocation_type_none:
        HAVOK_MEM_ASSERT(0, "impossible!", 185);
        break;
    case _allocation_type_heap:
        HAVOK_MEM_ASSERT(byte_count == HAVOK_MEMORY_HEAP_SIZE, "byte_count==HAVOK_MEMORY_HEAP_SIZE", 189);
        m_havok_blam_memory_system->get_memory_server()->m_minAllocSize = HAVOK_MEMORY_OVERFLOW_SIZE;
        allocation = g_havok_memory_system_globals.heap_buffer;
        break;
    case _allocation_type_overflow:
        HAVOK_MEM_ASSERT(byte_count == HAVOK_MEMORY_OVERFLOW_SIZE, "byte_count==HAVOK_MEMORY_OVERFLOW_SIZE", 194);
        HAVOK_MEM_ASSERT(m_havok_overflow_buffer_use_allowed, "m_havok_overflow_buffer_use_allowed", 195);
        allocation = g_havok_memory_system_globals.overflow_buffer;
        break;
    default:
        HAVOK_MEM_ASSERT(0, "havok critically out of memory.  Time to bend over...", 199);
        break;
    }

    HAVOK_MEM_ASSERT(allocation != HK_NULL, "allocation!=NULL", 203);
    return allocation;
}

hkSystemMemoryBlockServer * c_havok_blam_memory_system::get_memory_server()
{
    return &m_memory_server;
}

void c_fixed_memory_allocator::blockFree(void * allocation, int byte_count)
{
    e_allocation_type next_allocation_type = static_cast<e_allocation_type>(m_allocation_type - 1);
    if (!m_disposing)
    {
        switch (m_allocation_type)
        {
        case _allocation_type_none:
            HAVOK_MEM_ASSERT(0, "impossible!", 219);
            break;
        case _allocation_type_heap:
            HAVOK_MEM_ASSERT(allocation == g_havok_memory_system_globals.heap_buffer, "allocation==g_havok_memory_system_globals.heap_buffer", 222);
            HAVOK_MEM_ASSERT(byte_count == HAVOK_MEMORY_HEAP_SIZE, "byte_count==HAVOK_MEMORY_HEAP_SIZE", 223);
            m_havok_blam_memory_system->get_memory_server()->m_minAllocSize = HAVOK_MEMORY_HEAP_SIZE;
            break;
        case _allocation_type_overflow:
            HAVOK_MEM_ASSERT(m_havok_overflow_buffer_use_allowed, "m_havok_overflow_buffer_use_allowed", 227);
            HAVOK_MEM_ASSERT(allocation == g_havok_memory_system_globals.overflow_buffer, "allocation==g_havok_memory_system_globals.overflow_buffer", 228);
            HAVOK_MEM_ASSERT(byte_count == HAVOK_MEMORY_OVERFLOW_SIZE, "byte_count==HAVOK_MEMORY_OVERFLOW_SIZE", 229);
            HAVOK_MEM_ASSERT(m_havok_blam_memory_system->get_memory_server()->m_minAllocSize == HAVOK_MEMORY_OVERFLOW_SIZE, "m_havok_blam_memory_system->get_memory_server()->m_minAllocSize==HAVOK_MEMORY_OVERFLOW_SIZE", 230);
            break;
        default:
            HAVOK_MEM_ASSERT(0, "impossible!", 233);
            break;
        }
    }

    m_allocation_type = next_allocation_type;
    HAVOK_MEM_ASSERT(VALID_INDEX(m_allocation_type, k_allocation_type_count), "VALID_INDEX(m_allocation_type, k_allocation_type_count)", 240);
}

bool c_fixed_memory_allocator::using_overflow_memory()
{
    HAVOK_MEM_ASSERT(VALID_INDEX(m_allocation_type, k_allocation_type_count), "VALID_INDEX(m_allocation_type, k_allocation_type_count)", 246);
    return m_allocation_type == _allocation_type_overflow;
}

/* ---------- private code */
