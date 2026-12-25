#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\multithreading\\profiler\\mt_profiler_context.cpp"

/* ---------- headers */

#include <xtl.h>
#include <xbdm.h>
#include "foundation\threadlib\multithreading\profiler\mt_profiler_context.h"
#include "baselib\system_time_windows.h"
#include "baselib\thread_manipulation.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

namespace mt_profiler_internal
{
    s_mt_context global_contexts[k_context_buffer_count][k_contexts_per_buffer];
    __int64 g_framestart_time;
    __int64 g_framestart_counter[k_mt_profiler_hw_thread_count];
    __int64 g_frame_number;
    __int64 g_vsync_cycles;
    c_synchronized_int32 current_context_index(0);
    c_context_stack_manager c_context_stack_manager::m_internal_instance;
    t_initialization_container<c_context_stack_manager *> g_context_stack_man;
    __declspec(thread) c_context_stack * g_context_stack_def;
}

/* ---------- public code */

mt_profiler_internal::s_mt_context * mt_profiler_internal::get_free_context(void)
{
    // the index is negative while the frame is being flipped
    while (current_context_index < 0)
    {
    }

    long global_index = current_context_index.increment() - 1;
    long context_index = global_index & (k_contexts_per_buffer - 1);
    long buffer_index = (global_index >> k_context_index_bits) & 1;

    return &global_contexts[buffer_index][context_index];
}

void mt_profiler_internal::context_stack_setup(c_context_stack_manager ** manager)
{
    c_context_stack_manager::m_internal_instance.initialize();
    *manager = &c_context_stack_manager::m_internal_instance;
}

void mt_profiler_internal::c_context_stack_manager::initialize(void)
{
    m_used.set(0);

    for (unsigned long i = 0; i < k_max_thread_stacks; i++)
    {
        m_stacks[i].initialize();
    }

    m_hw_mode = 2;
    set_hw_mode(0);
}

void mt_profiler_internal::c_context_stack_manager::set_hw_mode(unsigned long hw_mode)
{
    ePMCSetup setup = PMC_SETUP_TLBS;
    if (hw_mode == 1)
    {
        setup = PMC_SETUP_OVERVIEW_6THREADS;
    }

    if (m_hw_mode != hw_mode)
    {
        if (m_hw_mode < 2)
        {
            DmPMCStop();
        }

        DmPMCInstallSetup(setup);
        DmPMCResetCounters();
        DmPMCSetTriggerProcessor(GetCurrentProcessorNumber() / 2);
        DmPMCStart();
    }
}

mt_profiler_internal::c_context_stack_manager * mt_profiler_internal::get_context_stack_manager(void)
{
    return *g_context_stack_man.get(context_stack_setup);
}

mt_profiler_internal::c_context_stack * mt_profiler_internal::get_context_stack(void)
{
    if (!g_context_stack_def)
    {
        g_context_stack_def = get_context_stack_manager()->get_free();
        g_context_stack_def->set_thread_id(thread_get_current_thread_user_index());
    }

    return g_context_stack_def;
}

void mt_profiler_internal::c_context_stack::set_thread_id(unsigned long thread_id)
{
    m_thread_id = thread_id;
    m_hw_thread = GetCurrentProcessorNumber();
}

mt_profiler_internal::c_context_stack * mt_profiler_internal::c_context_stack_manager::get_free(void)
{
    unsigned long use = m_used.increment() - 1;
    assert_tag_debug_untracked_jul_11_2011(277, use < k_max_thread_stacks);

    return &m_stacks[use];
}

unsigned char mt_profiler_internal::get_thread_index(unsigned long thread_id)
{
    unsigned long count = 0;
    c_context_stack * stacks = get_context_stack_manager()->get_details(count);

    for (unsigned long i = 0; i < count; i++)
    {
        if (stacks[i].get_thread_id() == thread_id)
        {
            return (unsigned char)i;
        }
    }

    return 0xff;
}

mt_profiler_internal::c_context_stack * mt_profiler_internal::c_context_stack_manager::get_details(unsigned long & count)
{
    count = m_used;
    return m_stacks;
}

long mt_profiler_internal::get_current_time_index(void)
{
    __int64 time = system_performance_timer_get();
    return (long)(time - g_framestart_time);
}

__int64 mt_profiler_internal::get_hw_counter(unsigned long hw_thread, e_mt_profiler_mode mode)
{
    __int64 result = 0;

    if (mode == _mt_profiler_mode_core_misses)
    {
        unsigned long counter;
        DmPMCGetCounter((hw_thread >> 1) + 8, &counter);
        result = counter;
    }

    if (mode == _mt_profiler_mode_total_misses)
    {
        unsigned long counter;
        DmPMCGetCounter(6, &counter);
        result = counter;
    }

    if (mode == _mt_profiler_mode_instructions)
    {
        unsigned long counter;
        DmPMCGetCounter(hw_thread * 2, &counter);
        result = counter;
    }

    return result;
}

long mt_profiler_internal::get_current_hw_counter_offset(unsigned long hw_thread, e_mt_profiler_mode mode)
{
    __int64 counter = get_hw_counter(hw_thread, mode);
    return (long)(counter - g_framestart_counter[hw_thread]);
}

float mt_profiler_internal::get_user_hw(long hw_counter, float time)
{
    static float minimum_time = 0.001f;

    if (time > minimum_time)
    {
        return (float)hw_counter / time;
    }

    return 0.0f;
}

void mt_profiler_internal::start_context(unsigned short profiler_index)
{
    s_mt_context * context = get_free_context();

    context->thread_index = (unsigned char)thread_get_current_thread_user_index();
    context->start_time = get_current_time_index();
    context->end_time = context->start_time;
    context->hw_counter = get_current_hw_counter_offset(get_context_stack()->get_hw_thread(), get_context_stack()->get_mode());
    context->profiler_index = profiler_index;
    context->set_depth(get_context_stack()->get_depth());
    context->set_wrapped(0);

    get_context_stack()->push(context);
}

void mt_profiler_internal::end_context(unsigned short profiler_index)
{
    s_mt_context * context = get_context_stack()->pop();

    if (context)
    {
        context->end_time = get_current_time_index();
        context->hw_counter = get_current_hw_counter_offset(get_context_stack()->get_hw_thread(), get_context_stack()->get_mode()) - context->hw_counter;
    }
}

void mt_profiler_internal::set_vsync_point(void)
{
    g_vsync_cycles = system_performance_timer_get();
}

void mt_profiler_internal::start_frame(void)
{
    static float user_hw_history[k_history_frame_count];
    static unsigned long history_index;
    static long history_reset_count;
    static e_mt_profiler_mode last_mode;

    long time_index = get_current_time_index();
    float elapsed_milliseconds = (float)time_index / (float)(system_performance_timer_frequency() / 1000);

    if (elapsed_milliseconds < 0.0f)
    {
        g_framestart_time = system_performance_timer_get();
    }

    if (elapsed_milliseconds > 16.0f)
    {
        e_mt_profiler_mode mode = mt_profiler_get_mode();
        if (mode != last_mode)
        {
            history_reset_count = 5;
            last_mode = mode;
            get_context_stack_manager()->set_hw_mode(mode == _mt_profiler_mode_instructions);
        }

        // block new contexts while switching buffers
        long context_index = current_context_index;
        current_context_index.set(-1);

        long old_buffer_index = (context_index >> k_context_index_bits) & 1;
        long next_buffer_index = (old_buffer_index + 1) & 1;
        long next_count = 0;

        // split contexts that are still open across the two frames
        {
            unsigned long count = 0;
            c_context_stack * stacks = get_context_stack_manager()->get_details(count);

            for (unsigned long i = 0; i < count; i++)
            {
                c_context_stack * stack = &stacks[i];
                long depth = stack->get_depth();
                s_mt_context ** contexts = stack->get_stack_ptr();

                if (depth != 0)
                {
                    for (long j = 0; j < depth; j++)
                    {
                        s_mt_context * carried_context = &global_contexts[next_buffer_index][next_count];
                        s_mt_context * context = contexts[j];

                        context->end_time = get_current_time_index();
                        context->hw_counter = get_current_hw_counter_offset(stack->get_hw_thread(), mode) - context->hw_counter;

                        *carried_context = *context;
                        carried_context->set_wrapped(1);
                        context->set_wrapped(2);
                        carried_context->start_time = 0;
                        carried_context->hw_counter = 0;

                        contexts[j] = carried_context;
                        next_count++;
                    }
                }
            }
        }

        long packed_index = (next_buffer_index << k_context_index_bits) | (next_count & (k_contexts_per_buffer - 1));
        long count = context_index & (k_contexts_per_buffer - 1);

        if (count != 0)
        {
            unsigned long thread_count = 0;
            c_context_stack * stacks = get_context_stack_manager()->get_details(thread_count);
            s_profiler_frame_header * frame = profiler_storage_request(count, thread_count);

            if (frame)
            {
                float maximum_hw = 0.0f;
                s_storage_context * storage = frame->get_context_ptr();
                s_storage_thread * threads = frame->get_thread_ptr();
                float highest_end = 0.0f;
                float min_start_time = 100000.0f;
                unsigned long maximum_thread_index = 0;

                for (unsigned long i = 0; i < thread_count; i++)
                {
                    stacks[i].set_mode(mode);
                    stacks[i].decay_depth();
                    threads[i].thread_id = stacks[i].get_thread_id();
                    threads[i].row = 0;
                    threads[i].flags = 0;
                    threads[i].hw_thread = stacks[i].get_hw_thread();
                }

                {
                    s_mt_context * context = global_contexts[old_buffer_index];

                    for (long i = 0; i < count; i++)
                    {
                        float start_time = (float)context->start_time / (float)(system_performance_timer_frequency() / 1000);
                        float end = (float)context->end_time / (float)(system_performance_timer_frequency() / 1000);

                        if (end > highest_end)
                        {
                            highest_end = end;
                        }

                        if (min_start_time > start_time)
                        {
                            min_start_time = start_time;
                        }

                        float duration = end - start_time;

                        storage->set_start(start_time);
                        storage->set_end(end);
                        storage->depth = context->get_depth();
                        storage->wrapped = context->get_wrapped();
                        storage->profiler_index = context->profiler_index;
                        storage->thread_index = get_thread_index(context->thread_index);
                        storage->user_hw = get_user_hw(context->hw_counter, duration);

                        if (storage->wrapped == 0 && storage->user_hw > maximum_hw)
                        {
                            maximum_hw = storage->user_hw;
                        }

                        if (maximum_thread_index < context->thread_index)
                        {
                            maximum_thread_index = context->thread_index;
                        }

                        if (threads[storage->thread_index].row < context->get_depth())
                        {
                            threads[storage->thread_index].row = context->get_depth();
                        }

                        storage++;
                        context++;
                    }

                    context = global_contexts[old_buffer_index];
                    storage = frame->get_context_ptr();

                    // assign display rows, in thread order
                    {
                        long row;

                        for (unsigned long i = 0; i < thread_count; i++)
                        {
                            if (threads[i].row > stacks[i].get_max_depth())
                            {
                                stacks[i].set_max_depth(threads[i].row);
                            }
                        }

                        row = 0;
                        for (unsigned long i = 0; i <= maximum_thread_index; i++)
                        {
                            for (unsigned long j = 0; j < thread_count; j++)
                            {
                                if (threads[j].thread_id == i)
                                {
                                    long max_depth = stacks[j].get_max_depth();
                                    threads[j].row = row;
                                    row += max_depth + 2;
                                }
                            }
                        }
                    }
                }

                user_hw_history[history_index] = maximum_hw;
                history_index = (history_index + 1) % k_history_frame_count;

                float average_user = 0.0f;
                for (unsigned long i = 0; i < k_history_frame_count; i++)
                {
                    average_user += user_hw_history[i];
                }
                average_user /= k_history_frame_count;

                if (history_reset_count > 0)
                {
                    for (unsigned long i = 0; i < k_history_frame_count; i++)
                    {
                        user_hw_history[i] = maximum_hw;
                    }
                    history_reset_count--;
                }

                frame->duration = highest_end;
                frame->start_time = g_framestart_time;
                frame->end_time = system_performance_timer_get();
                frame->frame_number = g_frame_number;
                frame->vsync_cycles = g_vsync_cycles;
                frame->user_hw_scale = average_user > 0.01f ? average_user : 1.0f;

                g_framestart_time = system_performance_timer_get();

                float usage = 0.0f;
                float frequency = 3201575680.0f;
                __int64 hw_counters[k_mt_profiler_hw_thread_count] = { 0 };

                for (unsigned long i = 0; i < k_mt_profiler_hw_thread_count; i++)
                {
                    __int64 counter = get_hw_counter(i, mode);
                    hw_counters[i] = counter - g_framestart_counter[i];
                    g_framestart_counter[i] = counter;
                }

                if (mode == _mt_profiler_mode_total_misses)
                {
                    hw_counters[0] *= 25;
                    frame->hw_values[0] = (float)hw_counters[0] / frequency;
                }

                if (mode == _mt_profiler_mode_core_misses)
                {
                    hw_counters[0] *= 610;
                    hw_counters[2] *= 610;
                    hw_counters[4] *= 610;
                    frame->hw_values[0] = (float)hw_counters[0] / frequency;
                    frame->hw_values[1] = (float)hw_counters[2] / frequency;
                    frame->hw_values[2] = (float)hw_counters[4] / frequency;
                }

                if (mode == _mt_profiler_mode_instructions)
                {
                    __int64 cycles = frame->end_time - frame->start_time;
                    cycles *= (__int64)frequency;
                    cycles /= system_performance_timer_frequency();

                    for (unsigned long i = 0; i < k_mt_profiler_hw_thread_count; i++)
                    {
                        usage = (float)hw_counters[i];
                        usage /= (float)cycles;
                        frame->hw_values[i] = usage;
                    }
                }

                profiler_publish_frame(frame);
            }
        }

        current_context_index.set(packed_index);
        g_frame_number++;
    }
}

/* ---------- private code */

