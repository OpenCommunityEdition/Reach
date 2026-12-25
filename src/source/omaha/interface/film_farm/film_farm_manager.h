#pragma once
#ifndef __FILM_FARM_MANAGER_H__
#define __FILM_FARM_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "interfacelib\film_farm.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_blf_saved_film;

class c_film_farm_manager
{
public:
	c_film_farm_manager(void);
	~c_film_farm_manager(void);

	bool is_enabled(void);
	bool is_active(void);
	void set_enabled(bool enabled);
	void do_update(void);
	void fail(e_film_farm_failure_type failure_type);

private:
	bool m_enabled;                                                        // 0x0
	long m_stage;                                                          // 0x4
	bool m_failed;                                                         // 0x8
	bool m_task_pending;                                                   // 0x9
	bool m_task_active;                                                    // 0xA
	c_static_string<1024> m_task_description;                              // 0xB
	c_static_string<260> m_film_path;                                      // 0x40B
	c_typed_opaque_data<s_blf_saved_film, 127900, 8> m_saved_film;         // 0x510
	long m_task_index;                                                     // 0x1F8B0
	__int64 m_stage_start_time;                                            // 0x1F8B8
	__int64 m_task_start_time;                                             // 0x1F8C0
	__int64 m_last_update_time;                                            // 0x1F8C8
	__int64 m_timeout_time;                                                // 0x1F8D0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILM_FARM_MANAGER_H__
