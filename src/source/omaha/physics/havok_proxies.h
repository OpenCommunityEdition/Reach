#pragma once
#ifndef __HAVOK_PROXIES_H__
#define __HAVOK_PROXIES_H__

/* ---------- headers */

#include "omaha\cache\restricted_memory_regions.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum
{
    k_maximum_proxy_count = 16,
};

/* ---------- definitions */

struct s_data_array;
class hkpRigidBody;
struct real_matrix4x3;

/* ---------- prototypes */

extern void __tls_set_g_havok_proxy_data_allocator(void * new_address);
extern void havok_proxies_initialize(void);
extern void havok_proxies_dispose(void);
extern void havok_proxies_initialize_for_new_map(void);
extern void havok_proxies_dispose_from_old_map(void);
extern void havok_proxy_aquire(long object_index);
extern void havok_proxy_release(long object_index);
extern void havok_proxy_rebuild(long object_index);
extern void havok_proxies_initialize_rigid_bodies(void);
extern void havok_proxies_dispose_rigid_bodies(void);
extern void havok_proxies_dispose_rigid_bodies_fast(void);
extern void havok_proxies_update(void);
extern void havok_proxies_move(void);
extern long havok_proxy_rigid_bodies_get(s_static_array<hkpRigidBody *, k_maximum_proxy_count> * rigid_bodies);
extern void havok_proxy_get_transform_for_object(long object_index, real_matrix4x3 * transform);
extern void havok_proxies_render_debug(void);

/* ---------- globals */

extern bool g_havok_proxy_rigid_bodies_active;
extern __declspec(thread) s_data_array * g_havok_proxy_data;
extern t_restricted_allocation_manager<k_game_state_update_region, NULL, NULL, &__tls_set_g_havok_proxy_data_allocator> g_havok_proxy_data_allocator;

/* ---------- public code */

#endif // __HAVOK_PROXIES_H__

