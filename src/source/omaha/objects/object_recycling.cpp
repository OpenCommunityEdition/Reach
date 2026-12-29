/* ---------- headers */

#include "omaha\objects\object_recycling.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\flags.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\ring_buffer.h"
#include "omaha\objects\object_activation_regions.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"
#include "omaha\profiler\profiler_stopwatch.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_trigger_volumes.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

#include <stdlib.h>
#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\object_recycling.cpp"

/* ---------- constants */

enum
{
    k_recycling_max_groups = 128,
    k_recycling_history_count = 64,
    k_recycling_max_volumes = 16,
    k_recycling_max_player_heads = 16,
    k_recycling_working_memory_buffer_size = 5120,
    k_recycling_working_memory_buffer_count = 2,
    k_recycling_free_object_headers_critical = 51,
    k_recycling_free_object_headers_trigger = 102,
    k_recycling_free_object_headers_target = 204,
    k_recycling_active_garbage_trigger = 120,
    k_recycling_active_garbage_target = 115,
};

enum e_recycling_methods
{
    _recycling_method_normal = 0,
    _recycling_method_forced_all_visible = 1,
    _recycling_method_forced_all_offscreen = 2,
    k_recycling_method_count
};

enum e_recycling_tolerance_flag_bits
{
    _recycling_tolerance_memory_bit = 0,
    _recycling_tolerance_headers_bit = 1,
    _recycling_tolerance_garbage_count_bit = 2,
    _recycling_tolerance_critical_bit = 3,
    k_recycling_tolerance_flag_count = 4,
};

enum e_recycling_function_flag_bits
{
    _recycling_function_flag_over_age_bit = 0,
    _recycling_function_flag_visible_bit = 1,
    _recycling_function_flag_active_bit = 2,
};

enum
{
    _garbage_collection_time_dropped_item = 0,
    _garbage_collection_time_dropped_item_by_player,
    _garbage_collection_time_dropped_item_in_multiplayer,
    _garbage_collection_time_broken_constraints,
    _garbage_collection_time_dead_unit,
    _garbage_collection_time_dead_player,
    k_garbage_collection_time_count,
    k_object_garbage_immediate = 7,
};

enum
{
    _recycling_field_real = 20,
    _recycling_field_explanation = 55,
    _recycling_field_terminator = 61,
};

/* ---------- definitions */

typedef c_flags<e_recycling_tolerance_flag_bits, unsigned long, k_recycling_tolerance_flag_count, s_default_enum_string_resolver> c_recycling_tolerance_flags;

struct s_recycling_history_item
{
    real_point3d position;
    float radius;
};

struct s_recycling_volume_member
{
    long previous_volume;
    long next_volume;
    long trigger_volume_index;
    long max_count;
    long expiration_time;
    long type_mask;
};

struct s_recycling_volumes
{
    long recycling_volume_list_top;
    long recycling_volume_free_list_top;
    s_recycling_volume_member recycling_volume_members[k_recycling_max_volumes];
};

struct s_recycling_workspace_entry
{
    long sort_key;
    long group_index;
    real_rectangle3d bounds;
};

struct s_recycling_workspace
{
    bool initialized;
    long group_count;
    s_recycling_workspace_entry entries[k_recycling_max_groups];
};

struct s_garbage_collection_globals
{
    float times[k_garbage_collection_time_count];
};

struct s_recycling_group_buffer
{
    long count;
    s_recycling_workspace_entry entries[k_recycling_max_groups];
};

struct s_recycling_function
{
    char const * name;
    unsigned long tolerance_mask;
    long buffer_index;
    void (*setup_function)(long flags, unsigned char * working_memory, long working_memory_size);
    long (*function)(long flags, unsigned char * working_memory, long working_memory_size, bool * more_to_release, char * debug_buffer, long debug_buffer_size);
    long flags;
};

/* ---------- prototypes */

extern long const OBJECT_MEMORY_POOL_SIZE;
extern long objects_get_first_garbage_object(void);
extern long objects_get_next_garbage_object(long object_index);
extern long objects_get_contiguous_free_memory_size(void);
extern long objects_get_free_object_header_count(void);
extern long objects_get_active_garbage_count(void);
extern long objects_compact_memory_pool(void);
extern bool object_visible_to_any_player(long object_index);
extern void ai_find_inactive_squads(long flags, unsigned char * working_memory, long working_memory_size);
extern long ai_release_inactive_squads(long flags, unsigned char * working_memory, long working_memory_size, bool * more_to_release, char * debug_buffer, long debug_buffer_size);
extern long ai_release_inactive_swarms(long flags, unsigned char * working_memory, long working_memory_size, bool * more_to_release, char * debug_buffer, long debug_buffer_size);
extern bool trigger_volume_get_center(scenario_trigger_volume const & volume, real_point3d * out_center);
extern float trigger_volume_get_radius(scenario_trigger_volume const & volume);
extern argb_color const * global_real_argb_violet;

void __tls_set_g_recycling_groups_allocator(void * address);
void __tls_set_g_recycling_volumes_allocator(void * address);
void objects_recycling_initialize(void);
void objects_recycling_dispose(void);
void objects_recycling_initialize_for_new_map(void);
void objects_recycling_dispose_from_old_map(void);
void object_recycling_clear_history(void);
void object_recycling_system_remove_volume(long trigger_volume_index);
void object_recycling_group_remove_object(long object_index);
void move_recycling_object_between_groups(long object_index, long previous_object_index, long source_group_index, long destination_group_index);
long setup_recycling_workspace(long flags, unsigned char * working_memory, long working_memory_size, bool * more_to_release, char * debug_buffer, long debug_buffer_size);
void objects_recycling_update_membership(s_recycling_workspace * recycling_workspace);
void objects_recycling_group_process(s_recycling_workspace * recycling_workspace, long list_index);
void prepare_recycling_group_list(s_recycling_workspace * recycling_workspace);
void sort_recycling_entry_list(s_recycling_workspace * recycling_workspace);
int __cdecl sort_recycling_entry_descending(void const * entry_a, void const * entry_b);
float closest_player_distance_squared(real_point3d const * test_point, real_point3d const * player_positions, long player_count);
long get_player_head_positions(real_point3d * player_positions, long maximum_count);
long recycle_worst_object_available(long flags, unsigned char * working_memory, long working_memory_size, bool * more_to_release, char * debug_buffer, long debug_buffer_size);
void update_recycling_group_list(s_recycling_workspace * recycling_workspace);
long find_worst_object_in_group(long flags, s_recycling_group const * group, long current_time);
void recycling_release_object(long object_index);
void objects_recycling_update(e_recycling_methods recycling_method);
void objects_recycling_render(s_recycling_workspace * recycling_workspace);
argb_color const * get_recycling_group_color(long index);
c_recycling_tolerance_flags recycling_get_tolerance_flags(void);
c_recycling_tolerance_flags recycling_get_target_flags(c_recycling_tolerance_flags tolerance_flags);
void object_recycling_reset_volume_list(void);
void object_recycling_switch_lists(long volume_index, long * top_of_source_list, long * top_of_dest_list);
void object_recycling_system_add_volume_by_type(long trigger_volume_index, long max_count, long time_seconds, long type_mask);
void object_recycling_system_add_volume(long trigger_volume_index, long max_count, long time_seconds);
void update_active_recycling_volumes(s_recycling_workspace * recycling_workspace);
long object_garbage_time_get(e_object_garbage_type type);
void postprocess_garbage_collection_globals(long game_globals_tag_index);

/* ---------- globals */

static long const k_recycling_free_memory_critical = OBJECT_MEMORY_POOL_SIZE / 40;
static long const k_recycling_free_memory_trigger = OBJECT_MEMORY_POOL_SIZE / 20;
static long const k_recycling_free_memory_target = OBJECT_MEMORY_POOL_SIZE / 10;
static float const k_recycling_group_size = 12.0f;
static float const k_recycling_min_group_distance = k_recycling_group_size * 2.0f;
static float const k_recycling_min_group_distance_squared = k_recycling_min_group_distance * k_recycling_min_group_distance;

static s_recycling_function const k_recycling_functions[10] =
{
    { "setup", 0xFFFFFFFFUL, 0, NULL, setup_recycling_workspace, 0 },
    { "remove_active0", 0x4UL, 0, NULL, recycle_worst_object_available, 4 },
    { "remove_active1", 0x4UL, 0, NULL, recycle_worst_object_available, 5 },
    { "remove_active2", 0x4UL, 0, NULL, recycle_worst_object_available, 7 },
    { "remove worst0", 0x3UL, 0, NULL, recycle_worst_object_available, 0 },
    { "remove_worst1", 0x3UL, 0, NULL, recycle_worst_object_available, 1 },
    { "remove_swarms", 0x8UL, 1, NULL, ai_release_inactive_swarms, 0 },
    { "remove_squads", 0x8UL, 1, ai_find_inactive_squads, ai_release_inactive_squads, 0 },
    { "remove_worst2", 0x8UL, 0, NULL, recycle_worst_object_available, 2 },
    { "remove_worst3", 0x8UL, 0, NULL, recycle_worst_object_available, 3 },
};

static float const k_default_garbage_times[k_garbage_collection_time_count] =
{
    30.0f,
    300.0f,
    30.0f,
    10.0f,
    10.0f,
    35.0f,
};

struct s_recycling_tag_field
{
    long type;
    char const * name;
    void const * definition;
    unsigned long flags;
};

static s_recycling_tag_field const garbage_collection_block_fields[] =
{
    { _recycling_field_explanation, "Garbage Times", "time before the game considers that following entities as garbage", 0 },
    { _recycling_field_real, "Dropped item:seconds", NULL, 0 },
    { _recycling_field_real, "Dropped item by player:seconds", NULL, 0 },
    { _recycling_field_real, "Dropped item in multiplayer:seconds", NULL, 0 },
    { _recycling_field_real, "Broken constraints:seconds", NULL, 0 },
    { _recycling_field_real, "Dead unit:seconds", NULL, 0 },
    { _recycling_field_real, "Dead player:seconds", NULL, 0 },
    { _recycling_field_terminator, NULL, NULL, 0 },
};

static s_tag_struct_manual_fixup_definition const garbage_collection_block_struct_definition_manual_fixup = {};
static s_tag_struct_legacy_vtable const garbage_collection_block_struct_definition_vtable = {};
static c_legacy_tag_struct_vtable_shim garbage_collection_block_struct_definition_vtable_shim(
    &garbage_collection_block_struct_definition_vtable,
    &garbage_collection_block_struct_definition_manual_fixup);

s_tag_struct_definition garbage_collection_block_struct_definition;
s_tag_block_definition garbage_collection_block;

static s_recycling_history_item g_recycling_history_storage[k_recycling_history_count];
bool debug_object_recycling;
t_restricted_allocation_manager<k_game_state_update_region, NULL, NULL, __tls_set_g_recycling_groups_allocator> g_recycling_groups_allocator;
c_stop_watch g_object_deletion_timer;
t_restricted_allocation_manager<k_game_state_update_region, NULL, NULL, __tls_set_g_recycling_volumes_allocator> g_recycling_volumes_allocator;
c_ring_buffer g_recycling_history_ring(k_recycling_history_count);
argb_color const * g_recycling_object_colors[6] =
{
    global_real_argb_pink,
    global_real_argb_magenta,
    global_real_argb_green,
    global_real_argb_blue,
    global_real_argb_violet,
    global_real_argb_orange,
};

__declspec(thread) s_data_array * recycling_groups;
__declspec(thread) s_recycling_volumes * recycling_volumes;

static long g_last_critical_report_time;

/* ---------- helpers */

#define RECYCLING_PROFILE_SCOPE(NAME, LINE) \
    static long x_recycling_profile_definition = profiler_add_new_definition(NAME, 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, LINE); \
    c_profile_instance x_recycling_profile_instance(x_recycling_profile_definition); \
    if (g_profiler_collection_enabled) \
    { \
        x_recycling_profile_instance.begin(); \
    }

#define RECYCLING_PROFILE_SCOPE_NAMED(VAR, NAME, LINE) \
    static long x_recycling_profile_definition_##VAR = profiler_add_new_definition(NAME, 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, LINE); \
    c_profile_instance x_recycling_profile_instance_##VAR(x_recycling_profile_definition_##VAR); \
    if (g_profiler_collection_enabled) \
    { \
        x_recycling_profile_instance_##VAR.begin(); \
    }

/* ---------- public code */

void __tls_set_g_recycling_groups_allocator(void * address)
{
    data_set_new_base_address(&recycling_groups, static_cast<s_data_array *>(address));
}

void __tls_set_g_recycling_volumes_allocator(void * address)
{
    recycling_volumes = static_cast<s_recycling_volumes *>(address);
}

void objects_recycling_initialize(void)
{
    recycling_groups = data_new(
        "recycling_group",
        k_recycling_max_groups,
        sizeof(s_recycling_group),
        0,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        202,
        &g_recycling_groups_allocator);
    assert_tag_debug_untracked_jul_11_2011(203, recycling_groups);

    recycling_volumes = static_cast<s_recycling_volumes *>(
        g_recycling_volumes_allocator.reserve_memory(
            "recycling_volumes",
            NULL,
            sizeof(s_recycling_volumes),
            0));
    assert_tag_debug_untracked_jul_11_2011(206, recycling_volumes);
    memset(recycling_volumes, 0, sizeof(s_recycling_volumes));
    object_recycling_reset_volume_list();
    object_recycling_clear_history();
}

void objects_recycling_dispose(void)
{
}

void objects_recycling_initialize_for_new_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(223, recycling_volumes);
    memset(recycling_volumes, 0, sizeof(s_recycling_volumes));
    data_make_valid(recycling_groups);
    object_recycling_reset_volume_list();
    object_recycling_clear_history();
}

void objects_recycling_dispose_from_old_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(232, recycling_volumes);
    memset(recycling_volumes, 0, sizeof(s_recycling_volumes));
    data_make_invalid(recycling_groups);
    object_recycling_reset_volume_list();
    object_recycling_clear_history();
}

void object_recycling_clear_history(void)
{
    g_recycling_history_ring.clear();
}

argb_color const * get_recycling_group_color(long index)
{
    index %= static_cast<unsigned long>(NUMBEROF(g_recycling_object_colors));
    assert_tag_debug_untracked_jul_11_2011(260, index>=0 && index<NUMBEROF(g_recycling_object_colors));
    return g_recycling_object_colors[index];
}

void objects_recycling_render(s_recycling_workspace * recycling_workspace)
{
    if (debug_object_recycling)
    {
        RECYCLING_PROFILE_SCOPE("objects_recycling_render", 273);
        assert_tag_debug_untracked_jul_11_2011(275, recycling_workspace);

        setup_recycling_workspace(0, reinterpret_cast<unsigned char *>(recycling_workspace), sizeof(s_recycling_workspace), NULL, NULL, 0);
        assert_tag_debug_untracked_jul_11_2011(281, recycling_workspace->group_count <= k_recycling_max_groups);

        char label[16];
        for (long entry_index = 0; entry_index < recycling_workspace->group_count; entry_index++)
        {
            if (recycling_workspace->entries[entry_index].group_index != NONE)
            {
                s_recycling_group * prev_prior = static_cast<s_recycling_group *>(
                    datum_get(recycling_groups, recycling_workspace->entries[entry_index].group_index));
                argb_color const * prev_spare = get_recycling_group_color(entry_index);
                long prev_metric_val = prev_prior->first_member;
                while (prev_metric_val != NONE)
                {
                    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(prev_metric_val, 0xFFFFFFFFUL));
                    prev_metric_val = object->recycling.next_recycling_group_member;
                    render_debug_line(true, &object->object.position, &prev_prior->world_position, prev_spare);
                }
                csnzprintf(label, sizeof(label), "grp%i(%i)", entry_index, prev_prior->member_count);
                render_debug_string_at_point(&prev_prior->world_position, label, prev_spare);
            }
        }

        long history_order = 0;
        for (long history_index = g_recycling_history_ring.first_element();
             history_index != NONE;
             history_index = g_recycling_history_ring.next_element(history_index))
        {
            render_debug_sphere(
                true,
                &g_recycling_history_storage[history_index].position,
                g_recycling_history_storage[history_index].radius,
                global_real_argb_black);
            csnzprintf(label, sizeof(label), "%i", history_order);
            render_debug_string_at_point(
                &g_recycling_history_storage[history_index].position,
                label,
                global_real_argb_white);
            history_order++;
        }
    }
}

void object_recycling_system_remove_volume(long trigger_volume_index)
{
    long recycling_volume = recycling_volumes->recycling_volume_list_top;
    while (recycling_volume != NONE)
    {
        vassert_tag_debug_untracked_jul_11_2011(322, VALID_INDEX(recycling_volume, NUMBEROF(recycling_volumes->recycling_volume_members)), "VALID_INDEX(recycling_volume, NUMBEROF(recycling_volumes->recycling_volume_members))");
        s_recycling_volume_member * volume = &recycling_volumes->recycling_volume_members[recycling_volume];
        long next_volume = volume->next_volume;
        if (volume->trigger_volume_index == trigger_volume_index)
        {
            object_recycling_switch_lists(
                recycling_volume,
                &recycling_volumes->recycling_volume_list_top,
                &recycling_volumes->recycling_volume_free_list_top);
        }
        recycling_volume = next_volume;
    }
}

void object_recycling_group_remove_object(long object_index)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL));
    long group_index = object->recycling.parent_recycling_group;
    if (group_index != NONE)
    {
        s_recycling_group * group = static_cast<s_recycling_group *>(datum_get(recycling_groups, group_index));
        assert_tag_debug_untracked_jul_11_2011(353, group->first_member != NONE);
        assert_tag_debug_untracked_jul_11_2011(354, group->member_count);

        long member_index = group->first_member;
        long previous_index = NONE;
        while (member_index != NONE)
        {
            object_datum * member_object = static_cast<object_datum *>(object_get_and_verify_type(member_index, 0xFFFFFFFFUL));
            long next_index = member_object->recycling.next_recycling_group_member;
            if (member_index == object_index)
            {
                move_recycling_object_between_groups(member_index, previous_index, group_index, NONE);
                next_index = NONE;
            }
            else
            {
                previous_index = member_index;
            }
            member_index = next_index;
        }

        vassert_tag_debug_untracked_jul_11_2011(380, object->recycling.parent_recycling_group == NONE, "object->object.parent_recycling_group== NONE");
        vassert_tag_debug_untracked_jul_11_2011(381, object->recycling.next_recycling_group_member == NONE, "object->object.next_recycling_group_member== NONE");
    }
}

void move_recycling_object_between_groups(long object_index, long previous_object_index, long source_group_index, long destination_group_index)
{
    object_datum * recycling_object = static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL));
    if (source_group_index != NONE)
    {
        vassert_tag_debug_untracked_jul_11_2011(392, recycling_object->recycling.parent_recycling_group == source_group_index, "recycling_object->object.parent_recycling_group== source_group_index");
        s_recycling_group * source_group = static_cast<s_recycling_group *>(datum_get(recycling_groups, source_group_index));
        if (previous_object_index == NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(396, source_group->first_member == object_index);
            source_group->first_member = recycling_object->recycling.next_recycling_group_member;
        }
        else
        {
            object_datum * previous_object = static_cast<object_datum *>(object_get_and_verify_type(previous_object_index, 0xFFFFFFFFUL));
            vassert_tag_debug_untracked_jul_11_2011(402, previous_object->recycling.next_recycling_group_member == object_index, "previous_object->object.next_recycling_group_member == object_index");
            previous_object->recycling.next_recycling_group_member = recycling_object->recycling.next_recycling_group_member;
        }
        source_group->member_count--;
        recycling_object->recycling.parent_recycling_group = NONE;
        recycling_object->recycling.next_recycling_group_member = NONE;
    }

    if (destination_group_index != NONE)
    {
        vassert_tag_debug_untracked_jul_11_2011(413, recycling_object->recycling.parent_recycling_group == NONE, "recycling_object->object.parent_recycling_group== NONE");
        vassert_tag_debug_untracked_jul_11_2011(414, recycling_object->recycling.next_recycling_group_member == NONE, "recycling_object->object.next_recycling_group_member== NONE");
        s_recycling_group * destination_group = static_cast<s_recycling_group *>(datum_get(recycling_groups, destination_group_index));
        long old_first_member = destination_group->first_member;
        destination_group->first_member = object_index;
        destination_group->member_count++;
        recycling_object->recycling.parent_recycling_group = destination_group_index;
        recycling_object->recycling.next_recycling_group_member = old_first_member;
    }
}

void objects_recycling_group_process(s_recycling_workspace * recycling_workspace, long list_index)
{
    assert_tag_debug_untracked_jul_11_2011(429, recycling_workspace);
    assert_tag_debug_untracked_jul_11_2011(430, list_index>=0 && list_index<recycling_workspace->group_count);
    assert_tag_debug_untracked_jul_11_2011(431, recycling_workspace->group_count <= k_recycling_max_groups);

    s_recycling_workspace_entry * workspace_entry = &recycling_workspace->entries[list_index];
    static long group_process_profile_def = profiler_add_new_definition("objects_recycling_group_process", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 434);
    c_profile_instance profile_instance(group_process_profile_def);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    bool subdivided = true;
    while (subdivided)
    {
        long group_index = workspace_entry->group_index;
        assert_tag_debug_untracked_jul_11_2011(440, group_index != NONE);
        s_recycling_group * group = static_cast<s_recycling_group *>(datum_get(recycling_groups, group_index));
        long initial_member = group->first_member;
        subdivided = false;

        if (group->member_count > 0)
        {
            vector3d prev_max_val;
            set_real_vector3d(
                &prev_max_val,
                workspace_entry->bounds.x1 - workspace_entry->bounds.x0,
                workspace_entry->bounds.y1 - workspace_entry->bounds.y0,
                workspace_entry->bounds.z1 - workspace_entry->bounds.z0);
            rectangle3d_center(&workspace_entry->bounds, &group->world_position);

            long prev_cost = 2;
            if (prev_max_val.i >= prev_max_val.j && prev_max_val.i >= prev_max_val.k)
            {
                prev_cost = 0;
            }
            else if (prev_max_val.j >= prev_max_val.i && prev_max_val.j >= prev_max_val.k)
            {
                prev_cost = 1;
            }

            if (group->member_count > 1 && prev_max_val.n[prev_cost] > k_recycling_group_size && recycling_workspace->group_count < k_recycling_max_groups - k_recycling_max_volumes)
            {
                long prev_head = datum_new(recycling_groups);
                if (prev_head != NONE)
                {
                    s_recycling_group * prev_diff = static_cast<s_recycling_group *>(datum_get(recycling_groups, prev_head));
                    assert_tag_debug_untracked_jul_11_2011(476, recycling_workspace->group_count < k_recycling_max_groups);
                    s_recycling_workspace_entry * old_work = &recycling_workspace->entries[recycling_workspace->group_count++];
                    old_work->group_index = prev_head;
                    prev_diff->first_member = NONE;
                    prev_diff->member_count = 0;
                    old_work->bounds = workspace_entry->bounds;

                    workspace_entry->bounds.m[prev_cost][1] = group->world_position.n[prev_cost];
                    old_work->bounds.m[prev_cost][0] = group->world_position.n[prev_cost];

                    long member_index = initial_member;
                    long prev_dist = NONE;
                    while (member_index != NONE)
                    {
                        object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(member_index, 0xFFFFFFFFUL));
                        long old_cycle = object->recycling.next_recycling_group_member;
                        if (object->object.position.n[prev_cost] > group->world_position.n[prev_cost])
                        {
                            move_recycling_object_between_groups(member_index, prev_dist, group_index, prev_head);
                        }
                        else
                        {
                            prev_dist = member_index;
                        }
                        member_index = old_cycle;
                    }

                    if (prev_diff->member_count == 0)
                    {
                        datum_delete(recycling_groups, prev_head);
                        recycling_workspace->group_count--;
                        assert_tag_debug_untracked_jul_11_2011(516, recycling_workspace->group_count >= 0);
                    }
                    if (group->member_count == 0)
                    {
                        datum_delete(recycling_groups, group_index);
                        workspace_entry->group_index = prev_head;
                        workspace_entry->bounds = old_work->bounds;
                        recycling_workspace->group_count--;
                        assert_tag_debug_untracked_jul_11_2011(526, recycling_workspace->group_count >= 0);
                        group_index = prev_head;
                        group = prev_diff;
                        initial_member = group->first_member;
                    }
                    subdivided = true;
                }
            }
        }
    }

    long root_group_index = workspace_entry->group_index;
    s_recycling_group * final_group = static_cast<s_recycling_group *>(datum_get(recycling_groups, root_group_index));
    if (final_group->member_count != 0)
    {
        set_real_rectangle3d(&workspace_entry->bounds, 3.402823466e+38f, -3.402823466e+38f, 3.402823466e+38f, -3.402823466e+38f, 3.402823466e+38f, -3.402823466e+38f);
        long member_index = final_group->first_member;
        while (member_index != NONE)
        {
            object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(member_index, 0xFFFFFFFFUL));
            real_rectangle3d_enclose_point(&workspace_entry->bounds, &object->object.position);
            member_index = object->recycling.next_recycling_group_member;
        }
        rectangle3d_center(&workspace_entry->bounds, &final_group->world_position);
    }
}

void objects_recycling_update_membership(s_recycling_workspace * recycling_workspace)
{
    assert_tag_debug_untracked_jul_11_2011(562, recycling_workspace);
    RECYCLING_PROFILE_SCOPE_NAMED(update_membership, "objects_recycling_update_membership", 564);

    if (!recycling_workspace->initialized)
    {
        recycling_workspace->initialized = true;
        c_data_iterator<s_recycling_group> prev_position;
        prev_position.begin(recycling_groups);
        while (prev_position.next())
        {
            datum_delete(recycling_groups, prev_position.get_index());
        }

        recycling_workspace->group_count = 0;
        long prev_path = datum_new(recycling_groups);
        if (prev_path != NONE)
        {
            s_recycling_group * prev_origin = static_cast<s_recycling_group *>(datum_get(recycling_groups, prev_path));
            prev_origin->first_member = NONE;
            prev_origin->member_count = 0;
            recycling_workspace->group_count = 1;
            recycling_workspace->entries[0].group_index = prev_path;
            set_real_rectangle3d(
                &recycling_workspace->entries[0].bounds,
                3.402823466e+38f,
                -3.402823466e+38f,
                3.402823466e+38f,
                -3.402823466e+38f,
                3.402823466e+38f,
                -3.402823466e+38f);

            c_data_iterator<s_recycling_group> pair_iterator;
            long object_index = objects_get_first_garbage_object();
            while (object_index != NONE)
            {
                object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL));
                object->object.recycling_flags.set(_object_recycling_visited_bit, false);
                object->recycling.parent_recycling_group = NONE;
                object->recycling.next_recycling_group_member = NONE;

                if (simulation_query_object_is_predicted(object_index))
                {
                }
                else if (object->object.parent_object_index != NONE)
                {
                }
                else
                {
                    long prev_valid = prev_origin->first_member;
                    prev_origin->first_member = object_index;
                    prev_origin->member_count++;
                    object->recycling.parent_recycling_group = prev_path;
                    object->recycling.next_recycling_group_member = prev_valid;
                    real_rectangle3d_enclose_point(&recycling_workspace->entries[0].bounds, &object->object.position);
                }
                object_index = objects_get_next_garbage_object(object_index);
            }

            if (prev_origin->member_count != 0)
            {
                RECYCLING_PROFILE_SCOPE_NAMED(build_groups, "objects_recycling_build_groups", 630);
                recycling_workspace->group_count = 1;
                recycling_workspace->entries[0].group_index = prev_path;
                for (long prev_index = 0; prev_index < recycling_workspace->group_count; prev_index++)
                {
                    objects_recycling_group_process(recycling_workspace, prev_index);
                    assert_tag_debug_untracked_jul_11_2011(640, recycling_workspace->group_count <= k_recycling_max_groups);
                }
            }
            else
            {
                datum_delete(recycling_groups, prev_path);
            }

            prev_position.begin(recycling_groups);
            while (prev_position.next())
            {
                long group_a_index = prev_position.get_index();
                s_recycling_group * group_a = prev_position.get_datum();
                assert_tag_debug_untracked_jul_11_2011(656, group_a != NULL);
                assert_tag_debug_untracked_jul_11_2011(657, group_a_index != NONE);

                pair_iterator = prev_position;
                while (pair_iterator.next())
                {
                    long group_b_index = pair_iterator.get_index();
                    s_recycling_group * group_b = pair_iterator.get_datum();
                    assert_tag_debug_untracked_jul_11_2011(664, group_b != NULL);
                    assert_tag_debug_untracked_jul_11_2011(665, group_b_index != NONE);
                    assert_tag_debug_untracked_jul_11_2011(666, group_b != group_a);

                    float prev_group = distance_squared3d(&group_a->world_position, &group_b->world_position);
                    if (prev_group < k_recycling_min_group_distance_squared)
                    {
                        long prev_cluster = NONE;
                        long prev_alpha = group_a->first_member;
                        while (prev_alpha != NONE)
                        {
                            object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(prev_alpha, 0xFFFFFFFFUL));
                            long next_index = object->recycling.next_recycling_group_member;
                            float distance_a = distance_squared3d(&group_a->world_position, &object->object.position);
                            float distance_b = distance_squared3d(&group_b->world_position, &object->object.position);
                            if (distance_b < distance_a)
                            {
                                move_recycling_object_between_groups(prev_alpha, prev_cluster, group_a_index, group_b_index);
                            }
                            else
                            {
                                prev_cluster = prev_alpha;
                            }
                            prev_alpha = next_index;
                        }

                        prev_cluster = NONE;
                        prev_alpha = group_b->first_member;
                        while (prev_alpha != NONE)
                        {
                            object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(prev_alpha, 0xFFFFFFFFUL));
                            long next_index = object->recycling.next_recycling_group_member;
                            float distance_a = distance_squared3d(&group_a->world_position, &object->object.position);
                            float distance_b = distance_squared3d(&group_b->world_position, &object->object.position);
                            if (distance_a < distance_b)
                            {
                                move_recycling_object_between_groups(prev_alpha, prev_cluster, group_b_index, group_a_index);
                            }
                            else
                            {
                                prev_cluster = prev_alpha;
                            }
                            prev_alpha = next_index;
                        }

                    }
                    if (group_b->member_count == 0)
                    {
                        datum_delete(recycling_groups, group_b_index);
                    }
                }

                if (group_a->member_count == 0)
                {
                    datum_delete(recycling_groups, group_a_index);
                }
            }
        }
    }
}

void sort_recycling_entry_list(s_recycling_workspace * recycling_workspace)
{
    assert_tag_debug_untracked_jul_11_2011(760, recycling_workspace);
    assert_tag_debug_untracked_jul_11_2011(761, recycling_workspace->group_count>= 0 && recycling_workspace->group_count <= k_recycling_max_groups);

    if (recycling_workspace && recycling_workspace->group_count)
    {
        qsort(
            recycling_workspace->entries,
            recycling_workspace->group_count,
            sizeof(s_recycling_workspace_entry),
            sort_recycling_entry_descending);
    }
}

int __cdecl sort_recycling_entry_descending(void const * entry_a, void const * entry_b)
{
    long const * key_a = static_cast<long const *>(entry_a);
    long const * key_b = static_cast<long const *>(entry_b);
    return *key_a == *key_b ? 0 : (*key_a > *key_b ? -1 : 1);
}

float closest_player_distance_squared(real_point3d const * test_point, real_point3d const * player_positions, long player_count)
{
    assert_tag_debug_untracked_jul_11_2011(775, test_point);
    float closest = 32767.0f;
    for (long player_index = 0; player_index < player_count; player_index++)
    {
        float dist_sq = distance_squared3d(&player_positions[player_index], test_point);
        closest = (closest > dist_sq) ? dist_sq : closest;
    }
    return closest;
}

long get_player_head_positions(real_point3d * player_positions, long maximum_count)
{
    long count = 0;
    for (long player_index = data_next_index(player_data, NONE);
         player_index != NONE && count < maximum_count;
         player_index = data_next_index(player_data, player_index))
    {
        player_datum * player = static_cast<player_datum *>(datum_get(player_data, player_index));
        if (player->unit_index != NONE)
        {
            unit_get_head_position(player->unit_index, &player_positions[count]);
            count++;
        }
    }
    return count;
}

void prepare_recycling_group_list(s_recycling_workspace * recycling_workspace)
{
    c_data_iterator<s_recycling_group> group_iter;
    real_point3d eye_positions[k_recycling_max_player_heads];
    long head_count;

    RECYCLING_PROFILE_SCOPE("prepare_recycling_group_list", 810);
    assert_tag_debug_untracked_jul_11_2011(811, recycling_workspace);

    recycling_workspace->group_count = 0;
    group_iter.begin(recycling_groups);
    head_count = get_player_head_positions(eye_positions, k_recycling_max_player_heads);

    while (group_iter.next() && recycling_workspace->group_count < k_recycling_max_groups)
    {
        s_recycling_group * group = group_iter.get_datum();
        if (group->member_count > 0)
        {
            float sq_dist = closest_player_distance_squared(&group->world_position, eye_positions, head_count);
            long integer_dist = static_cast<long>(sq_dist);
            integer_dist = static_cast<long>(PIN(integer_dist * 100.0f, 0.0f, 32767.0f));

            assert_tag_debug_untracked_jul_11_2011(835, recycling_workspace->group_count<k_recycling_max_groups);
            recycling_workspace->entries[recycling_workspace->group_count].group_index = group_iter.get_index();
            recycling_workspace->entries[recycling_workspace->group_count++].sort_key =
                (static_cast<long>(group->member_count) << 16) + integer_dist;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(842, group->member_count == 0);
            datum_delete(recycling_groups, group_iter.get_index());
        }
    }

    if (recycling_workspace->group_count > 1)
    {
        sort_recycling_entry_list(recycling_workspace);
    }
}

void update_recycling_group_list(s_recycling_workspace * recycling_workspace)
{
    RECYCLING_PROFILE_SCOPE("update_recycling_group_list", 856);
    assert_tag_debug_untracked_jul_11_2011(857, recycling_workspace);
    assert_tag_debug_untracked_jul_11_2011(860, recycling_workspace->group_count <= k_recycling_max_groups);

    for (long entry_index = 0; entry_index < recycling_workspace->group_count; entry_index++)
    {
        if (recycling_workspace->entries[entry_index].group_index != NONE)
        {
            s_recycling_group * group = static_cast<s_recycling_group *>(
                datum_get(recycling_groups, recycling_workspace->entries[entry_index].group_index));
            recycling_workspace->entries[entry_index].sort_key &= 0xFFFF;
            recycling_workspace->entries[entry_index].sort_key |= static_cast<long>(group->member_count) << 16;
        }
        else
        {
            recycling_workspace->entries[entry_index].sort_key = 0;
        }
    }

    if (recycling_workspace->group_count > 1)
    {
        sort_recycling_entry_list(recycling_workspace);
    }
}

long setup_recycling_workspace(long flags, unsigned char * working_memory, long working_memory_size, bool * more_to_release, char * debug_buffer, long debug_buffer_size)
{
    RECYCLING_PROFILE_SCOPE("setup_recycling_workspace", 926);
    assert_tag_debug_untracked_jul_11_2011(928, working_memory);
    assert_tag_debug_untracked_jul_11_2011(929, working_memory_size >= sizeof(s_recycling_workspace));

    s_recycling_workspace * recycling_workspace = reinterpret_cast<s_recycling_workspace *>(working_memory);
    objects_recycling_update_membership(recycling_workspace);
    prepare_recycling_group_list(recycling_workspace);
    if (more_to_release)
    {
        *more_to_release = false;
    }
    return 0;
}

long find_worst_object_in_group(long flags, s_recycling_group const * group, long current_time)
{
    long worst_object_index = NONE;
    long worst_recycling_time = 0x7FFFFFFF;

    if (group->member_count != 0)
    {
        for (long object_index = group->first_member;
             object_index != NONE; )
        {
            object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL));
            object_header_datum * old_metric = static_cast<object_header_datum *>(datum_get(object_header_data, object_index));
            long old_test = object->recycling.recycling_time;
            if (old_test < worst_recycling_time)
            {
                if (!object->object.recycling_flags.test(_object_recycling_visited_bit))
                {
                    object->object.recycling_flags.set(_object_recycling_visited_bit, true);
                    object->object.recycling_flags.set(_object_recycling_over_age_bit, old_test >= current_time);
                    object->object.recycling_flags.set(_object_recycling_visible_bit, object_visible_to_any_player(object_index));
                }

                if ((!(flags & 4) || (old_metric->flags & 1)) &&
                    ((flags & 1) || !object->object.recycling_flags.test(_object_recycling_over_age_bit)) &&
                    ((flags & 2) || !object->object.recycling_flags.test(_object_recycling_visible_bit)))
                {
                    worst_recycling_time = old_test;
                    worst_object_index = object_index;
                }
            }
            object_index = object->recycling.next_recycling_group_member;
        }
    }

    return worst_object_index;
}

void recycling_release_object(long object_index)
{
    if (object_index != NONE)
    {
        long hist_index;
        object_datum * target_obj;
        target_obj = static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL));
        object_activation_regions_add_region(object_index, false);
        if (((1 << target_obj->object.m_object_identifier.get_type()) & 0x1003) != 0 &&
            !target_obj->object.damage_flags.test(static_cast<e_object_damage_flags>(2)))
        {
            generate_event(_event_warning, "WARNING: garbage collecting a living unit (%s)", object_describe(object_index));
        }

        if (g_recycling_history_ring.full())
        {
            g_recycling_history_ring.remove_element();
        }
        hist_index = g_recycling_history_ring.add_element();
        g_recycling_history_storage[hist_index].radius = target_obj->object.object_bounding_radius;
        g_recycling_history_storage[hist_index].position = target_obj->object.position;

        object_set_garbage(object_index, _object_garbage_none);
        g_object_deletion_timer.start();
        object_delete_immediately(object_index);
        g_object_deletion_timer.hold();
    }
}

long recycle_worst_object_available(long flags, unsigned char * working_memory, long working_memory_size, bool * more_to_release, char * debug_buffer, long debug_buffer_size)
{
    RECYCLING_PROFILE_SCOPE("recycle_worst_object_available", 1050);
    assert_tag_debug_untracked_jul_11_2011(1051, more_to_release);
    *more_to_release = false;

    long object_index = NONE;
    long released_count = 0;

    assert_tag_debug_untracked_jul_11_2011(1056, working_memory);
    assert_tag_debug_untracked_jul_11_2011(1057, working_memory_size >= sizeof(s_recycling_workspace));
    s_recycling_workspace * recycling_workspace = reinterpret_cast<s_recycling_workspace *>(working_memory);
    assert_tag_debug_untracked_jul_11_2011(1060, recycling_workspace->group_count <= k_recycling_max_groups);

    if (recycling_workspace->group_count > 0)
    {
        update_recycling_group_list(recycling_workspace);
        long current_time = game_time_get();
        for (long entry_index = 0;
             object_index == NONE && entry_index < recycling_workspace->group_count;
             entry_index++)
        {
            if (recycling_workspace->entries[entry_index].group_index != NONE)
            {
                long group_index = recycling_workspace->entries[entry_index].group_index;
                s_recycling_group * group = static_cast<s_recycling_group *>(datum_get(recycling_groups, group_index));
                object_index = find_worst_object_in_group(flags, group, current_time);
            }
        }

        if (object_index != NONE)
        {
            recycling_release_object(object_index);
            released_count++;
            *more_to_release = true;
        }
    }

    return released_count;
}

c_recycling_tolerance_flags recycling_get_tolerance_flags(void)
{
    c_recycling_tolerance_flags prev_award;
    long prev_block;
    long prev_work;
    long prev_round;
    prev_award.clear();
    prev_work = objects_get_contiguous_free_memory_size();
    prev_round = objects_get_free_object_header_count();
    prev_block = objects_get_active_garbage_count();

    prev_award.set(_recycling_tolerance_memory_bit, prev_work < k_recycling_free_memory_trigger);
    prev_award.set(_recycling_tolerance_headers_bit, prev_round < k_recycling_free_object_headers_trigger);
    prev_award.set(_recycling_tolerance_garbage_count_bit, prev_block > k_recycling_active_garbage_trigger);
    prev_award.set(_recycling_tolerance_critical_bit, prev_work < k_recycling_free_memory_critical || prev_round < k_recycling_free_object_headers_critical);
    return prev_award;
}

c_recycling_tolerance_flags recycling_get_target_flags(c_recycling_tolerance_flags tolerance_flags)
{
    c_recycling_tolerance_flags prev_mark;
    long prev_cell;
    long prev_test;
    long prev_member;
    prev_mark.clear();
    prev_test = objects_get_contiguous_free_memory_size();
    prev_member = objects_get_free_object_header_count();
    prev_cell = objects_get_active_garbage_count();

    prev_mark.set(_recycling_tolerance_memory_bit, tolerance_flags.test(_recycling_tolerance_memory_bit) && prev_test < k_recycling_free_memory_target);
    prev_mark.set(_recycling_tolerance_headers_bit, tolerance_flags.test(_recycling_tolerance_headers_bit) && prev_member < k_recycling_free_object_headers_target);
    prev_mark.set(_recycling_tolerance_garbage_count_bit, tolerance_flags.test(_recycling_tolerance_garbage_count_bit) && prev_cell > k_recycling_active_garbage_target);
    prev_mark.set(_recycling_tolerance_critical_bit, prev_test < k_recycling_free_memory_critical || prev_member < k_recycling_free_object_headers_critical);
    return prev_mark;
}

void objects_recycling_update(e_recycling_methods recycling_method)
{
    long old_origin = k_recycling_working_memory_buffer_size;
    assert_tag_debug_untracked_jul_11_2011(1126, k_recycling_working_memory_buffer_size >= sizeof(s_recycling_workspace));
    unsigned char old_tint[k_recycling_working_memory_buffer_count][k_recycling_working_memory_buffer_size];
    s_recycling_workspace * old_field = reinterpret_cast<s_recycling_workspace *>(old_tint[0]);
    old_field->initialized = false;
    old_field->group_count = 0;

    if (recycling_method != _recycling_method_normal)
    {
        setup_recycling_workspace(0, reinterpret_cast<unsigned char *>(old_field), k_recycling_working_memory_buffer_size, NULL, NULL, 0);
        long old_height = 0;
        switch (recycling_method)
        {
        case _recycling_method_forced_all_visible:
            old_height = 1;
            break;
        case _recycling_method_forced_all_offscreen:
            old_height = 3;
            break;
        default:
            old_height = 0;
            break;
        }

        bool more_to_release = true;
        long total_released = 0;
        while (more_to_release)
        {
            char debug_buffer[512];
            total_released += recycle_worst_object_available(
                old_height,
                reinterpret_cast<unsigned char *>(old_field),
                k_recycling_working_memory_buffer_size,
                &more_to_release,
                debug_buffer,
                sizeof(debug_buffer));
            more_to_release &= (total_released != 0);
        }

        char const * prev_bounds = (recycling_method == _recycling_method_forced_all_offscreen) ? "FORCED_ALL_VISIBLE" : "FORCED_ALL_OFFSCREEN";
        generate_event(_event_warning, "objects:garbage:%s:recycled_%d", prev_bounds, total_released);
    }
    else
    {
        c_recycling_tolerance_flags old_count = recycling_get_tolerance_flags();
        if (!old_count.is_clear())
        {
            RECYCLING_PROFILE_SCOPE("objects_recycling_handle_tolerances", 1160);
            c_stop_watch old_lookup;
            old_lookup.start();
            g_object_deletion_timer.stop();

            long objects_deleted = 0;
            long prev_type = 0;
            bool next_data = old_count.test(_recycling_tolerance_critical_bit);

            char prev_other[1024];
            char next_record[4096];
            csnzprintf(
                prev_other,
                sizeof(prev_other),
                "START<%s%sMemory %d, %sObjects %d, %sActive %d>",
                old_count.test(_recycling_tolerance_critical_bit) ? "CRITICAL " : "",
                old_count.test(_recycling_tolerance_memory_bit) ? "*" : "",
                objects_get_contiguous_free_memory_size(),
                old_count.test(_recycling_tolerance_headers_bit) ? "*" : "",
                objects_get_free_object_header_count(),
                old_count.test(_recycling_tolerance_garbage_count_bit) ? "*" : "",
                objects_get_active_garbage_count());
            csnzprintf(next_record, sizeof(next_record), "HISTORY:");

            if (old_count.test(_recycling_tolerance_memory_bit))
            {
                prev_type += objects_compact_memory_pool();
            }

            c_recycling_tolerance_flags target_flags = recycling_get_target_flags(old_count);
            char message_buffer[512];
            for (long old_right = 0; !target_flags.is_clear() && old_right < NUMBEROF(k_recycling_functions); old_right++)
            {
                s_recycling_function const * recycle_function = &k_recycling_functions[old_right];
                assert_tag_debug_untracked_jul_11_2011(1205, recycle_function->function != NULL);
                if (recycle_function->tolerance_mask & target_flags.get_unsafe())
                {
                    c_stop_watch prev_amount;
                    prev_amount.start();
                    long reclaimed_memory;
                    unsigned char * workspace = NULL;
                    long prev_final = 0;
                    if (recycle_function->buffer_index >= 0 && recycle_function->buffer_index < k_recycling_working_memory_buffer_count)
                    {
                        workspace = old_tint[recycle_function->buffer_index];
                        prev_final = k_recycling_working_memory_buffer_size;
                    }

                    if (recycle_function->setup_function)
                    {
                        recycle_function->setup_function(recycle_function->flags, workspace, k_recycling_working_memory_buffer_size);
                    }

                    if (debug_object_recycling)
                    {
                        csnzappendf(next_record, sizeof(next_record), "[%s]", recycle_function->name);
                    }

                    reclaimed_memory = 0;
                    long prev_edge = 0;
                    bool next_item = false;
                    bool continue_releasing = (recycle_function->tolerance_mask & target_flags.get_unsafe()) != 0;
                    while (continue_releasing)
                    {
                        long new_other = recycle_function->function(
                            recycle_function->flags,
                            workspace,
                            k_recycling_working_memory_buffer_size,
                            &continue_releasing,
                            message_buffer,
                            sizeof(message_buffer));
                        continue_releasing &= (new_other != 0);
                        objects_deleted += new_other;
                        prev_edge += new_other;
                        if (new_other != 0)
                        {
                            next_item = true;
                            if ((objects_deleted % 16) == 0 && target_flags.test(_recycling_tolerance_memory_bit))
                            {
                                reclaimed_memory += objects_compact_memory_pool();
                                next_item = false;
                            }
                        }
                        target_flags = recycling_get_target_flags(old_count);
                        continue_releasing &= ((recycle_function->tolerance_mask & target_flags.get_unsafe()) != 0);
                    }

                    if (next_item && target_flags.test(_recycling_tolerance_memory_bit))
                    {
                        reclaimed_memory += objects_compact_memory_pool();
                        next_item = false;
                    }
                    prev_type += reclaimed_memory;

                    if (debug_object_recycling)
                    {
                        float new_copy = prev_amount.total_elapsed_time_in_seconds() * 1000.0f;
                        prev_amount.stop();
                        csnzappendf(next_record, sizeof(next_record), "<released(%d), compacted(+%d), time(%.02fms)> ", prev_edge, reclaimed_memory, new_copy);
                    }

                    target_flags = recycling_get_target_flags(old_count);
                }
            }

            old_count = recycling_get_tolerance_flags();
            csnzappendf(
                prev_other,
                sizeof(prev_other),
                "END<%s%sMemory %d, %sObjects %d, %sActive %d>",
                old_count.test(_recycling_tolerance_critical_bit) ? "CRITICAL " : "",
                old_count.test(_recycling_tolerance_memory_bit) ? "*" : "",
                objects_get_contiguous_free_memory_size(),
                old_count.test(_recycling_tolerance_headers_bit) ? "*" : "",
                objects_get_free_object_header_count(),
                old_count.test(_recycling_tolerance_garbage_count_bit) ? "*" : "",
                objects_get_active_garbage_count());

            float next_desc = old_lookup.total_elapsed_time_in_seconds() * 1000.0f;
            old_lookup.stop();
            float old_bucket = g_object_deletion_timer.total_elapsed_time_in_seconds() * 1000.0f;
            g_object_deletion_timer.stop();
            csnzappendf(prev_other, sizeof(prev_other), "SUMMARY:<released(%d), compacted(+%d), time(%.02fms), obj_delete(%.02fms)> ", objects_deleted, prev_type, next_desc, old_bucket);

            {
            bool prev_check = false;
            if (debug_object_recycling)
            {
                prev_check = true;
            }
            else if (next_data)
            {
                prev_check = game_time_get() >= g_last_critical_report_time + game_seconds_integer_to_ticks(5);
            }

            if (prev_check)
            {
                generate_event(
                    _event_warning,
                    "objects:garbage:%s:%s:%s%s",
                    old_count.test(_recycling_tolerance_critical_bit)
                        ? "CRITICAL"
                        : (old_count.is_clear() ? "COLLECTED" : "WARNING"),
                    prev_other,
                    next_record,
                    debug_object_recycling ? "[end]" : "(no history recorded)");
                g_last_critical_report_time = game_time_get();
            }
            }
        }
    }

    update_active_recycling_volumes(old_field);
    objects_recycling_render(old_field);
}

void object_recycling_reset_volume_list(void)
{
    assert_tag_debug_untracked_jul_11_2011(1374, recycling_volumes);
    recycling_volumes->recycling_volume_free_list_top = 0;
    recycling_volumes->recycling_volume_list_top = NONE;
    long volume_count = k_recycling_max_volumes;
    for (long index = 0; index < k_recycling_max_volumes; index++)
    {
        recycling_volumes->recycling_volume_members[index].previous_volume = index - 1;
        recycling_volumes->recycling_volume_members[index].next_volume = index + 1;
        recycling_volumes->recycling_volume_members[index].trigger_volume_index = NONE;
    }
    recycling_volumes->recycling_volume_members[0].previous_volume = NONE;
    recycling_volumes->recycling_volume_members[k_recycling_max_volumes - 1].next_volume = NONE;
}

void object_recycling_switch_lists(long volume_index, long * top_of_source_list, long * top_of_dest_list)
{
    assert_tag_debug_untracked_jul_11_2011(1394, recycling_volumes);
    assert_tag_debug_untracked_jul_11_2011(1395, top_of_source_list);
    assert_tag_debug_untracked_jul_11_2011(1396, top_of_dest_list);
    assert_tag_debug_untracked_jul_11_2011(1397, volume_index>=0 && volume_index<NUMBEROF(recycling_volumes->recycling_volume_members));
    assert_tag_debug_untracked_jul_11_2011(1398, *top_of_dest_list != volume_index);

    s_recycling_volume_member * volume = &recycling_volumes->recycling_volume_members[volume_index];
    if (volume->previous_volume != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(1404, volume->previous_volume>=0 && volume->previous_volume<NUMBEROF(recycling_volumes->recycling_volume_members));
        recycling_volumes->recycling_volume_members[volume->previous_volume].next_volume = volume->next_volume;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(1409, *top_of_source_list == volume_index);
        *top_of_source_list = NONE;
    }

    if (volume->next_volume != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(1414, volume->next_volume>=0 && volume->next_volume<NUMBEROF(recycling_volumes->recycling_volume_members));
        recycling_volumes->recycling_volume_members[volume->next_volume].previous_volume = volume->previous_volume;
    }

    volume->previous_volume = NONE;
    volume->next_volume = *top_of_dest_list;
    if (volume->next_volume != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(1424, volume->next_volume>=0 && volume->next_volume<NUMBEROF(recycling_volumes->recycling_volume_members));
        recycling_volumes->recycling_volume_members[volume->next_volume].previous_volume = volume_index;
    }
    *top_of_dest_list = volume_index;
}

void object_recycling_system_add_volume_by_type(long trigger_volume_index, long max_count, long time_seconds, long type_mask)
{
    if (trigger_volume_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(1439, recycling_volumes);
        if (recycling_volumes->recycling_volume_free_list_top == NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(1444, recycling_volumes->recycling_volume_list_top != NONE);
            long oldest_volume_index = recycling_volumes->recycling_volume_list_top;
            long current_volume_index;
            long oldest_expiration_time = recycling_volumes->recycling_volume_members[oldest_volume_index].expiration_time;
            current_volume_index = recycling_volumes->recycling_volume_members[oldest_volume_index].next_volume;
            while (current_volume_index != NONE)
            {
                if (recycling_volumes->recycling_volume_members[current_volume_index].expiration_time < oldest_expiration_time)
                {
                    oldest_expiration_time = recycling_volumes->recycling_volume_members[current_volume_index].expiration_time;
                    oldest_volume_index = current_volume_index;
                }
                current_volume_index = recycling_volumes->recycling_volume_members[current_volume_index].next_volume;
            }
            object_recycling_switch_lists(
                oldest_volume_index,
                &recycling_volumes->recycling_volume_list_top,
                &recycling_volumes->recycling_volume_free_list_top);
        }

        assert_tag_debug_untracked_jul_11_2011(1465, recycling_volumes->recycling_volume_free_list_top != NONE);
        long volume_index = recycling_volumes->recycling_volume_free_list_top;
        object_recycling_switch_lists(
            volume_index,
            &recycling_volumes->recycling_volume_free_list_top,
            &recycling_volumes->recycling_volume_list_top);

        recycling_volumes->recycling_volume_members[volume_index].trigger_volume_index = trigger_volume_index;
        recycling_volumes->recycling_volume_members[volume_index].expiration_time = game_time_get() + time_seconds * game_tick_rate();
        recycling_volumes->recycling_volume_members[volume_index].max_count = max_count;
        recycling_volumes->recycling_volume_members[volume_index].type_mask = type_mask ? type_mask : NONE;
    }
}

void object_recycling_system_add_volume(long trigger_volume_index, long max_count, long time_seconds)
{
    object_recycling_system_add_volume_by_type(trigger_volume_index, max_count, time_seconds, NONE);
}

void update_active_recycling_volumes(s_recycling_workspace * recycling_workspace)
{
    s_recycling_group_buffer volume_groups;
    volume_groups.count = 0;
    assert_tag_debug_untracked_jul_11_2011(1502, recycling_workspace);
    assert_tag_debug_untracked_jul_11_2011(1503, recycling_volumes);
    if (recycling_volumes->recycling_volume_list_top != NONE)
    {
        setup_recycling_workspace(0, reinterpret_cast<unsigned char *>(recycling_workspace), sizeof(s_recycling_workspace), NULL, NULL, 0);
        if (recycling_workspace->group_count > 0)
        {
            long sys_time = game_time_get();
            long volume_index = recycling_volumes->recycling_volume_list_top;
            while (volume_index != NONE)
            {
                vassert_tag_debug_untracked_jul_11_2011(1518, VALID_INDEX(volume_index, NUMBEROF(recycling_volumes->recycling_volume_members)), "VALID_INDEX(recycling_volume, NUMBEROF(recycling_volumes->recycling_volume_members))");
                s_recycling_volume_member * active_volume = &recycling_volumes->recycling_volume_members[volume_index];
                long chain_idx = active_volume->next_volume;
                long ticks_left = active_volume->expiration_time - sys_time;
                long limit_count = active_volume->max_count;
                long class_mask = active_volume->type_mask;
                scenario_trigger_volume const * trig_volume = static_cast<scenario_trigger_volume const *>(
                    tag_block_get_element_with_size(&global_scenario_get()->trigger_volumes, active_volume->trigger_volume_index, sizeof(scenario_trigger_volume)));

                real_point3d center;
                if (trigger_volume_get_center(*trig_volume, &center))
                {
                    float radius = trigger_volume_get_radius(*trig_volume);
                    if (recycling_workspace->group_count < k_recycling_max_groups)
                    {
                        long volume_group_index = datum_new(recycling_groups);
                        if (volume_group_index != NONE)
                        {
                            s_recycling_group * volume_group = static_cast<s_recycling_group *>(datum_get(recycling_groups, volume_group_index));
                            assert_tag_debug_untracked_jul_11_2011(1542, recycling_workspace->group_count < k_recycling_max_groups);
                            long existing_group_count = recycling_workspace->group_count;
                            s_recycling_workspace_entry * volume_entry = &recycling_workspace->entries[recycling_workspace->group_count];
                            recycling_workspace->group_count++;
                            volume_entry->group_index = volume_group_index;
                            volume_group->first_member = NONE;
                            volume_group->member_count = 0;
                            volume_group->world_position = center;
                            set_real_rectangle3d(
                                &volume_entry->bounds,
                                center.x - radius,
                                center.x + radius,
                                center.y - radius,
                                center.y + radius,
                                center.z - radius,
                                center.z + radius);

                            for (long entry_index = 0; entry_index < existing_group_count; entry_index++)
                            {
                                s_recycling_workspace_entry * entry = &recycling_workspace->entries[entry_index];
                                if (real_rectangle3d_compute_intersection(&volume_entry->bounds, &entry->bounds, NULL))
                                {
                                    s_recycling_group * group = static_cast<s_recycling_group *>(datum_get(recycling_groups, entry->group_index));
                                    long member_index = group->first_member;
                                    long previous_index = NONE;
                                    while (member_index != NONE)
                                    {
                                        object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(member_index, 0xFFFFFFFFUL));
                                        long next_index = object->recycling.next_recycling_group_member;
                                        if ((class_mask & (1 << object->object.m_object_identifier.get_type())) != 0 &&
                                            scenario_trigger_volume_test_point(active_volume->trigger_volume_index, &object->object.position))
                                        {
                                            move_recycling_object_between_groups(member_index, previous_index, object->recycling.parent_recycling_group, volume_group_index);
                                        }
                                        else
                                        {
                                            previous_index = member_index;
                                        }
                                        member_index = next_index;
                                    }
                                }
                            }

                            if (volume_group->member_count > limit_count)
                            {
                                long drop_count = volume_group->member_count - limit_count;
                                long pass_idx = 0;
                                long iter_count = 3;
                                long pass_bits[3] = { 0, 1, 3 };
                                if (ticks_left > 0 && drop_count > 0)
                                {
                                    if (drop_count > ticks_left)
                                    {
                                        drop_count /= ticks_left;
                                    }
                                    else if (ticks_left > drop_count)
                                    {
                                        long interval = ticks_left / drop_count;
                                        drop_count = (sys_time % interval) == 0 ? 1 : 0;
                                    }
                                    else
                                    {
                                        drop_count = 1;
                                    }

                                    if (drop_count > 0 && debug_object_recycling)
                                    {
                                        generate_event(
                                            _event_warning,
                                            "volume(%s) max_count(%d) has %d objects - trying to remove %d objects",
                                            string_id_get_string_const(trig_volume->name),
                                            limit_count,
                                            volume_group->member_count,
                                            drop_count);
                                    }
                                }

                                while (drop_count > 0 && pass_idx < 3)
                                {
                                    long worst_object_index = find_worst_object_in_group(pass_bits[pass_idx], volume_group, sys_time);
                                    if (worst_object_index != NONE)
                                    {
                                        if (debug_object_recycling)
                                        {
                                            generate_event(_event_warning, "    removing worst object '%s'", object_describe(worst_object_index));
                                        }
                                        recycling_release_object(worst_object_index);
                                        drop_count--;
                                    }
                                    else
                                    {
                                        pass_idx++;
                                    }
                                }
                            }
                        }
                    }
                }

                if (ticks_left <= 0)
                {
                    object_recycling_switch_lists(
                        volume_index,
                        &recycling_volumes->recycling_volume_list_top,
                        &recycling_volumes->recycling_volume_free_list_top);
                }
                volume_index = chain_idx;
            }
        }
    }
}

long object_garbage_time_get(e_object_garbage_type type)
{
    long result;
    if (type >= 0 && type < k_garbage_collection_time_count)
    {
        s_garbage_collection_globals * scenario_globals = static_cast<s_garbage_collection_globals *>(
            tag_block_get_element_with_size(&global_scenario_get()->garbage_collection, 0, sizeof(s_garbage_collection_globals)));
        s_garbage_collection_globals * game_globals = static_cast<s_garbage_collection_globals *>(
            tag_block_get_element_with_size(&scenario_get_game_globals()->garbage_collection, 0, sizeof(s_garbage_collection_globals)));
        float seconds = scenario_globals->times[type] > 0.0f ? scenario_globals->times[type] : game_globals->times[type];
        result = game_seconds_to_ticks_round(seconds);
    }
    else
    {
        vassert_tag_debug_untracked_jul_11_2011(1694, type == k_object_garbage_immediate, "type==k_object_garbage_immediate");
        result = 0;
    }
    return result;
}

void postprocess_garbage_collection_globals(long game_globals_tag_index)
{
    s_game_globals * game_globals = static_cast<s_game_globals *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, game_globals_tag_index));
    if (game_globals->garbage_collection.count == 0)
    {
        long element_index = tag_block_add_element(&game_globals->garbage_collection);
        if (element_index != NONE)
        {
            s_garbage_collection_globals * garbage_globals = static_cast<s_garbage_collection_globals *>(
                tag_block_get_element_with_size(&game_globals->garbage_collection, element_index, sizeof(s_garbage_collection_globals)));
            for (long i = 0; i < k_garbage_collection_time_count; i++)
            {
                garbage_globals->times[i] = k_default_garbage_times[i];
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
