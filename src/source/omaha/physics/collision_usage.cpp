/* ---------- headers */

#include "omaha\physics\collision_usage.h"

#include <limits.h>
#include <ppcintrinsics.h>
#include <stdlib.h>
#include <string.h>

extern "C" void * __stdcall XMemCpy(void * destination, void const * source, unsigned long size);

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\interface\interface.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\main\main_time.h"
#include "omaha\physics\collision_bsp_definitions.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structures.h"
#include "omaha\text\font_cache.h"

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collision_usage.cpp"

static double const k_timebase_ticks_per_millisecond = 49875.0;

static unsigned long const k_collision_function_interesting_mask =
    FLAG(_collision_function_vector) |
    FLAG(_collision_function_vector_instanced_geometry) |
    FLAG(_collision_function_vector_objects) |
    FLAG(_collision_function_vector_bounds_object) |
    FLAG(_collision_function_vector_bounds_instance) |
    FLAG(_collision_function_vector_intersect_bsp_object) |
    FLAG(_collision_function_vector_intersect_bsp_instance);

/* ---------- definitions */

struct collision_log
{
    long calls;
    __int64 elapsed_time;
};

struct collision_function
{
    collision_log total_all_users;
    collision_log usage_by_user[NUMBER_OF_COLLISION_USER_TYPES];
};

struct collision_period
{
    bool reset_upon_next_use;
    bool valid;
    long period_count;
    collision_function function[NUMBER_OF_COLLISION_FUNCTION_TYPES];
};

struct collision_overall_usage
{
    short user_type;
    unsigned short pad;
    collision_log total_all_periods;
    collision_log usage_by_period[NUMBER_OF_COLLISION_TIME_PERIODS];
};

/* ---------- prototypes */

static short collision_log_get_current_period(void);
static void collision_log_store_period(short collision_period);
static int __cdecl collision_log_compare_users(void const * p1, void const * p2);
static void collision_log_format_usage(collision_log const * usage, char * buffer, long buffer_size);
static short collision_log_get_current_user(short collision_function);

template<typename t_bsp>
static long collision_log_function_from_bsp_internal(t_bsp const * bsp);

/* ---------- globals */

// Align to match retail .data placement (0x852821A8); structure_bsp_definitions.h
// transitively includes wrapped_arrays.h -> <new> -> <exception>, which emits
// static _bad_alloc_Message (4 B) at .data+0x00 and otherwise shifts this table
// by 4 B, inserting alignment padding before global_collision_user_names.
__declspec(align(8)) char const * global_collision_function_names[NUMBER_OF_COLLISION_FUNCTION_TYPES] =
{
    "vector",
    "vector-early-out",
    "vector-structure",
    "vector-water",
    "vector-instances",
    "vector-objects",
    "vector-bounds-object",
    "vector-bounds-instance",
    "vector-intersect-model",
    "vector-intersect-bsp-object",
    "vector-intersect-bsp-instance",
    "vector-intersect-bsp-structure",
};

char const * global_collision_user_names[NUMBER_OF_COLLISION_USER_TYPES] =
{
    "????",
    "ai-look",
    "ai-los",
    "ai-comm",
    "ai-fire",
    "ai-melee",
    "ai-path",
    "ai-move",
    "aim",
    "biped",
    "melee",
    "decal",
    "areadmg",
    "item",
    "obsrv",
    "particle",
    "pt-phys",
    "proj",
    "light",
    "sound",
    "veh",
    "ragdoll",
    "object",
    "ui",
    "effct",
    "debug",
    "unit",
    "creat-shad",
    "game-engine",
};

collision_period collision_usage_last_frame_buffer[k_collision_period_total + 1];
collision_period collision_usage_this_frame_buffer[k_collision_period_total + 1];
collision_period collision_usage_current;
short global_collision_periods[MAXIMUM_COLLISION_PERIOD_STACK_DEPTH];
short global_current_collision_users[MAXIMUM_COLLISION_USER_STACK_DEPTH];
bool collision_log_render_enable;
bool collision_log_detailed;
bool collision_log_extended;
bool collision_log_totals_only;
bool collision_log_time;
bool global_collision_log_enable;
bool global_collision_log_switch_pending;
bool global_collision_log_switch_pending_value;
short global_current_collision_user_depth;
short global_collision_period_depth;

/* ---------- public code */

void collision_log_initialize(void)
{
    memset(collision_usage_this_frame_buffer, 0, sizeof(collision_usage_this_frame_buffer));
    memset(collision_usage_last_frame_buffer, 0, sizeof(collision_usage_last_frame_buffer));

    assert_tag_debug_untracked_jul_11_2011(183, global_current_collision_user_depth==0);

    global_current_collision_users[global_current_collision_user_depth++] = _collision_user_unknown;
}

void collision_log_dispose(void)
{
}

bool collision_log_is_enabled(void)
{
    return global_collision_log_enable;
}

void collision_log_enable(bool enable)
{
    global_collision_log_switch_pending = true;
    global_collision_log_switch_pending_value = enable;
}

void collision_log_begin_frame(void)
{
    if (global_collision_log_switch_pending)
    {
        global_collision_log_enable = global_collision_log_switch_pending_value;
        global_collision_log_switch_pending = false;
    }
}

void collision_log_end_frame(void)
{
    XMemCpy(collision_usage_last_frame_buffer, collision_usage_this_frame_buffer, sizeof(collision_usage_this_frame_buffer));

    for (short time_period_index = 0; time_period_index < NUMBEROF(collision_usage_this_frame_buffer); time_period_index++)
    {
        collision_usage_this_frame_buffer[time_period_index].reset_upon_next_use = true;
    }
}

void collision_log_begin_period(short time_period)
{
    short current_period = collision_log_get_current_period();
    if (current_period != time_period)
    {
        collision_log_store_period(current_period);

        assert_tag_debug_untracked_jul_11_2011(258, (time_period >= 0) && (time_period < NUMBER_OF_COLLISION_TIME_PERIODS));
        assert_tag_debug_untracked_jul_11_2011(259, VALID_INDEX(global_collision_period_depth, MAXIMUM_COLLISION_PERIOD_STACK_DEPTH));

        global_collision_periods[global_collision_period_depth++] = time_period;
    }
}

void collision_log_end_period(void)
{
    short current_period = collision_log_get_current_period();

    assert_tag_debug_untracked_jul_11_2011(272, (current_period >= 0) && (current_period < NUMBER_OF_COLLISION_TIME_PERIODS));

    collision_log_store_period(current_period);

    assert_tag_debug_untracked_jul_11_2011(275, global_collision_period_depth>0);

    global_collision_period_depth--;
}

void collision_log_render(void)
{
    if (collision_log_render_enable)
    {
        char linebuf[2048];
        short function_index;
        short_rectangle2d frame_bounds;
        c_font_cache_mt_safe font_cache;

        interface_get_current_display_settings(NULL, NULL, NULL, &frame_bounds);

        short debug_string_position = frame_bounds.y1 - 50;

        for (function_index = NUMBER_OF_COLLISION_FUNCTION_TYPES - 1; function_index >= 0; function_index--)
        {
            bool recorded = false;
            short time_period_index;

            if (!TEST_BIT(k_collision_function_interesting_mask, function_index) && !collision_log_extended)
            {
                continue;
            }

            for (time_period_index = 0; time_period_index < NUMBER_OF_COLLISION_TIME_PERIODS; time_period_index++)
            {
                if (collision_usage_last_frame_buffer[time_period_index].valid &&
                    collision_usage_last_frame_buffer[time_period_index].function[function_index].total_all_users.calls > 0)
                {
                    recorded = true;
                }
            }

            if (recorded)
            {
                collision_overall_usage overall_usage[NUMBER_OF_COLLISION_USER_TYPES];
                collision_overall_usage total_usage;

                memset(&total_usage, 0, sizeof(total_usage));
                memset(overall_usage, 0, sizeof(overall_usage));

                for (short user_type_index = 0; user_type_index < NUMBER_OF_COLLISION_USER_TYPES; user_type_index++)
                {
                    overall_usage[user_type_index].user_type = user_type_index;

                    if (user_type_index == _collision_user_debugging && !collision_log_extended)
                    {
                        continue;
                    }

                    for (time_period_index = 0; time_period_index < NUMBER_OF_COLLISION_TIME_PERIODS; time_period_index++)
                    {
                        if (collision_usage_last_frame_buffer[time_period_index].valid)
                        {
                            overall_usage[user_type_index].usage_by_period[time_period_index] =
                                collision_usage_last_frame_buffer[time_period_index].function[function_index].usage_by_user[user_type_index];

                            total_usage.usage_by_period[time_period_index].calls +=
                                collision_usage_last_frame_buffer[time_period_index].function[function_index].usage_by_user[user_type_index].calls;
                            total_usage.usage_by_period[time_period_index].elapsed_time +=
                                collision_usage_last_frame_buffer[time_period_index].function[function_index].usage_by_user[user_type_index].elapsed_time;
                        }

                        overall_usage[user_type_index].total_all_periods.calls +=
                            overall_usage[user_type_index].usage_by_period[time_period_index].calls;
                        overall_usage[user_type_index].total_all_periods.elapsed_time +=
                            overall_usage[user_type_index].usage_by_period[time_period_index].elapsed_time;

                        total_usage.total_all_periods.calls +=
                            overall_usage[user_type_index].usage_by_period[time_period_index].calls;
                        total_usage.total_all_periods.elapsed_time +=
                            overall_usage[user_type_index].usage_by_period[time_period_index].elapsed_time;
                    }
                }

                qsort(overall_usage, NUMBEROF(overall_usage), sizeof(collision_overall_usage), collision_log_compare_users);

                csnzprintf(linebuf, sizeof(linebuf), "%s:", global_collision_function_names[function_index]);

                if (collision_log_totals_only)
                {
                    char tempstring[512];

                    csstrnzcpy(tempstring, " ", sizeof(tempstring));

                    if (collision_log_detailed)
                    {
                        for (time_period_index = 0; time_period_index < NUMBER_OF_COLLISION_TIME_PERIODS; time_period_index++)
                        {
                            char tempbuf[256];

                            collision_log_format_usage(&total_usage.usage_by_period[time_period_index], tempbuf, sizeof(tempbuf));
                            csnzappendf(tempstring, sizeof(tempstring), "%c%s", time_period_index == 0 ? ' ' : '/', tempbuf);
                        }
                    }
                    else
                    {
                        char tempbuf[256];

                        collision_log_format_usage(&total_usage.total_all_periods, tempbuf, sizeof(tempbuf));
                        csnzappendf(tempstring, sizeof(tempstring), " %s", tempbuf);
                    }

                    csstrnzcat(linebuf, tempstring, sizeof(linebuf));
                }
                else
                {
                    for (short index = 0; index < 6; index++)
                    {
                        short user_index = overall_usage[index].user_type;

                        assert_tag_debug_untracked_jul_11_2011(498, (user_index >= 0) && (user_index < NUMBER_OF_COLLISION_USER_TYPES));

                        if (overall_usage[index].total_all_periods.calls > 0)
                        {
                            csnzappendf(linebuf, sizeof(linebuf), " %s", global_collision_user_names[user_index]);

                            if (collision_log_detailed)
                            {
                                for (time_period_index = 0; time_period_index < NUMBER_OF_COLLISION_TIME_PERIODS; time_period_index++)
                                {
                                    char tempbuf[256];

                                    collision_log_format_usage(&overall_usage[index].usage_by_period[time_period_index], tempbuf, sizeof(tempbuf));
                                    csnzappendf(linebuf, sizeof(linebuf), "%c%s", time_period_index == 0 ? ' ' : '/', tempbuf);
                                }
                            }
                            else
                            {
                                char tempbuf[256];

                                collision_log_format_usage(&overall_usage[index].total_all_periods, tempbuf, sizeof(tempbuf));
                                csnzappendf(linebuf, sizeof(linebuf), " %s", tempbuf);
                            }
                        }
                    }
                }

                {
                    c_rasterizer_draw_string draw_string;
                    short_rectangle2d bounds;
                    int16_point2d cursor;

                    bounds.x0 = frame_bounds.x0;
                    bounds.y0 = debug_string_position;
                    bounds.x1 = SHRT_MAX;
                    bounds.y1 = SHRT_MAX;

                    interface_set_bitmap_text_draw_mode(&draw_string, _font_terminal, _text_style_none, _text_justification_left, 0, 5, 0);
                    draw_string.set_color(global_real_argb_white);
                    draw_string.set_tab_stops(NULL, 0);
                    draw_string.set_bounds(&bounds);
                    draw_string.draw(&font_cache, linebuf);
                    draw_string.get_cursor(&cursor);

                    debug_string_position -= cursor.y - bounds.y0;
                }
            }
        }
    }
}

void collision_log_start_time(__int64 * start_time)
{
    *start_time = __mftb();
}

void collision_log_end_time(short collision_function, __int64 start_time)
{
    __int64 end_time = __mftb();
    short user = collision_log_get_current_user(collision_function);
    if (user != NONE)
    {
        __int64 elapsed_time = end_time - start_time;

        assert_tag_debug_untracked_jul_11_2011(623, VALID_INDEX(collision_function, NUMBEROF(collision_usage_current.function)));

        collision_usage_current.function[collision_function].total_all_users.elapsed_time += elapsed_time;
        collision_usage_current.function[collision_function].usage_by_user[user].elapsed_time += elapsed_time;
    }
}

void collision_log_usage(short collision_function)
{
    short user = collision_log_get_current_user(collision_function);
    if (user != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(638, VALID_INDEX(collision_function, NUMBEROF(collision_usage_current.function)));

        collision_usage_current.function[collision_function].total_all_users.calls += 1;
        collision_usage_current.function[collision_function].usage_by_user[user].calls += 1;
    }
}

void collision_log_display(char * buffer, long buffer_size)
{
    s_collision_log_data data;
    if (collision_log_fetch(&data))
    {
        csnzappendf(
            buffer,
            static_cast<size_t>(buffer_size),
            "vec% 3d/%4.1f|nstr%4.1fms inst% 3d/%4.1fms/% 3d/% 3d obj% 3d/%4.1fms/% 3d/% 3d/% 3d|n",
            data.calls[_collision_function_vector],
            data.milliseconds[_collision_function_vector],
            data.milliseconds[_collision_function_vector_structure],
            data.calls[_collision_function_vector_instanced_geometry],
            data.milliseconds[_collision_function_vector_instanced_geometry],
            data.calls[_collision_function_vector_bounds_instance],
            data.calls[_collision_function_vector_intersect_bsp_instance],
            data.calls[_collision_function_vector_objects],
            data.milliseconds[_collision_function_vector_objects],
            data.calls[_collision_function_vector_bounds_object],
            data.calls[_collision_function_vector_intersect_model],
            data.calls[_collision_function_vector_intersect_bsp_object]);
    }
}

bool collision_log_fetch(s_collision_log_data * out_data)
{
    bool result = false;

    if (global_collision_log_enable && collision_usage_last_frame_buffer[k_collision_period_total].valid)
    {
        collision_function const * functions = collision_usage_last_frame_buffer[k_collision_period_total].function;

        for (long function_index = 0; function_index < NUMBER_OF_COLLISION_FUNCTION_TYPES; function_index++)
        {
            out_data->calls[function_index] = functions[function_index].total_all_users.calls;
            out_data->milliseconds[function_index] = static_cast<float>(
                static_cast<double>(functions[function_index].total_all_users.elapsed_time) / k_timebase_ticks_per_millisecond);
        }

        result = true;
    }

    return result;
}

bool collision_log_query_functions(char const *** out_names, float * out_times_msec, long * out_calls)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(705, out_names);
    assert_tag_debug_untracked_jul_11_2011(706, out_times_msec);
    assert_tag_debug_untracked_jul_11_2011(707, out_calls);

    if (global_collision_log_enable && collision_usage_last_frame_buffer[k_collision_period_total].valid)
    {
        *out_names = global_collision_function_names;

        for (long function_index = 0; function_index < NUMBER_OF_COLLISION_FUNCTION_TYPES; function_index++)
        {
            collision_log const * usage = &collision_usage_last_frame_buffer[k_collision_period_total].function[function_index].total_all_users;

            out_times_msec[function_index] = static_cast<float>(
                static_cast<double>(usage->elapsed_time) / k_timebase_ticks_per_millisecond);
            out_calls[function_index] = usage->calls;
        }

        result = true;
    }

    return result;
}

bool collision_log_query_users(long function_index, char const *** out_names, float * out_times_msec, long * out_calls)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(738, function_index>=0 && function_index<NUMBER_OF_COLLISION_FUNCTION_TYPES);
    assert_tag_debug_untracked_jul_11_2011(739, out_names);
    assert_tag_debug_untracked_jul_11_2011(740, out_times_msec);
    assert_tag_debug_untracked_jul_11_2011(741, out_calls);

    if (global_collision_log_enable && collision_usage_last_frame_buffer[k_collision_period_total].valid)
    {
        *out_names = global_collision_user_names;

        for (long user_index = 0; user_index < NUMBER_OF_COLLISION_USER_TYPES; user_index++)
        {
            collision_log const * usage = &collision_usage_last_frame_buffer[k_collision_period_total].function[function_index].usage_by_user[user_index];

            out_times_msec[user_index] = static_cast<float>(
                static_cast<double>(usage->elapsed_time) / k_timebase_ticks_per_millisecond);
            out_calls[user_index] = usage->calls;
        }

        result = true;
    }

    return result;
}

long collision_log_function_from_bsp(collision_bsp const * bsp)
{
    return collision_log_function_from_bsp_internal(bsp);
}

long collision_log_function_from_bsp(large_collision_bsp const * bsp)
{
    return collision_log_function_from_bsp_internal(bsp);
}

/* ---------- private code */

static short collision_log_get_current_period(void)
{
    short current_period = NONE;
    if (global_collision_period_depth > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(288, VALID_INDEX(global_collision_period_depth - 1, NUMBEROF(global_collision_periods)));

        current_period = global_collision_periods[global_collision_period_depth - 1];
    }
    return current_period;
}

static void collision_log_store_period(short collision_period)
{
    if (global_collision_log_enable)
    {
        if (collision_period != NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(306, (collision_period >= 0) && (collision_period < NUMBER_OF_COLLISION_TIME_PERIODS));

            bool first_period[2];
            long pass_index;
            for (pass_index = 0; pass_index < static_cast<long>(NUMBEROF(first_period)); pass_index++)
            {
                struct collision_period * period = (pass_index == 0)
                    ? &collision_usage_this_frame_buffer[collision_period]
                    : &collision_usage_this_frame_buffer[k_collision_period_total];

                if (collision_period == _collision_period_game_tick && pass_index == 1 && !first_period[0])
                {
                    continue;
                }

                first_period[pass_index] = !period->valid || period->reset_upon_next_use;
                if (first_period[pass_index])
                {
                    *period = collision_usage_current;
                    period->period_count = 1;
                }
                else
                {
                    for (short function_index = 0; function_index < NUMBER_OF_COLLISION_FUNCTION_TYPES; function_index++)
                    {
                        collision_function const * current_function = &collision_usage_current.function[function_index];
                        long user_index;
                        collision_function * total_function = &period->function[function_index];

                        total_function->total_all_users.calls += current_function->total_all_users.calls;
                        total_function->total_all_users.elapsed_time += current_function->total_all_users.elapsed_time;

                        for (user_index = 0; user_index < NUMBER_OF_COLLISION_USER_TYPES; user_index++)
                        {
                            total_function->usage_by_user[user_index].calls += current_function->usage_by_user[user_index].calls;
                            total_function->usage_by_user[user_index].elapsed_time += current_function->usage_by_user[user_index].elapsed_time;
                        }
                    }

                    period->period_count++;
                }

                period->valid = true;
                period->reset_upon_next_use = false;
            }
        }

        memset(&collision_usage_current, 0, sizeof(collision_usage_current));
    }
}

static int __cdecl collision_log_compare_users(void const * p1, void const * p2)
{
    collision_overall_usage const * c1 = static_cast<collision_overall_usage const *>(p1);
    collision_overall_usage const * c2 = static_cast<collision_overall_usage const *>(p2);

    if (c1->total_all_periods.calls > c2->total_all_periods.calls)
    {
        return -1;
    }
    else if (c1->total_all_periods.calls < c2->total_all_periods.calls)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static void collision_log_format_usage(collision_log const * usage, char * buffer, long buffer_size)
{
    if (collision_log_time)
    {
        float milliseconds = static_cast<float>(
            static_cast<double>(usage->elapsed_time) / k_timebase_ticks_per_millisecond);

        csnzprintf(buffer, static_cast<size_t>(buffer_size), "%d/%.2f", usage->calls, milliseconds);
    }
    else
    {
        csnzprintf(buffer, static_cast<size_t>(buffer_size), "%d", usage->calls);
    }
}

static short collision_log_get_current_user(short collision_function)
{
    assert_tag_debug_untracked_jul_11_2011(558, VALID_INDEX(global_current_collision_user_depth - 1, NUMBEROF(global_current_collision_users)));

    short user = global_current_collision_users[global_current_collision_user_depth - 1];

    assert_tag_debug_untracked_jul_11_2011(561, (user >= 0) && (user < NUMBER_OF_COLLISION_USER_TYPES));
    assert_tag_debug_untracked_jul_11_2011(562, (collision_function >= 0) && (collision_function < NUMBER_OF_COLLISION_FUNCTION_TYPES));

    short period = collision_log_get_current_period();

    if (!game_in_progress() || main_time_halted() || game_in_editor() || !global_collision_log_enable)
    {
        user = NONE;
    }
    else if (period == NONE)
    {
        generate_event(_event_warning, "collision_log_usage: %s calling %s outside a tracked time period!", global_collision_user_names[user], global_collision_function_names[collision_function]);

        user = NONE;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(582, (period >= 0) && (period < NUMBER_OF_COLLISION_TIME_PERIODS));

        static bool warn_about_unknown_user = true;
        if (user == _collision_user_unknown && warn_about_unknown_user)
        {
            generate_event(_event_warning, "collision_log_usage: %s called from an unknown source!", global_collision_function_names[collision_function]);

            warn_about_unknown_user = false;
        }
    }

    return user;
}

template<typename t_bsp>
static long collision_log_function_from_bsp_internal(t_bsp const * bsp)
{
    long collision_function = _collision_function_vector_intersect_bsp_object;

    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        structure_bsp const * structure = global_structure_bsp_get(structure_bsp_index);
        s_structure_bsp_resources const * structure_resources = structure->resource_interface.get_resources();

        if (bsp == static_cast<t_bsp const *>(reinterpret_cast<s_tag_block const *>(structure_resources->unknown_00)->address))
        {
            collision_function = _collision_function_vector_intersect_bsp_structure;
            break;
        }
        else
        {
            structure_bsp const * bsp_structure = global_structure_bsp_get(structure_bsp_index);
            s_structure_bsp_resources const * bsp_resources = bsp_structure->resource_interface.get_resources();

            if (address_from_pointer(bsp) >= address_from_pointer(bsp_resources->instanced_geometry_definitions.address) &&
                address_from_pointer(bsp) < address_from_pointer(bsp_resources->instanced_geometry_definitions.address) +
                    bsp_resources->instanced_geometry_definitions.count * sizeof(structure_instanced_geometry_definition))
            {
                collision_function = _collision_function_vector_intersect_bsp_instance;
                break;
            }
        }
    }

    return collision_function;
}
