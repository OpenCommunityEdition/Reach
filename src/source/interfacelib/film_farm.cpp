#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\film_farm.cpp"
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

/* ---------- headers */

#include "interfacelib\film_farm.h"

#include "omaha\interface\film_farm\film_farm_manager.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_film_farm_enabled;
c_typed_opaque_data<c_film_farm_manager, sizeof(c_film_farm_manager), __alignof(c_film_farm_manager)> g_film_farm_manager;

/* ---------- public code */

void film_farm_initialize(void)
{
	g_film_farm_manager.construct();
}

void film_farm_dispose(void)
{
	g_film_farm_manager.destruct();
}

void film_farm_update(void)
{
	c_film_farm_manager *film_farm_manager = g_film_farm_manager.try_and_get();
	if (film_farm_manager)
	{
		if (g_film_farm_enabled != film_farm_manager->is_enabled())
		{
			film_farm_manager->set_enabled(g_film_farm_enabled);
		}
		film_farm_manager->do_update();
	}
}

bool film_farm_is_enabled(void)
{
	bool result = false;
	c_film_farm_manager *film_farm_manager = g_film_farm_manager.try_and_get();
	if (film_farm_manager)
	{
		result = film_farm_manager->is_enabled();
	}
	return result;
}

bool film_farm_is_active(void)
{
	bool result = false;
	c_film_farm_manager *film_farm_manager = g_film_farm_manager.try_and_get();
	if (film_farm_manager)
	{
		result = film_farm_manager->is_active();
	}
	return result;
}

void film_farm_fail(e_film_farm_failure_type failure_type)
{
	c_film_farm_manager *film_farm_manager = g_film_farm_manager.try_and_get();
	if (film_farm_manager)
	{
		film_farm_manager->fail(failure_type);
	}
}

/* ---------- private code */
