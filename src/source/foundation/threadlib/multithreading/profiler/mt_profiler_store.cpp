#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\multithreading\\profiler\\mt_profiler_store.cpp"

/* ---------- headers */

#include "foundation\threadlib\multithreading\profiler\mt_profiler_store.h"
#include "foundation\threadlib\multithreading\profiler\mt_profiler_context.h"
#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\indexed_list.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

float smoothstep(float edge0, float edge1, float x);
unsigned short get_color_index(e_mt_color color);
unsigned short get_name_index(char const * name);
unsigned short get_global_index(unsigned short group_index, unsigned short name_index, unsigned short color_index);
void initialize_history(void);
long enough_free(long size);
unsigned char * allocate_frame(long size);
s_profiler_frame_header * get_frame(long offset);

/* ---------- globals */

unsigned long g_mtp_profiler_colors[k_mtp_colors_max] =
{
    0xFFFF0000,
    0xFF3F0000,
    0xFF00FF00,
    0xFF003F00,
    0xFF0000FF,
    0xFF00003F,
    0xFF00FFFF,
    0xFF003F3F,
    0xFFFF00FF,
    0xFF3F003F,
    0xFFFFFF00,
    0xFF3F3F00,
    0xFF800080,
    0xFF200020,
    0xFFFFC0CB,
    0xFF3F3032,
    0xFFFF69B4,
    0xFF3F1A2D,
    0xFFFFA500,
    0xFF3F2900,
    0x1F7F7F7F,
    0x1F1F1F1F,
    0xFFFF0000,
    0xFF3F0000,
    0xFFFFFFFF,
    0xFF000000,
    0xFFFFFFFF,
};
bool g_capture_allowed = true;

c_indexed_list<long, k_profiler_frame_history_count> g_alloc_list;
unsigned char profiler_backing_memory[k_profiler_backing_memory_size];
s_global_def g_mtp_global_defs[k_mtp_global_defs_max];
char const * g_mtp_name_defs[k_mtp_name_defs_max];
long g_cur_offset;
e_mt_profiler_mode g_mt_profiler_mode;
c_synchronized_int32 g_mtp_used_global_defs;
c_synchronized_int32 g_mtp_used_name_defs;

/* ---------- public code */

unsigned long mt_profiler_get_color_from_index(long index)
{
    assert_tag_debug_untracked_jul_11_2011(68, index < k_mtp_colors_max);
    return g_mtp_profiler_colors[index];
}

float smoothstep(float edge0, float edge1, float x)
{
    if (x < edge0)
    {
        return 0.0f;
    }
    if (x >= edge1)
    {
        return 1.0f;
    }
    x = (x - edge0) / (edge1 - edge0);
    return x * x * (3.0f - 2.0f * x);
}

unsigned long mt_profiler_get_color_from_user(float value, float maximum)
{
    float fraction = value / maximum;

    float b0 = 0.0f;
    float b1 = 0.3f;
    float g0 = 0.2f;
    float g1 = 0.4f;
    float r0 = 0.3f;
    float r1 = 1.0f;

    float bluef = smoothstep(b0, b1, fraction);
    float greenf = smoothstep(g0, g1, fraction);
    float redf = smoothstep(r0, r1, fraction);

    bluef = bluef - 3.0f * greenf;
    greenf = greenf - 3.0f * redf;

    if (bluef < 0.0f || bluef > 1.0f)
    {
        bluef = 0.0f;
    }
    if (greenf < 0.0f || greenf > 1.0f)
    {
        greenf = 0.0f;
    }
    if (redf < 0.0f || redf > 1.0f)
    {
        redf = 0.0f;
    }

    bluef *= 255.0f;
    greenf *= 255.0f;
    redf *= 255.0f;

    unsigned char red = static_cast<unsigned char>(redf);
    unsigned char green = static_cast<unsigned char>(greenf);
    unsigned char blue = static_cast<unsigned char>(bluef);

    return 0xFF000000 | (red << 16) | (green << 8) | blue;
}

char const * mt_profiler_get_name_from_index(long index)
{
    assert_tag_debug_untracked_jul_11_2011(168, index < g_mtp_used_name_defs.peek());
    return g_mtp_name_defs[index];
}

unsigned short get_color_index(e_mt_color color)
{
    return static_cast<unsigned short>(color);
}

unsigned short get_name_index(char const * name)
{
    long count = g_mtp_used_name_defs.peek();
    for (long i = 0; i < count; i++)
    {
        if (name == g_mtp_name_defs[i])
        {
            return static_cast<unsigned short>(i);
        }
    }

    long next_index = g_mtp_used_name_defs.increment() - 1;
    g_mtp_name_defs[next_index] = name;
    return static_cast<unsigned short>(next_index);
}

unsigned short get_global_index(unsigned short group_index, unsigned short name_index, unsigned short color_index)
{
    s_global_def element;
    element.set(group_index, name_index, color_index);

    long def_count = g_mtp_used_global_defs.peek();
    for (long i = 0; i < def_count; i++)
    {
        if (element.m_value == g_mtp_global_defs[i].m_value)
        {
            return static_cast<unsigned short>(i);
        }
    }

    long next_index = g_mtp_used_global_defs.increment() - 1;
    g_mtp_global_defs[next_index].set(group_index, name_index, color_index);
    return static_cast<unsigned short>(next_index);
}

void s_global_def::set(unsigned short group_index, unsigned short name_index, unsigned short color_index)
{
    m_group_index = group_index;
    m_name_index = name_index;
    m_color_index = color_index;
}

unsigned short profiler_get_index(char const * group, char const * name, e_mt_color color)
{
    unsigned short group_id = get_name_index(group);
    unsigned short name_index = get_name_index(name);
    unsigned short color_index = get_color_index(color);
    unsigned short global_index = get_global_index(group_id, name_index, color_index);
    return global_index;
}

s_mt_context_detail mt_profiler_get_context_detail(unsigned short id)
{
    assert_tag_debug_untracked_jul_11_2011(255, id < g_mtp_used_global_defs);

    s_mt_context_detail detail;
    detail.color_index = g_mtp_global_defs[id].m_color_index;
    detail.name_index = g_mtp_global_defs[id].m_name_index;
    return detail;
}

void initialize_history(void)
{
    g_alloc_list.initialize();
    g_alloc_list.push_back(0);
}

long enough_free(long size)
{
    c_indexed_list<long, k_profiler_frame_history_count>::const_iterator head = g_alloc_list.begin();
    long free_space = *head - g_cur_offset;
    if (free_space < 0)
    {
        if (g_cur_offset + size > k_profiler_backing_memory_size)
        {
            g_cur_offset = 0;
            free_space = *head;
        }
        else
        {
            free_space = k_profiler_backing_memory_size - g_cur_offset;
        }
    }
    return free_space >= size;
}

unsigned char * allocate_frame(long size)
{
    size = (size + 15) & ~15;
    if (size < k_profiler_backing_memory_size)
    {
        while (!enough_free(size) && g_alloc_list.count() > 0)
        {
            g_alloc_list.pop_head();
        }

        long offset = g_cur_offset;
        g_cur_offset += size;
        return &profiler_backing_memory[offset];
    }
    return NULL;
}

s_profiler_frame_header * get_frame(long offset)
{
    return static_cast<s_profiler_frame_header *>(offset_pointer(profiler_backing_memory, offset));
}

s_profiler_frame_header * profiler_storage_request(unsigned long context_count, unsigned long thread_count)
{
    if (!g_capture_allowed)
    {
        return NULL;
    }

    unsigned long size = sizeof(s_profiler_frame_header);
    size += context_count * sizeof(s_storage_context);
    size += thread_count * sizeof(s_storage_thread);
    assert_tag_debug_untracked_jul_11_2011(412, size < k_profiler_backing_memory_size);

    s_profiler_frame_header * frame = reinterpret_cast<s_profiler_frame_header *>(allocate_frame(size));
    frame->size = size;
    frame->context_count = context_count;
    frame->thread_count = static_cast<unsigned short>(thread_count);
    return frame;
}

s_profiler_frame_header * mt_profiler_get_frame(long index)
{
    long count = g_alloc_list.count();
    if (count == 0)
    {
        return NULL;
    }

    index = index < 0 ? -index : index;
    index = index > count ? count : index;

    c_indexed_list<long, k_profiler_frame_history_count>::iterator it = g_alloc_list.end();
    --it;
    while (index != 0)
    {
        --it;
        index--;
    }

    s_profiler_frame_header * frame = get_frame(*it);
    return frame;
}

void mt_profiler_toggle_capture(void)
{
    g_capture_allowed = static_cast<bool>(!g_capture_allowed);
}

void profiler_publish_frame(s_profiler_frame_header * frame)
{
    if (g_capture_allowed && frame != NULL)
    {
        long offset = pointer_distance32(profiler_backing_memory, frame);
        if (g_alloc_list.full())
        {
            g_alloc_list.pop_head();
        }
        g_alloc_list.push_back(offset);
    }
}

void mt_profiler_initialize(void)
{
    g_capture_allowed = true;
    initialize_history();
}

void mt_profiler_dispose(void)
{
}

void mt_profiler_set_mode(e_mt_profiler_mode mode)
{
    g_mt_profiler_mode = mode;
}

e_mt_profiler_mode mt_profiler_get_mode(void)
{
    return g_mt_profiler_mode;
}

/* ---------- private code */
