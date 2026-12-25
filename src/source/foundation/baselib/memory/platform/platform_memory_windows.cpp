#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\memory\\platform\\platform_memory_windows.cpp"

/* ---------- headers */

#include <xtl.h>

#include "foundation\baselib\memory\platform\platform_memory_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_reporting.h"
#include "foundation\baselib\memory\platform\platform_memory.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool memory_is_bad_read_pointer(void const * pointer, unsigned int size)
{
    bool result = false;
    result = IsBadReadPtr(pointer, size) != 0;
    return result;
}

void memory_set_protection(void * address, unsigned int size, enum e_memory_protection protection)
{
    assert_tag_debug_untracked_jul_11_2011(38, VALID_INDEX(protection, k_memory_protection_count));
    assert_tag_debug_untracked_jul_11_2011(39, size>=0);
    assert_tag_debug_untracked_jul_11_2011(40, (size&k_physical_memory_page_mask)==0);

    if (size > 0)
    {
        bool is_physical = memory_is_physical_address(address);
        unsigned long protect = 0;
        assert_tag_debug_untracked_jul_11_2011(47, (address_from_pointer(address)&k_physical_memory_page_mask)==0);

        switch (protection)
        {
        case _memory_protection_no_access:
            if (is_physical)
            {
                // physical pages can't be made inaccessible, fall back to read only
            }
            else
            {
                protect = PAGE_NOACCESS;
                break;
            }
        case _memory_protection_read_only:
            protect = PAGE_READONLY;
            break;
        case _memory_protection_read_write:
            protect = PAGE_READWRITE;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(69, "unreachable");
            break;
        }

        if (is_physical)
        {
            XPhysicalProtect(address, size, protect);
        }
        else
        {
            DWORD old_protection;
            if (VirtualProtect(address, size, protect, &old_protection))
            {
                // the protection was changed
            }
            else
            {
                static long volatile category = -1;
                s_event_properties properties = { _event_error, 0, category };
                if (event_query(&properties))
                {
                    long event_id = event_process(&properties, "memory:platform:windows: VirtualProtect %d@%p failed", size, address);
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &category);
                    }
                }
            }
        }
    }
}

/* ---------- private code */
