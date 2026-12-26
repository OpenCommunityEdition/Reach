/* ---------- headers */

#include "omaha\render\render_shield_cache.h"
#include "omaha\render\render_shield.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_shield_cache.cpp"

/* ---------- constants */

enum
{
    k_shield_render_cache_message_count = 8,
};

/* ---------- definitions */

/* ---------- prototypes */

void __tls_set_g_shield_render_cache_data_allocator(void * address);

/* ---------- globals */

__declspec(thread) s_data_array * shield_render_cache_message_data;
t_restricted_allocation_manager<4, NULL, NULL, __tls_set_g_shield_render_cache_data_allocator> g_shield_render_cache_data_allocator;

c_render_shield::s_effect_object c_render_shield::g_effect_objects[c_render_shield::k_max_effect_objects];
c_render_shield::s_cached_object c_render_shield::g_cached_objects[c_render_shield::k_max_cached_objects];
long c_render_shield::g_effect_object_index;

/* ---------- public code */

void __tls_set_g_shield_render_cache_data_allocator(void * address)
{
    data_set_new_base_address(&shield_render_cache_message_data, static_cast<s_data_array *>(address));
}

void shield_render_cache_message_initialize(void)
{
    shield_render_cache_message_data = data_new(
        "shield_render_cache_message",
        k_shield_render_cache_message_count,
        sizeof(s_object_cache_message_datum),
        0,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        39,
        &g_shield_render_cache_data_allocator);
    vassert_tag_debug_untracked_jul_11_2011(42, shield_render_cache_message_data, "couldn't allocate shield render cache message globals");
}

void shield_render_cache_message_initialize_for_new_map(void)
{
    data_make_valid(shield_render_cache_message_data);
}

void shield_render_cache_message_dispose_from_old_map(void)
{
    data_make_invalid(shield_render_cache_message_data);
}

void shield_render_cache_message_dispose(void)
{
    if (shield_render_cache_message_data != NULL)
    {
        data_dispose(shield_render_cache_message_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 66);
        shield_render_cache_message_data = NULL;
    }
}

void shield_render_cache_message_reset(void)
{
    data_delete_all(shield_render_cache_message_data);
}

s_object_cache_message_datum * s_object_cache_message_datum::get(long index)
{
    return DATUM_GET(shield_render_cache_message_data, s_object_cache_message_datum, index);
}

void c_render_shield::cache_object_collision_point_for_shield_rendering(
    long object_index,
    real_point3d const * point,
    long node_index,
    long region_index)
{
    long datum_index = datum_new(shield_render_cache_message_data);
    if (datum_index != NONE)
    {
        s_object_cache_message_datum * datum = s_object_cache_message_datum::get(datum_index);
        datum->object_index = object_index;
        datum->point = *point;
        datum->node_index = static_cast<short>(node_index);
        datum->region_index = static_cast<short>(region_index);
    }
}

c_render_shield::s_cached_object * c_render_shield::get_cached_object(long object_index)
{
    s_cached_object * result = NULL;
    for (long index = 0; index < k_max_cached_objects; index++)
    {
        if (g_cached_objects[index].object_index == object_index)
        {
            result = &g_cached_objects[index];
            break;
        }
    }
    return result;
}

void c_render_shield::update_cached_objects(real dt)
{
    for (long index = 0; index < k_max_cached_objects; index++)
    {
        g_cached_objects[index].update(dt);
    }

    c_data_iterator<s_object_cache_message_datum> iterator;
    iterator.begin(shield_render_cache_message_data);
    while (iterator.next())
    {
        s_object_cache_message_datum * cache_message = s_object_cache_message_datum::get(iterator.get_index());
        s_cached_object * cached_object = NULL;
        s_cached_object * unused_object = NULL;
        for (long slot_index = k_max_cached_objects - 1; slot_index >= 0; slot_index--)
        {
            if (g_cached_objects[slot_index].object_index == NONE)
            {
                unused_object = &g_cached_objects[slot_index];
            }
            else if (g_cached_objects[slot_index].object_index == cache_message->object_index)
            {
                cached_object = &g_cached_objects[slot_index];
                break;
            }
        }
        if (cached_object == NULL && unused_object != NULL)
        {
            cached_object = unused_object;
            cached_object->initialize(cache_message->object_index);
        }
        if (cached_object != NULL)
        {
            cached_object->add_point(cache_message->node_index, cache_message->region_index, &cache_message->point);
        }
    }
}

void c_render_shield::s_cached_object::update(real dt)
{
    if (object_index != NONE)
    {
        bool any_active = false;
        for (long index = 0; index < k_max_cached_points_per_object; index++)
        {
            if (points[index].node_index != NONE)
            {
                points[index].age += dt;
                if (points[index].age > 3.0f)
                {
                    points[index].node_index = NONE;
                    points[index].age = 0.0f;
                }
                else
                {
                    any_active = true;
                }
            }
        }
        if (!any_active)
        {
            object_index = NONE;
        }
    }
}

void c_render_shield::s_cached_object::initialize(long new_object_index)
{
    object_index = new_object_index;
    for (long index = 0; index < k_max_cached_points_per_object; index++)
    {
        points[index].region_index = NONE;
        points[index].node_index = NONE;
    }
}

void c_render_shield::s_cached_object::add_point(long region_index, long node_index, real_point3d * position)
{
    long target_index = NONE;
    real oldest_age = -1.0f;
    for (long index = 0; index < k_max_cached_points_per_object; index++)
    {
        if (points[index].node_index == NONE)
        {
            target_index = index;
            break;
        }
        else if (points[index].age > oldest_age)
        {
            oldest_age = points[index].age;
            target_index = index;
        }
    }
    if (target_index != NONE)
    {
        points[target_index].node_index = node_index;
        points[target_index].region_index = region_index;
        points[target_index].position = *position;
        points[target_index].age = 0.0f;
    }
}

c_render_shield::s_effect_object * c_render_shield::add_effect_object(
    s_visible_object_render_visibility * visibility,
    long object_index,
    long node_index,
    real scale,
    real_point3d * position)
{
    s_effect_object * effect_object = &g_effect_objects[g_effect_object_index];
    g_effect_object_index = (g_effect_object_index + 1) % k_max_effect_objects;
    effect_object->visibility = visibility;
    effect_object->object_index = object_index;
    effect_object->node_index = node_index;
    effect_object->scale = scale;
    effect_object->position = *position;
    return effect_object;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
