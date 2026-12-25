#pragma once
#ifndef __FILM_FARM_H__
#define __FILM_FARM_H__

/* ---------- headers */

/* ---------- constants */

enum e_film_farm_failure_type
{
	_film_farm_failure_type_crash = 0,
	_film_farm_failure_type_out_of_sync,
	_film_farm_failure_type_dirty_disk,

	k_film_farm_failure_type_count
};

/* ---------- definitions */

/* ---------- prototypes */

extern void film_farm_initialize(void);
extern void film_farm_dispose(void);
extern void film_farm_update(void);
extern bool film_farm_is_enabled(void);
extern bool film_farm_is_active(void);
extern void film_farm_fail(e_film_farm_failure_type failure_type);

/* ---------- globals */

extern bool g_film_farm_enabled;

/* ---------- public code */

#endif // __FILM_FARM_H__
