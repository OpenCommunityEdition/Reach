/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\objects\object_scheduler.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\game\game_time.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\main\console.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\objects.h"

#include <float.h>
#include <string.h>

extern void console_printf(char const * format, ...);
extern void console_clear(void);

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\object_scheduler.cpp"

/* ---------- constants */

enum
{
    k_object_scheduler_window_size = 30,
    k_object_schedule_count = 32,
};

/* ---------- definitions */

struct s_object_schedule
{
    float cost;
    short object_absolute_index;
    short task;
    long last_update_time;
    short phase_index;
    short frequency;
};

struct s_object_scehdule_globals
{
    s_static_array<s_object_schedule, k_object_schedule_count> schedules;
    s_static_array<float, k_object_scheduler_window_size> phase_costs;
    c_big_flags_typed_no_init<long, k_object_schedule_count> used_schedules;
};

class c_schedule_iterator
{
public:
    void begin(c_big_flags_typed_no_init<long, k_object_schedule_count> const * flags);
    long next(void);

private:
    long m_chunk_index;
    c_big_flags_typed_no_init<long, k_object_schedule_count> m_flags;
};

/* ---------- prototypes */

long object_scheduler_optimal_phase_index_calculate(long current_phase_index, long frequency, float cost);
long object_scheduler_allocate(long object_index, e_object_scheduler_task task, long frequency, float cost);
long phase_index_from_time(long time, long frequency);

/* ---------- globals */

bool debug_object_scheduler = false;
t_restricted_allocation_manager<k_game_state_update_region, NULL, NULL, &__tls_set_g_object_schedule_globals_allocator> g_object_schedule_globals_allocator;
__declspec(thread) s_object_scehdule_globals * g_object_scehdule_globals;

/* ---------- public code */

void __tls_set_g_object_schedule_globals_allocator(void * new_address)
{
    g_object_scehdule_globals = static_cast<s_object_scehdule_globals *>(new_address);
}

long object_scheduler_window_size_get(void)
{
    return k_object_scheduler_window_size;
}

void object_scheduler_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(83, g_object_scehdule_globals==NULL);
    g_object_scehdule_globals = static_cast<s_object_scehdule_globals *>(
        g_object_schedule_globals_allocator.reserve_memory(
            "object schedule globals",
            NULL,
            sizeof(s_object_scehdule_globals),
            0));
}

void object_scheduler_initialize_for_new_map(void)
{
    memset(g_object_scehdule_globals, 0, sizeof(s_object_scehdule_globals));
}

void object_scheduler_dispose_from_old_map(void)
{
}

void object_scheduler_dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(107, g_object_scehdule_globals!=NULL);
    g_object_scehdule_globals = NULL;
}

void object_scheduler_update(void)
{
    c_schedule_iterator iterator;
    iterator.begin(&g_object_scehdule_globals->used_schedules);
    long schedule_index;
    while ((schedule_index = iterator.next()) != NONE)
    {
        s_object_schedule * schedule = &g_object_scehdule_globals->schedules[schedule_index];
        if ((game_time_get() - schedule->last_update_time) > schedule->frequency)
        {
            g_object_scehdule_globals->used_schedules.set(schedule_index, false);
        }
    }

    memset(&g_object_scehdule_globals->phase_costs, 0, sizeof(g_object_scehdule_globals->phase_costs));

    iterator.begin(&g_object_scehdule_globals->used_schedules);
    while ((schedule_index = iterator.next()) != NONE)
    {
        s_object_schedule * schedule = &g_object_scehdule_globals->schedules[schedule_index];
        for (long phase_index = schedule->phase_index; phase_index < k_object_scheduler_window_size; phase_index += schedule->frequency)
        {
            g_object_scehdule_globals->phase_costs[phase_index] += schedule->cost;
        }
    }

    if (debug_object_scheduler)
    {
        console_clear();
        for (long phase_index = 0; phase_index < k_object_scheduler_window_size; phase_index++)
        {
            float total_cost = 0.0f;
            char entry_text[1024] = "";
            char objects_text[1024];
            c_schedule_iterator debug_iterator;
            s_object_schedule * schedule;
            long object;
            char const * object_name;
            debug_iterator.begin(&g_object_scehdule_globals->used_schedules);
            while ((schedule_index = debug_iterator.next()) != NONE)
            {
                schedule = &g_object_scehdule_globals->schedules[schedule_index];
                if ((phase_index - schedule->phase_index) % schedule->frequency == 0)
                {
                    object = datum_absolute_index_to_index(object_header_data, schedule->object_absolute_index);
                    object_name = object_describe(object);
                    char entry_buffer[1024] = "";
                    while (strstr(object_name, " ") != NULL)
                    {
                        object_name = strstr(object_name, " ") + 1;
                    }
                    csnzprintf(entry_buffer, sizeof(entry_buffer), "0x%x_%s_t%d ", schedule->object_absolute_index, object_name, schedule->task);
                    strncat(entry_text, entry_buffer, sizeof(entry_text));
                    total_cost += schedule->cost;
                }
            }
            csnzprintf(objects_text, sizeof(objects_text), "%d. cost %.2f ", phase_index, total_cost);
            strncat(objects_text, entry_text, sizeof(objects_text));
            console_printf(objects_text);
        }
        output_message_block_end();
    }
}

bool object_scheduler_update_phase_index(long object_index, e_object_scheduler_task task, long frequency, float cost)
{
    frequency = PIN(frequency, 1, k_object_scheduler_window_size);
    long phase_index = (DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index) + task) % frequency;

    assert_tag_debug_untracked_jul_11_2011(206, !objects_move_multithreading_enabled || !objects_move_in_progress());

    if (frequency > 1)
    {
        long schedule_index = object_scheduler_allocate(object_index, task, frequency, cost);
        s_object_schedule * schedule;
        if (schedule_index != NONE)
        {
            schedule = &g_object_scehdule_globals->schedules[schedule_index];
            long new_phase_index = object_scheduler_optimal_phase_index_calculate(schedule->phase_index, frequency, cost);
            if (schedule->phase_index != NONE)
            {
                for (long phase = schedule->phase_index; phase < k_object_scheduler_window_size; phase += frequency)
                {
                    g_object_scehdule_globals->phase_costs[phase] -= cost;
                }
            }
            for (long phase = new_phase_index; phase < k_object_scheduler_window_size; phase += frequency)
            {
                g_object_scehdule_globals->phase_costs[phase] += cost;
            }
            assert_tag_debug_untracked_jul_11_2011(234, schedule->object_absolute_index==DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index));
            assert_tag_debug_untracked_jul_11_2011(235, schedule->task==task);
            phase_index = new_phase_index;
            schedule->phase_index = static_cast<short>(phase_index);
            schedule->last_update_time = game_time_get();
            schedule->cost = cost;
            schedule->frequency = static_cast<short>(frequency);
        }

        if (schedule_index == NONE)
        {
            static long last_out_of_events_time = NONE;
            if (last_out_of_events_time == NONE || (game_time_get() - last_out_of_events_time) < 100)
            {
                generate_event(_event_error, "we have run out of sceduling events in object_scheduler.cpp, consider raising the limit(%d)", k_object_schedule_count);
                last_out_of_events_time = game_time_get();
            }
        }
    }

    return ((phase_index + game_time_get()) % frequency) == 0;
}

long object_scheduler_optimal_phase_index_calculate(long current_phase_index, long frequency, float cost)
{
    long optimal_phase = NONE;
    float min_cost = FLT_MAX;
    long start_phase = (current_phase_index != NONE) ? current_phase_index : phase_index_from_time(game_time_get(), frequency);

    assert_tag_debug_untracked_jul_11_2011(271, !objects_move_multithreading_enabled || !objects_move_in_progress());

    for (long offset = 0; offset < frequency; offset++)
    {
        long phase_index = (start_phase + offset) % frequency;
        float sum_cost = 0.0f;
        long phase_count = 0;
        for (long phase = phase_index; phase < k_object_scheduler_window_size; phase += frequency)
        {
            float phase_cost = g_object_scehdule_globals->phase_costs[phase] - ((phase_index == current_phase_index) ? cost : 0.0f);
            sum_cost += phase_cost;
            phase_count++;
        }
        if (phase_count != 0)
        {
            float average_cost = sum_cost / static_cast<float>(phase_count);
            if (average_cost < min_cost)
            {
                optimal_phase = phase_index;
                min_cost = average_cost;
            }
        }
    }

    return optimal_phase;
}

long object_scheduler_allocate(long object_index, e_object_scheduler_task task, long frequency, float cost)
{
    assert_tag_debug_untracked_jul_11_2011(311, !objects_move_multithreading_enabled || !objects_move_in_progress());

    c_schedule_iterator iterator;
    iterator.begin(&g_object_scehdule_globals->used_schedules);
    long schedule_index;
    while ((schedule_index = iterator.next()) != NONE)
    {
        s_object_schedule * schedule = &g_object_scehdule_globals->schedules[schedule_index];
        if (schedule->object_absolute_index == DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index) && schedule->task == task)
        {
            break;
        }
    }

    if (schedule_index == NONE)
    {
        c_big_flags_typed_no_init<long, k_object_schedule_count> free_schedules = g_object_scehdule_globals->used_schedules;
        free_schedules.invert();
        schedule_index = free_schedules.get_lowest_bit_set();
        if (schedule_index != NONE)
        {
            s_object_schedule * schedule = &g_object_scehdule_globals->schedules[schedule_index];
            g_object_scehdule_globals->used_schedules.set(schedule_index, true);
            schedule->object_absolute_index = static_cast<short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index));
            schedule->task = static_cast<short>(task);
            schedule->phase_index = NONE;
        }
    }

    return schedule_index;
}

long phase_index_from_time(long time, long frequency)
{
    long remainder = time % frequency;
    long phase_index = frequency - remainder;
    assert_tag_debug_untracked_jul_11_2011(355, phase_index>=0);
    assert_tag_debug_untracked_jul_11_2011(356, (time+phase_index)%frequency == 0);
    return phase_index;
}

void c_schedule_iterator::begin(c_big_flags_typed_no_init<long, k_object_schedule_count> const * flags)
{
    m_flags = *flags;
    m_chunk_index = 0;
}

long c_schedule_iterator::next(void)
{
    long bit_index = NONE;
    for ( ; m_chunk_index < c_big_flags_typed_no_init<long, k_object_schedule_count>::k_flag_chunk_count; m_chunk_index++)
    {
        if ((bit_index = lowest_bit_set(m_flags.get_bits_direct()[m_chunk_index])) != NONE)
        {
            SET_FLAG(m_flags.get_writeable_bits_direct()[m_chunk_index], bit_index, false);
            break;
        }
    }
    return bit_index;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
