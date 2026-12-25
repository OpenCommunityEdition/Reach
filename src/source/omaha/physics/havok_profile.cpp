/* ---------- headers */

#include "omaha\physics\havok_profile.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\physics\havok.h"
#include "omaha\physics\havok_memory.h"
#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long g_havok_profile_start_tick = NONE;
long g_havok_profile_stop_tick = NONE;

static s_havok_statistics g_havok_statistics;

/* ---------- public code */

void havok_profile_fetch(long * active_entity_count, long * inactive_entity_count, long * fixed_entity_count, long * total_entity_count, long * active_island_count, long * total_island_count)
{
	*active_entity_count = g_havok_statistics.active_entity_count;
	*inactive_entity_count = g_havok_statistics.inactive_entity_count;
	*fixed_entity_count = g_havok_statistics.fixed_entity_count;
	*total_entity_count = g_havok_statistics.total_entity_count;
	*active_island_count = g_havok_statistics.active_island_count;
	*total_island_count = g_havok_statistics.total_island_count;
}

void havok_profile_display(char * buffer, long buffer_size)
{
	long active_entity_count;
	long inactive_entity_count;
	long fixed_entity_count;
	long total_entity_count;
	long active_island_count;
	long total_island_count;

	havok_profile_fetch(
		&active_entity_count,
		&inactive_entity_count,
		&fixed_entity_count,
		&total_entity_count,
		&active_island_count,
		&total_island_count);

	csnzappendf(
		buffer,
		buffer_size,
		"%d/%d/%d/%d(active/inactive/fixed/total) entities (%d/%d islands(active/total))|n",
		active_entity_count,
		inactive_entity_count,
		fixed_entity_count,
		total_entity_count,
		active_island_count,
		total_island_count);
}

void havok_profile_start(void)
{
	havok_profile_stop();

	c_havok_memory_enable_system_allocator system_allocator;
}

void havok_profile_update(void)
{
	if (!game_in_progress())
	{
		return;
	}

	havok_simulation_statistics_update(&g_havok_statistics);

	if (saved_film_manager_get_current_tick_estimate() == g_havok_profile_start_tick)
	{
		havok_profile_start();
	}
	else if (saved_film_manager_get_current_tick_estimate() == g_havok_profile_stop_tick)
	{
		havok_profile_stop();
		g_havok_profile_start_tick = NONE;
		g_havok_profile_stop_tick = NONE;
	}
	else
	{
		c_havok_memory_enable_system_allocator system_allocator;
	}
}

void havok_simulation_statistics_update(s_havok_statistics * statistics)
{
	statistics->active_island_count = 0;
	statistics->total_island_count = 0;
	statistics->active_entity_count = 0;
	statistics->total_entity_count = 0;
	statistics->inactive_entity_count = 0;
	statistics->fixed_entity_count = 0;

	if (g_havok_world != NULL)
	{
		hkArray<hkpSimulationIsland *> const & inactive_islands = g_havok_world->getInactiveSimulationIslands();
		hkArray<hkpSimulationIsland *> const & active_islands = g_havok_world->getActiveSimulationIslands();
		long inactive_island_count = inactive_islands.getSize();

		for (long island_index = 0; island_index < inactive_island_count; island_index++)
		{
			statistics->inactive_entity_count += inactive_islands[island_index]->getEntities().getSize();
		}

		statistics->active_island_count = active_islands.getSize();

		for (long island_index = 0; island_index < statistics->active_island_count; island_index++)
		{
			statistics->active_entity_count += active_islands[island_index]->getEntities().getSize();
		}

		statistics->fixed_entity_count = g_havok_world->getFixedIsland()->getEntities().getSize();
		statistics->total_island_count = inactive_island_count + statistics->active_island_count;
		statistics->total_entity_count = statistics->inactive_entity_count + statistics->active_entity_count + statistics->fixed_entity_count;
	}
}

void havok_profile_stop(void)
{
	c_havok_memory_enable_system_allocator system_allocator;
}

void havok_profile_range(long start_tick, long stop_tick)
{
	g_havok_profile_start_tick = start_tick;
	g_havok_profile_stop_tick = stop_tick;
}
