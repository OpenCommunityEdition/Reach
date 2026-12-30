#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\random_math.cpp"
/* ---------- headers */

#include "omaha\math\random_math.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\editor\editor_stubs.h"
#include "omaha\game\game_time.h"
#include "omaha\math\convex_hulls.h"
#include "omaha\math\real_math.h"
#include "omaha\multithreading\threads.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_manager.h"
#include "omaha\sound\sound_math.h"
#include "omaha\tag_files\files.h"

#include <stdio.h>
#include <stdlib.h>

/* ---------- constants */

enum
{
    RANDOM_DIRECTION_TABLE_SIZE = 1026,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void yaw_vectors(vector3d * up, vector3d const * forward, float sin_angle, float cos_angle);
extern void determinism_debug_manager_log_random_use(unsigned long const * random_seed_address, char const * random_type, char const * random_purpose, char const * source_file, unsigned long source_line);

void __tls_set_g_deterministic_random_seed_ptr_allocator(void * new_address);
void random_math_initialize_internal(void);
void random_math_initialize(void);
void random_math_initialize_tool(void);
void random_math_dispose(void);
void random_math_dispose_tool(void);
unsigned long generate_random_seed(void);
void set_random_seed(unsigned long seed);
unsigned long get_random_seed(void);
unsigned long * get_random_seed_address(void);
void set_local_random_seed(unsigned long seed);
unsigned long get_local_random_seed(void);
unsigned long * get_local_random_seed_address(void);
void random_seed_allow_use(void);
void random_seed_disallow_use(void);
bool random_seed_usable(void);
void random_seed_debug(unsigned long * random_seed_address, char const * random_type, char const * random_purpose, char const * source_file, unsigned long source_line);
unsigned long random_direction_table_count(void);
bool random_direction_table_sample(long entry_index, vector3d * out_direction);
vector3d * _random_direction3d(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d * direction);
void _random_orientation(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d * forward, vector3d * up);
vector3d * _random_vector_in_cone3d(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d const * axis, float minimum_angle, float maximum_angle, vector3d * vector);
vector3d * _distriubuite_vector_in_cone3d(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d const * axis, long pitch_index, long pitch_count, long yaw_index, long yaw_count, float inner_cone_angle, float outer_cone_angle, float distribution_exponent, vector3d * result);
static float distribute_random_stratified(unsigned long * seed, char const * purpose, char const * source_file, unsigned long source_line, long index, long count);
static void generate_random_direction_table(void);

/* ---------- globals */

__declspec(thread) unsigned long * g_deterministic_random_seed_ptr;
t_restricted_allocation_manager<k_game_state_update_region, NULL, NULL, &__tls_set_g_deterministic_random_seed_ptr_allocator> g_deterministic_random_seed_ptr_allocator;

/* ---------- private variables */

static vector3d const random_direction_table[RANDOM_DIRECTION_TABLE_SIZE] =
{
#include "rdt.inl"
};

static s_file_reference random_seed_debug_file;
static long random_seed_allow_use_count;
static unsigned long g_nondeterministic_random_seed;
static bool random_seed_debug_file_open;

/* ---------- public code */

void __tls_set_g_deterministic_random_seed_ptr_allocator(void * new_address)
{
    g_deterministic_random_seed_ptr = static_cast<unsigned long *>(new_address);
}

void random_math_initialize_internal(void)
{
    *g_deterministic_random_seed_ptr = 30888;
    g_nondeterministic_random_seed = generate_random_seed();
    random_seed_allow_use_count = 0;
    generate_random_direction_table();
}

void random_math_initialize(void)
{
    g_deterministic_random_seed_ptr = static_cast<unsigned long *>(g_deterministic_random_seed_ptr_allocator.reserve_memory("random math", "globals", sizeof(unsigned long), 0));
    assert_tag_debug_untracked_jul_11_2011(81, g_deterministic_random_seed_ptr);
    random_math_initialize_internal();
}

void random_math_initialize_tool(void)
{
    g_deterministic_random_seed_ptr = static_cast<unsigned long *>(debug_malloc(sizeof(unsigned long), _debug_memory_none, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 91, NONE, NULL, NULL, NULL));
    assert_tag_debug_untracked_jul_11_2011(92, g_deterministic_random_seed_ptr);
    random_math_initialize_internal();
}

void random_math_dispose(void)
{
    if (random_seed_debug_file_open)
    {
        file_close(&random_seed_debug_file);
        random_seed_debug_file_open = false;
    }
}

void random_math_dispose_tool(void)
{
    if (g_deterministic_random_seed_ptr != NULL)
    {
        debug_free(g_deterministic_random_seed_ptr, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 120);
        g_deterministic_random_seed_ptr = NULL;
    }
}

unsigned long generate_random_seed(void)
{
    unsigned long initial_seed_value = system_milliseconds() ^ static_cast<unsigned long>(system_seconds_since_1970()) ^ rand();
    return initial_seed_value;
}

void set_random_seed(unsigned long seed)
{
    *get_random_seed_address() = seed;
}

unsigned long get_random_seed(void)
{
    if (!game_in_editor() && g_deterministic_random_seed_ptr != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(150, random_seed_allow_use_count>0);
    }
    assert_tag_debug_untracked_jul_11_2011(152, g_deterministic_random_seed_ptr);
    return *g_deterministic_random_seed_ptr;
}

unsigned long * get_random_seed_address(void)
{
    if (!game_in_editor() && g_deterministic_random_seed_ptr != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(166, random_seed_allow_use_count>0);
    }
    assert_tag_debug_untracked_jul_11_2011(169, g_deterministic_random_seed_ptr);
    return g_deterministic_random_seed_ptr;
}

void set_local_random_seed(unsigned long seed)
{
    *get_local_random_seed_address() = seed;
}

unsigned long get_local_random_seed(void)
{
    return g_nondeterministic_random_seed;
}

unsigned long * get_local_random_seed_address(void)
{
    return &g_nondeterministic_random_seed;
}

void random_seed_allow_use(void)
{
    vassert_tag_debug_untracked_jul_11_2011(202, get_current_thread_index() == _thread_main, "get_current_thread_index()==k_thread_main");
    random_seed_allow_use_count++;
}

void random_seed_disallow_use(void)
{
    vassert_tag_debug_untracked_jul_11_2011(212, get_current_thread_index() == _thread_main, "get_current_thread_index()==k_thread_main");
    if (!game_in_editor())
    {
        vassert_tag_debug_untracked_jul_11_2011(215, random_seed_allow_use_count > 0, "unmatched call to random_seed_disallow() somewhere");
    }
    random_seed_allow_use_count--;
}

bool random_seed_usable(void)
{
    return random_seed_allow_use_count > 0;
}

void random_seed_debug(unsigned long * random_seed_address, char const * random_type, char const * random_purpose, char const * source_file, unsigned long source_line)
{
    if (random_seed_address == g_deterministic_random_seed_ptr)
    {
        char const * guarded_random_purpose = random_purpose == NULL ? "" : random_purpose;

        determinism_debug_manager_log_random_use(random_seed_address, random_type, guarded_random_purpose, source_file, source_line);
        if (random_seed_debug_file_open)
        {
            file_printf(&random_seed_debug_file, "time=%5ld seed= 0x%08lX %-20s %-20s %s,#%d\n", game_time_get(), *random_seed_address, random_type, guarded_random_purpose, source_file, source_line);
        }
    }
}

unsigned long random_direction_table_count(void)
{
    return NUMBEROF(random_direction_table);
}

bool random_direction_table_sample(long entry_index, vector3d * out_direction)
{
    bool success = false;
    if (VALID_INDEX(entry_index, NUMBEROF(random_direction_table)))
    {
        *out_direction = random_direction_table[entry_index];
        success = true;
    }
    return success;
}

vector3d * _random_direction3d(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d * direction)
{
    short index = _random_range(seed, purpose, file, line, 0, RANDOM_DIRECTION_TABLE_SIZE);
    assert_tag_debug_untracked_jul_11_2011(304, index>=0 && index<RANDOM_DIRECTION_TABLE_SIZE);
    *direction = random_direction_table[index];
    return direction;
}

void _random_orientation(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d * forward, vector3d * up)
{
    float yaw = k_full_circle * _real_random(seed, purpose, file, line);
    float pitch = k_half_circle * _real_random(seed, purpose, file, line) - k_quarter_circle;
    float roll = k_full_circle * _real_random(seed, purpose, file, line);
    float cosine_yaw = cosine(yaw);
    float sine_yaw = sine(yaw);
    float cosine_pitch = cosine(pitch);
    float sine_pitch = sine(pitch);

    forward->i = cosine_pitch * cosine_yaw;
    forward->j = cosine_pitch * sine_yaw;
    forward->k = sine_pitch;
    up->i = -sine_pitch * cosine_yaw;
    up->j = -sine_pitch * sine_yaw;
    up->k = cosine_pitch;
    yaw_vectors(up, forward, sine(roll), cosine(roll));
}

vector3d * _random_vector_in_cone3d(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d const * axis, float minimum_angle, float maximum_angle, vector3d * vector)
{
    vector3d random_vector;
    vector3d random_axis;
    *vector = *axis;
    _random_direction3d(seed, purpose, file, line, &random_vector);
    cross_product3d(axis, &random_vector, &random_axis);
    if (normalize3d(&random_axis) > 0.0f)
    {
        float error_angle = _real_random_range(seed, purpose, file, line, minimum_angle, maximum_angle);
        rotate_vector_about_axis(vector, &random_axis, sine(error_angle), cosine(error_angle));
    }
    return vector;
}

vector3d * _distriubuite_vector_in_cone3d(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d const * axis, long pitch_index, long pitch_count, long yaw_index, long yaw_count, float inner_cone_angle, float outer_cone_angle, float distribution_exponent, vector3d * result)
{
    vector3d rotation_axis;
    outer_cone_angle = PIN(outer_cone_angle, 0.0f, k_half_pi);
    inner_cone_angle = PIN(inner_cone_angle, 0.0f, outer_cone_angle);
    float pitch_scale = power(distribute_random_stratified(seed, purpose, file, line, pitch_index, pitch_count), distribution_exponent);
    float random_pitch = inner_cone_angle + (outer_cone_angle - inner_cone_angle) * pitch_scale;
    float random_yaw = -k_pi + k_2pi * distribute_random_stratified(seed, purpose, file, line, yaw_index, yaw_count);
    *result = *axis;
    perpendicular3d(axis, &rotation_axis);
    rotate_vector_about_axis(&rotation_axis, axis, sine(random_yaw), cosine(random_yaw));
    rotate_vector_about_axis(result, &rotation_axis, sine(random_pitch), cosine(random_pitch));
    if (normalize3d(result) == 0.0f)
    {
        *result = *axis;
    }
    return result;
}

/* ---------- private code */

static float distribute_random_stratified(unsigned long * seed, char const * purpose, char const * source_file, unsigned long source_line, long index, long count)
{
    float result = 0.0f;
    if (count != 0)
    {
        float const width = 1.0f / static_cast<float>(count);
        result = static_cast<float>(index) * width + width * _real_random(seed, purpose, source_file, source_line);
    }
    return result;
}

static void generate_random_direction_table(void)
{
    geosphere * random_direction_geosphere = geosphere_new(16);
    bool rebuild_random_direction_table = false;
    assert_tag_debug_untracked_jul_11_2011(439, random_direction_geosphere);
    assert_tag_debug_untracked_jul_11_2011(440, RANDOM_DIRECTION_TABLE_SIZE == random_direction_geosphere->vertex_count);
    rebuild_random_direction_table = (RANDOM_DIRECTION_TABLE_SIZE != random_direction_geosphere->vertex_count);
    if (!rebuild_random_direction_table)
    {
        float const * table_values;
        float const * sphere_values;
        float max_error;
        long i;
        table_values = reinterpret_cast<float const *>(random_direction_table);
        sphere_values = reinterpret_cast<float const *>(random_direction_geosphere->vertices);
        max_error = 0.0f;
        for (i = 0; i < RANDOM_DIRECTION_TABLE_SIZE * 3; i++)
        {
            max_error = MAX(max_error, fabs(*table_values - *sphere_values));
            table_values++;
            sphere_values++;
        }
        if (max_error > 0.00001f)
        {
            rebuild_random_direction_table = true;
        }
    }
    if (rebuild_random_direction_table)
    {
        c_debug_output_path debug_output_path;
        FILE * out_file;
        long i;
        out_file = fopen(debug_output_path.get_path("random_math.cpp.tables"), "w");
        dwarn("random direction table must be rebuilt, please use the automatically generated file");
        fprintf(out_file, "#define RANDOM_DIRECTION_TABLE_SIZE %d\n", random_direction_geosphere->vertex_count);
        fprintf(out_file, "real_vector3d random_direction_table[RANDOM_DIRECTION_TABLE_SIZE] = \n");
        fprintf(out_file, "{\n");
        for (i = 0; i < RANDOM_DIRECTION_TABLE_SIZE; i++)
        {
            fprintf(
                out_file,
                "{ %ff, %ff, %ff }",
                random_direction_geosphere->vertices[i].x,
                random_direction_geosphere->vertices[i].y,
                random_direction_geosphere->vertices[i].z);
            if (i + 1 < RANDOM_DIRECTION_TABLE_SIZE)
            {
                fprintf(out_file, ",");
            }
            fprintf(out_file, "\n");
        }
        fprintf(out_file, "}\n");
        fclose(out_file);
        assert_tag_debug_untracked_jul_11_2011(489, !rebuild_random_direction_table);
    }
    geosphere_dispose(random_direction_geosphere);
}
