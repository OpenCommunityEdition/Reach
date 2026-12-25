#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_resource_shortcuts.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_resource_shortcuts.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\multithreading\threads.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_resource_threading.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void tag_resource_shortcuts_handle_lock(void)
{
	long thread_index = get_current_thread_index();

	vassert_tag_debug_untracked_jul_11_2011(17, VALID_INDEX(thread_index, k_registered_thread_count), "invalid thread index");
	scenario_handle_tag_resource_lock(thread_index);
}

void tag_resource_shortcuts_handle_unlock(void)
{
	long thread_index = get_current_thread_index();

	vassert_tag_debug_untracked_jul_11_2011(25, VALID_INDEX(thread_index, k_registered_thread_count), "invalid thread index");
	scenario_handle_tag_resource_unlock(thread_index);
}

/* ---------- private code */
