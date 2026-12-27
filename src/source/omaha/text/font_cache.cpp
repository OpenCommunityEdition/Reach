/* ---------- headers */

#include <string.h>

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\hash_table.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\bitmaps\bitmap_tag_definition.h"
#include "omaha\bitmaps\targa_file.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\runtime_state.h"
#include "omaha\main\console.h"
#include "omaha\math\integer_math.h"
#include "omaha\memory\lruv_cache.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\rasterizer\rasterizer_textures_cache.h"
#include "omaha\tag_files\files.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\rasterizer\dx9\rasterizer_dx9_dynamic_geometry.h"
#include "omaha\text\font_fallback.h"
#include "omaha\text\font_group.h"
#include "omaha\text\font_loading.h"
#include "omaha\text\font_package_cache.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\text\\font_cache.cpp"

/* ---------- local declarations */

enum
{
    _unicode_character_not_found = 0x25A1,
};

struct s_font_character_metrics
{
    short character_width;
    unsigned short packed_size;
    short bitmap_width;
    short bitmap_height;
    short bitmap_origin_x;
    short bitmap_origin_y;
};

extern void rasterizer_quad_screenspace_explicit(int16_point2d const (&points)[4], unsigned long color, c_rasterizer_texture_ref texture, bool mirror, e_alpha_blend_mode blend_mode);
extern void datum_clear(void * datum, unsigned int size);
extern rgb_color const * global_real_rgb_yellow;
extern rgb_color const * global_real_rgb_grey;
extern rgb_color const * global_real_rgb_blue;

/* ---------- constants */

const long k_font_cache_maximum_character_count = 800;
const long k_font_cache_maximum_predicted_count = 200;
const long k_font_cache_hash_table_number_of_buckets = 1600;
const long k_font_cache_hash_table_maximum_elements = 800;
const long k_font_character_cache_size = 81920;
const long k_font_character_cache_page_size_bits = 3;
const long k_font_character_cache_page_size = 8;
const long k_font_character_cache_page_count = 10240;

/* ---------- prototypes */

static rgb_color const * font_cache_lruv_render_page_usage_callback(void * context, long row, unsigned char page_info);
static void character_iterator_begin(s_character_iterator * iterator);
static e_character_data_index character_iterator_next(s_character_iterator * iterator);
static void tracking_data_initialize(void);
static void tracking_data_terminate(void);
static void character_cache_initialize(void);
static void character_cache_terminate(void);
static void character_cache_idle(void);
static void character_cache_delete_block_proc(void * unused_context, long block_index, bool deleting_during_block_alloc, bool unused_flag);
static bool character_cache_locked_block_proc(void * unused_context, long block_index);
static void character_data_detach(c_font_cache_mt_safe * font_cache, e_character_data_index character_data_index);
static void character_data_free(c_font_cache_mt_safe * font_cache, e_character_data_index character_data_index);
static void character_data_touch(e_character_data_index character_data_index);
static char const * character_data_describe(e_character_data_index character_data_index);
static bool character_data_locked(e_character_data_index character_data_index);
static unsigned long font_character_hash_function(void const * in_key);
static bool font_character_compare_function(void const * in_key1, void const * in_key2);
static void font_cache_idle_status_lines(void);
static e_character_status font_cache_load_internal(
    c_font_cache_mt_safe * font_cache,
    e_font_id font_id,
    e_utf32 utf_character,
    c_font_cache_flags flags,
    unsigned long * out_character_key,
    e_character_data_index * out_character_data_index,
    s_font_character const ** out_character);
static e_character_data_index character_data_find(unsigned long key);
static e_character_data_index character_data_allocate(
    c_font_cache_mt_safe * font_cache,
    unsigned long key,
    s_font_character const * character,
    long pixel_data_size,
    void const * pixel_data);
static void character_datum_initialize(
    s_character_datum * character_datum,
    unsigned long key,
    long last_used_time,
    short retry_count,
    s_font_character const * character,
    long pixel_data_size,
    void const * pixel_data);
static e_character_status font_cache_retrieve_character(
    unsigned long key,
    c_font_cache_flags flags,
    s_font_character const ** out_character,
    void const ** out_pixel_data);

/* ---------- globals */

bool g_font_cache_debug_list;
bool g_font_cache_debug_graph;
bool g_font_cache_debug_texture;
bool g_font_cache_status;
c_synchronized_int32 g_font_cache_initialized(0);
s_font_cache_globals g_internal_font_cache_globals;
__declspec(thread) s_font_cache_globals * g_font_cache_globals;

/* ---------- public code */

c_font_cache_scope_lock::c_font_cache_scope_lock(void)
{
    m_master_lock = false;
    if (g_font_cache_globals == NULL)
    {
        critical_section_enter_internal(g_omaha_critical_sections[_critical_section_font_cache], _critical_section_recursive_0);
        m_master_lock = true;
        g_font_cache_globals = &g_internal_font_cache_globals;
    }
    assert_tag_debug_untracked_jul_11_2011(275, g_font_cache_globals!= NULL);
}

c_font_cache_scope_lock::~c_font_cache_scope_lock(void)
{
    if (m_master_lock)
    {
        g_font_cache_globals = NULL;
        critical_section_leave_internal(g_omaha_critical_sections[_critical_section_font_cache], _critical_section_recursive_0);
        m_master_lock = false;
    }
}

bool font_cache_locked(void)
{
    return g_font_cache_globals != NULL;
}

void font_cache_new(void)
{
    c_font_cache_scope_lock __local_font_cache_scope_lock;

    if (font_in_emergency_mode())
    {
    }
    else
    {
        status_lines_initialize(g_font_cache_globals->font_cache_status_lines, &g_font_cache_status, k_font_cache_status_line_count);
        tracking_data_initialize();
        character_cache_initialize();
    }

    g_font_cache_initialized.set(1);
    font_cache_precache();
}

void font_cache_delete(void)
{
    c_font_cache_scope_lock __local_font_cache_scope_lock;

    g_font_cache_initialized.set(0);
    character_cache_terminate();
    tracking_data_terminate();
}

void font_cache_list_print_string(void * context, char * string, long string_length, long block_index)
{
    s_character_datum const * character = character_get(static_cast<e_character_data_index>(block_index));
    e_font_index font_index = static_cast<e_font_index>((character->key >> 16) & 0xFFFF);
    e_utf32 utf_character = static_cast<e_utf32>(character->key & 0xFFFF);
    csnzprintf(string, static_cast<size_t>(string_length), "0x%04X(%c)/#%d/%s", utf_character, utf_character <= k_char_max ? utf_character : '?', font_index, font_get_debug_name(font_index));
}

s_character_datum * character_get(e_character_data_index character_index)
{
    assert_tag_debug_untracked_jul_11_2011(310, !font_in_emergency_mode());

    long offset = static_cast<long>(lruv_block_get_address(g_font_cache_globals->character_cache, character_index));
    assert_tag_debug_untracked_jul_11_2011(313, offset>=0 && offset+sizeof(s_character_datum)<=k_font_character_cache_size);
    return static_cast<s_character_datum *>(offset_pointer(g_font_cache_globals->character_base_address, offset));
}

void font_cache_debug_render(void)
{
    c_font_cache_scope_lock __local_font_cache_scope_lock;

    static long profile_index = profiler_add_new_definition("font_cache_debug_render", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 506);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (g_font_cache_debug_texture)
    {
        unsigned long const almost_white = 0xFEFFFFFF;
        unsigned long const black = 0xFF000000;

        bitmap_data const * bitmap = rasterizer_text_cache_get_bitmap();
        c_rasterizer_texture_ref hardware_format = rasterizer_text_cache_get_hardware_format();

        short_rectangle2d bounds;
        c_rasterizer::get_fullscreen_render_title_safe_pixel_bounds(&bounds);
        bounds.x1 = bounds.x0 + bitmap->width;
        bounds.y1 = bounds.y0 + bitmap->height;

        int16_point2d points[4];
        set_point2d(&points[0], bounds.x0, bounds.y0);
        set_point2d(&points[1], bounds.x0, bounds.y1);
        set_point2d(&points[2], bounds.x1, bounds.y1);
        set_point2d(&points[3], bounds.x1, bounds.y0);

        rasterizer_quad_screenspace(points, black, NULL, 0, false);
        rasterizer_quad_screenspace_explicit(points, almost_white, hardware_format, false, _alpha_blend_alpha_blend);
    }

    if (g_font_cache_debug_graph)
    {
        lruv_render_page_usage(g_font_cache_globals->character_cache, "font cache:", font_cache_lruv_render_page_usage_callback, 2, 100);
    }

    if (g_font_cache_debug_list)
    {
        lruv_render_page_list(g_font_cache_globals->character_cache, "font cache list", font_cache_list_print_string);
    }
}

static rgb_color const * font_cache_lruv_render_page_usage_callback(void * context, long row, unsigned char page_info)
{
    rgb_color const * color = NULL;
    switch (row)
    {
    case 0:
        if (TEST_BIT(page_info, _lruv_cache_page_usage_allocated_bit))
        {
            color = global_real_rgb_yellow;
        }
        else
        {
            color = global_real_rgb_grey;
        }
        break;
    case 1:
        if (TEST_BIT(page_info, _lruv_cache_page_usage_allocated_bit))
        {
            if (TEST_BIT(page_info, _lruv_cache_page_usage_used_this_frame_bit))
            {
                color = global_real_rgb_green;
            }
            else if (!TEST_BIT(page_info, _lruv_cache_page_usage_old_bit))
            {
                color = global_real_rgb_blue;
            }
        }
        break;
    }
    return color;
}

void font_cache_flush(void)
{
    if (g_font_cache_initialized.peek() != 0 && !font_in_emergency_mode())
    {
        c_font_cache_mt_safe font_cache;

        {
            c_data_iterator<s_font_cache_predicted_datum> predicted_iterator;
            predicted_iterator.begin(g_font_cache_globals->predicted_data);
            while (predicted_iterator.next())
            {
                datum_delete(g_font_cache_globals->predicted_data, predicted_iterator.get_index());
            }
        }

        font_cache_idle();
        font_cache_idle();

        {
            e_character_data_index character_index;
            s_character_iterator iterator;
            character_iterator_begin(&iterator);
            while ((character_index = character_iterator_next(&iterator)) != _character_data_index_none)
            {
                if (!character_data_locked(character_index))
                {
                    character_data_free(&font_cache, character_index);
                }
            }
        }

        font_package_cache_flush();
        rasterizer_text_cache_flush();
    }
}

static void character_iterator_begin(s_character_iterator * iterator)
{
    assert_tag_debug_untracked_jul_11_2011(321, !font_in_emergency_mode());

    lruv_iterator_begin(g_font_cache_globals->character_cache, &iterator->iterator);
}

static e_character_data_index character_iterator_next(s_character_iterator * iterator)
{
    assert_tag_debug_untracked_jul_11_2011(331, !font_in_emergency_mode());

    lruv_iterator_next(g_font_cache_globals->character_cache, &iterator->iterator);
    return static_cast<e_character_data_index>(iterator->iterator.index);
}

void font_cache_precache(void)
{
    if (!font_in_emergency_mode())
    {
        user_interface_precache_common_characters(_font_id_fallback);
    }
}

void font_cache_get_physical_address_range(void const ** out_lower_bound, void const ** out_upper_bound)
{
    void const * lower_bound = reinterpret_cast<void const *>(-1);
    void const * upper_bound = NULL;

    if (g_font_cache_globals != NULL)
    {
        if (g_font_cache_globals->character_cache != NULL)
        {
            long character_cache_size = lruv_allocation_size(k_font_cache_maximum_character_count);
            lower_bound = lower_bound > g_font_cache_globals->character_cache ? g_font_cache_globals->character_cache : lower_bound;
            upper_bound = upper_bound > offset_pointer(g_font_cache_globals->character_cache, character_cache_size) ? upper_bound : offset_pointer(g_font_cache_globals->character_cache, character_cache_size);
        }
        if (g_font_cache_globals->predicted_data != NULL)
        {
            long predicted_data_size = data_allocation_size(k_font_cache_maximum_predicted_count, sizeof(s_font_cache_predicted_datum), 0);
            lower_bound = lower_bound > g_font_cache_globals->predicted_data ? g_font_cache_globals->predicted_data : lower_bound;
            upper_bound = upper_bound > offset_pointer(g_font_cache_globals->predicted_data, predicted_data_size) ? upper_bound : offset_pointer(g_font_cache_globals->predicted_data, predicted_data_size);
        }
        if (g_font_cache_globals->character_hash_table.is_created())
        {
            void const * hash_table_address = g_font_cache_globals->character_hash_table.get_base_address();
            long hash_table_size = g_font_cache_globals->character_hash_table.allocation_size(k_font_cache_hash_table_number_of_buckets, k_font_cache_hash_table_maximum_elements);
            lower_bound = lower_bound > hash_table_address ? hash_table_address : lower_bound;
            upper_bound = upper_bound > offset_pointer(hash_table_address, hash_table_size) ? upper_bound : offset_pointer(hash_table_address, hash_table_size);
        }
    }

    assert_tag_debug_untracked_jul_11_2011(666, out_lower_bound);
    assert_tag_debug_untracked_jul_11_2011(667, out_upper_bound);
    *out_lower_bound = lower_bound;
    *out_upper_bound = upper_bound;
}

void font_cache_get_virtual_address_range(void const ** out_lower_bound, void const ** out_upper_bound)
{
    void const * lower_bound = reinterpret_cast<void const *>(-1);
    void const * upper_bound = NULL;

    if (g_font_cache_globals != NULL && g_font_cache_globals->character_base_address != NULL)
    {
        lower_bound = lower_bound > g_font_cache_globals->character_base_address ? g_font_cache_globals->character_base_address : lower_bound;
        upper_bound = upper_bound > offset_pointer(g_font_cache_globals->character_base_address, k_font_character_cache_size) ? upper_bound : offset_pointer(g_font_cache_globals->character_base_address, k_font_character_cache_size);
    }

    assert_tag_debug_untracked_jul_11_2011(686, out_lower_bound);
    assert_tag_debug_untracked_jul_11_2011(687, out_upper_bound);
    *out_lower_bound = lower_bound;
    *out_upper_bound = upper_bound;
}

void font_cache_bitmap_save_to_targa(char const * filename)
{
    char path[256];
    s_file_reference targa_file;
    bool const first_pixel_horizontal_is_left = true;
    bool const first_pixel_vertical_is_top = true;
    bool success;

    csnzprintf(path, sizeof(path), "%s.tga", filename);
    file_reference_create_from_path(&targa_file, path, false);

    {
        c_font_cache_scope_lock __local_font_cache_scope_lock;
        bitmap_data const * bitmap = rasterizer_text_cache_get_bitmap();
        c_rasterizer_texture_ref hardware_format = rasterizer_text_cache_get_hardware_format();
        bitmap_data fake_bitmap;
        memcpy(&fake_bitmap, bitmap, sizeof(bitmap_data));
        long pitch;
        fake_bitmap.base_address = hardware_format.lock(&pitch);
        success = targa_export(&targa_file, &fake_bitmap, first_pixel_horizontal_is_left, first_pixel_vertical_is_top);
        hardware_format.unlock();
    }

    if (success)
    {
        output_message("font cache targa file saved to '%s'", path);
    }
    else
    {
        generate_event(_event_error, "ui: failed to export font cache texture to targa file '%s'", path);
    }
}

void font_cache_idle(void)
{
    if (g_font_cache_initialized.peek() != 0 && !font_in_emergency_mode())
    {
        c_font_cache_mt_safe font_cache;

        if (g_font_cache_status)
        {
            font_cache_idle_status_lines();
        }

        character_cache_idle();
        g_font_cache_globals->time++;

        c_data_iterator<s_font_cache_predicted_datum> iterator;
        c_font_cache_flags font_cache_flags;
        font_cache_flags.clear();
        font_cache_flags.set(_font_cache_load_bit, true);
        font_cache_flags.set(_font_cache_predicted_bit, true);
        iterator.begin(g_font_cache_globals->predicted_data);
        while (iterator.next())
        {
            s_font_cache_predicted_datum const * predicted_datum = iterator.get_datum();
            e_font_id font_id = static_cast<e_font_id>((predicted_datum->character_id_key >> 16) & 0xFFFF);
            e_utf32 utf_character = static_cast<e_utf32>(predicted_datum->character_id_key & 0xFFFF);
            e_character_status status = font_cache_load_internal(&font_cache, font_id, utf_character, font_cache_flags, NULL, NULL, NULL);
            if (status != _character_status_loading)
            {
                datum_delete(g_font_cache_globals->predicted_data, iterator.get_index());
            }
        }
    }
}

c_font_cache_mt_safe::c_font_cache_mt_safe(void)
{
}

c_font_cache_mt_safe::~c_font_cache_mt_safe(void)
{
}

long c_font_cache_mt_safe::character_data_get_hardware_block_index(e_character_data_index character_data_index)
{
    long hardware_block_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(807, character_data_index != _character_data_index_none);
    if (character_data_index != _character_data_index_none && !font_in_emergency_mode())
    {
        s_character_datum const * character = character_get(character_data_index);
        hardware_block_index = character->hardware_block_index;
    }
    return hardware_block_index;
}

void c_font_cache_mt_safe::character_data_set_hardware_block_index(e_character_data_index character_data_index, long index)
{
    assert_tag_debug_untracked_jul_11_2011(824, character_data_index != _character_data_index_none);
    if (character_data_index != _character_data_index_none && !font_in_emergency_mode())
    {
        s_character_datum * character = character_get(character_data_index);
        assert_tag_debug_untracked_jul_11_2011(832, index==NONE || character->hardware_block_index==NONE);
        character->hardware_block_index = index;
    }
}

void c_font_cache_mt_safe::character_data_hardware_block_touched(e_character_data_index character_data_index)
{
    assert_tag_debug_untracked_jul_11_2011(842, character_data_index != _character_data_index_none);
    if (character_data_index != _character_data_index_none && !font_in_emergency_mode())
    {
        character_data_touch(character_data_index);
    }
}

bool c_font_cache_mt_safe::get_pixels(unsigned long character_key, e_character_data_index character_data_index, s_font_character const * character, s_static_array<unsigned short, 16384> * pixel_buffer)
{
    void const * pixel_data = NULL;
    bool success = false;

    if (character_data_index != _character_data_index_none)
    {
        s_character_datum const * character_datum = character_get(character_data_index);
        assert_tag_debug_untracked_jul_11_2011(867, character==&character_datum->character);
    }

    pixel_data = offset_pointer(character, sizeof(s_font_character));
    if (pixel_data != NULL)
    {
        long unpacked_pixel_expected = reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_height * reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_width;
        vassert_tag_debug_untracked_jul_11_2011(905, unpacked_pixel_expected <= pixel_buffer->get_count(), c_string_builder("character '%s' is too large (%dx%d==%d > %d pixels)", character_data_describe(character_data_index), reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_width, reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_height, unpacked_pixel_expected, pixel_buffer->get_count()));
        long unpacked_pixel_count = font_unpack_character_pixels(character->packed_size, pixel_data, pixel_buffer->get_count(), pixel_buffer->get_elements());
        if (unpacked_pixel_count == unpacked_pixel_expected)
        {
            success = true;
        }
        else
        {
            generate_event(_event_error, "fonts: character '%s' packed data corrupt (packed %d -> unpacked %d != %dx%d==%d)",
                character_data_describe(character_data_index), character->packed_size, unpacked_pixel_count,
                reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_width, reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_height, unpacked_pixel_expected);
        }
    }
    else
    {
        generate_event(_event_error, "fonts: character '%s' failed to load data", character_data_describe(character_data_index));
    }

    return success;
}

bool c_font_cache_mt_safe::character_load(e_font_id font, e_utf32 character, bool blocking, unsigned long * out_character_key, e_character_data_index * out_character_data_index, s_font_character const ** out_character)
{
    c_font_cache_flags flags;
    flags.clear();
    flags.set(_font_cache_block_bit, blocking);
    flags.set(_font_cache_load_bit, true);
    e_character_status status = font_cache_load_internal(this, font, character, flags, out_character_key, out_character_data_index, out_character);
    return status == _character_status_ready;
}

bool c_font_cache_mt_safe::character_predict(e_font_id font_id, e_utf32 character)
{
    c_font_cache_flags flags;
    flags.clear();
    flags.set(_font_cache_load_bit, true);
    e_character_status status = font_cache_load_internal(this, font_id, character, flags, NULL, NULL, NULL);
    if (status == _character_status_loading)
    {
        bool found = false;
        unsigned long character_id_key = (static_cast<unsigned long>(font_id) << 16) | (character & 0xFFFF);
        c_data_iterator<s_font_cache_predicted_datum> iterator;
        iterator.begin(g_font_cache_globals->predicted_data);
        while (iterator.next())
        {
            if (iterator.get_datum()->character_id_key == character_id_key)
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            long index = datum_new(g_font_cache_globals->predicted_data);
            if (index != NONE)
            {
                s_font_cache_predicted_datum * predicted_character = DATUM_GET(g_font_cache_globals->predicted_data, s_font_cache_predicted_datum, index);
                predicted_character->character_id_key = character_id_key;
            }
        }
    }
    return status != _character_status_loading;
}

c_null_font_cache::c_null_font_cache(void)
{
}

c_null_font_cache::~c_null_font_cache(void)
{
}

long c_null_font_cache::character_data_get_hardware_block_index(e_character_data_index character_data_index)
{
    return NONE;
}

void c_null_font_cache::character_data_set_hardware_block_index(e_character_data_index character_data_index, long index)
{
}

void c_null_font_cache::character_data_hardware_block_touched(e_character_data_index character_data_index)
{
}

bool c_null_font_cache::get_pixels(unsigned long character_key, e_character_data_index character_data_index, s_font_character const * character, s_static_array<unsigned short, 16384> * pixel_buffer)
{
    return false;
}

bool c_null_font_cache::character_predict(e_font_id font_id, e_utf32 character)
{
    return false;
}

bool c_null_font_cache::character_load(e_font_id font, e_utf32 character, bool blocking, unsigned long * out_character_key, e_character_data_index * out_character_data_index, s_font_character const ** out_character)
{
    return false;
}

/* ---------- private code */

static void tracking_data_initialize(void)
{
    g_font_cache_globals->predicted_data = data_new("predicted data", k_font_cache_maximum_predicted_count, sizeof(s_font_cache_predicted_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1055, g_runtime_state_allocation);
    assert_tag_debug_untracked_jul_11_2011(1056, g_font_cache_globals->predicted_data);
    g_font_cache_globals->character_hash_table.create("font character hash table", k_font_cache_hash_table_number_of_buckets, k_font_cache_hash_table_maximum_elements, font_character_hash_function, font_character_compare_function, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1058, g_runtime_state_allocation);
    data_make_valid(g_font_cache_globals->predicted_data);
}

static void tracking_data_terminate(void)
{
    if (g_font_cache_globals->character_hash_table.is_created())
    {
        g_font_cache_globals->character_hash_table.dispose(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1070);
    }
    if (g_font_cache_globals->predicted_data != NULL)
    {
        data_dispose(g_font_cache_globals->predicted_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1075);
        g_font_cache_globals->predicted_data = NULL;
    }
}

static void character_cache_initialize(void)
{
    g_font_cache_globals->character_base_address = runtime_state_malloc_verbose(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1088, "font character data bytes", "", k_font_character_cache_size);
    assert_tag_debug_untracked_jul_11_2011(1089, g_font_cache_globals->character_base_address);
    g_font_cache_globals->character_cache = lruv_new("font character data lruv", k_font_character_cache_page_count, k_font_character_cache_page_size_bits, k_font_cache_maximum_character_count, NULL, character_cache_delete_block_proc, character_cache_locked_block_proc, NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1092, g_runtime_state_allocation, _critical_section_font_cache);
    assert_tag_debug_untracked_jul_11_2011(1093, g_font_cache_globals->character_cache);
    lruv_set_hole_algorithm(g_font_cache_globals->character_cache, static_cast<e_hole_algorithm>(0));
}

static void character_cache_terminate(void)
{
    if (g_font_cache_globals->character_cache != NULL)
    {
        lruv_delete(g_font_cache_globals->character_cache, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1108);
        g_font_cache_globals->character_cache = NULL;
    }
    if (g_font_cache_globals->character_base_address != NULL)
    {
        g_font_cache_globals->character_base_address = NULL;
    }
}

static void character_cache_idle(void)
{
    lruv_idle(g_font_cache_globals->character_cache);
}

static void character_cache_delete_block_proc(void * unused_context, long block_index, bool deleting_during_block_alloc, bool unused_flag)
{
    c_font_cache_mt_safe font_cache;
    character_data_detach(&font_cache, static_cast<e_character_data_index>(block_index));
}

static bool character_cache_locked_block_proc(void * unused_context, long block_index)
{
    return character_data_locked(static_cast<e_character_data_index>(block_index));
}

static void character_data_detach(c_font_cache_mt_safe * font_cache, e_character_data_index character_data_index)
{
    s_character_datum const * character_datum = character_get(character_data_index);
    assert_tag_debug_untracked_jul_11_2011(1287, !character_data_locked(character_data_index));
    if (character_datum->hardware_block_index != NONE)
    {
        rasterizer_text_flush_hardware_character(font_cache, character_datum->hardware_block_index);
        assert_tag_debug_untracked_jul_11_2011(1292, character_datum->hardware_block_index == NONE);
    }
    g_font_cache_globals->character_hash_table.remove(&character_datum->key);
}

static void character_data_free(c_font_cache_mt_safe * font_cache, e_character_data_index character_data_index)
{
    character_data_detach(font_cache, character_data_index);
    lruv_block_delete(g_font_cache_globals->character_cache, character_data_index);
}

static void character_data_touch(e_character_data_index character_data_index)
{
    s_character_datum * character_datum = character_get(character_data_index);
    character_datum->last_used_time = g_font_cache_globals->time;
    lruv_block_touch(g_font_cache_globals->character_cache, character_data_index);
}

static char const * character_data_describe(e_character_data_index character_data_index)
{
    char const * result = NULL;
    if (character_data_index != _character_data_index_none)
    {
        static char x_buffer[256];
        s_character_datum const * character_datum = character_get(character_data_index);
        e_font_index font_index = static_cast<e_font_index>((character_datum->key >> 16) & 0xFFFF);
        e_utf32 character = static_cast<e_utf32>(character_datum->key & 0xFFFF);
        result = csnzprintf(x_buffer, sizeof(x_buffer), "datum 0x%08X font #%d '%s' character 0x%04X", character_data_index, font_index, font_get_debug_name(font_index), character);
    }
    else
    {
        result = "none";
    }
    return result;
}

static bool character_data_locked(e_character_data_index character_data_index)
{
    s_character_datum const * character = character_get(character_data_index);
    bool locked = false;
    long delta_time = g_font_cache_globals->time - character->last_used_time;
    locked = locked || (delta_time <= 1);
    return locked;
}

static unsigned long font_character_hash_function(void const * in_key)
{
    unsigned long const * key = static_cast<unsigned long const *>(in_key);
    unsigned long hash_value = ((*key >> 16) & 0xFFFF) * 3 + ((*key >> 16) & 0xFFFF);
    return hash_value;
}

static bool font_character_compare_function(void const * in_key1, void const * in_key2)
{
    unsigned long const * key1 = static_cast<unsigned long const *>(in_key1);
    unsigned long const * key2 = static_cast<unsigned long const *>(in_key2);
    bool equal = *key1 == *key2;
    return equal;
}

static void font_cache_idle_status_lines(void)
{
    long total_characters = 0;
    long character_locked_count = 0;
    long data_size_locked = 0;
    long data_size_allocated = 0;
    long cache_size;

    {
        e_character_data_index character_index;
        s_character_iterator iterator;
        character_iterator_begin(&iterator);
        while ((character_index = character_iterator_next(&iterator)) != _character_data_index_none)
        {
            s_character_datum const * character = character_get(character_index);
            bool character_locked = character_data_locked(character_index);
            total_characters++;
            character_locked_count += character_locked;
            {
                long packed_size = character->character.packed_size;
                unsigned long character_data_align_up_size = align_up(static_cast<unsigned long>(packed_size + sizeof(s_character_datum)), k_font_character_cache_page_size_bits);
                data_size_allocated += character_data_align_up_size;
                if (character_locked)
                {
                    data_size_locked += character_data_align_up_size;
                }
            }
        }
    }

    cache_size = k_font_character_cache_size;
    status_line_printf(&g_font_cache_globals->font_cache_status_lines[_font_cache_status_line_characters_locked],
        "chars %d/%d (lock %d)", total_characters, k_font_cache_maximum_character_count, character_locked_count);
    status_line_printf(&g_font_cache_globals->font_cache_status_lines[_font_cache_status_line_data_locked],
        "data %.1f/%.1fkb (lock %.1fkb)",
        static_cast<float>(data_size_allocated) / 1024.0f,
        static_cast<float>(k_font_character_cache_size) / 1024.0f,
        static_cast<float>(data_size_locked) / 1024.0f);
    status_line_printf(&g_font_cache_globals->font_cache_status_lines[_font_cache_status_line_predicted_characters],
        "predicted %d/%d", g_font_cache_globals->predicted_data->actual_count, k_font_cache_maximum_predicted_count);
}

static e_character_status font_cache_load_internal(
    c_font_cache_mt_safe * font_cache,
    e_font_id font_id,
    e_utf32 utf_character,
    c_font_cache_flags flags,
    unsigned long * out_character_key,
    e_character_data_index * out_character_data_index,
    s_font_character const ** out_character)
{
    e_font_index font_index = font_get_font_index(font_id);
    s_font_character const * result_character = NULL;
    unsigned long key = static_cast<unsigned long>(NONE);
    e_character_data_index character_data_index = _character_data_index_none;
    e_character_status status = _character_status_invalid;

    if (font_index != _font_index_none)
    {
        key = (static_cast<unsigned long>(font_index) << 16) | (utf_character & 0xFFFF);

        if (font_in_emergency_mode())
        {
            void const * character_pixel_data;
            status = font_cache_retrieve_character(key, flags, &result_character, &character_pixel_data);
        }
        else
        {
            character_data_index = character_data_find(key);
            if (character_data_index != _character_data_index_none)
            {
                s_character_datum const * character = character_get(character_data_index);
                if (character->character.packed_size > 0)
                {
                    status = _character_status_ready;
                    result_character = &character->character;
                }
                else
                {
                    status = _character_status_invalid;
                }
            }
            else if (flags.test(_font_cache_load_bit))
            {
                s_font_character const * character_header;
                void const * character_pixel_data;
                status = font_cache_retrieve_character(key, flags, &character_header, &character_pixel_data);
                if (status == _character_status_invalid)
                {
                    unsigned long no_such_character_key = (static_cast<unsigned long>(font_index) << 16) | static_cast<unsigned long>(_unicode_character_not_found);
                    status = font_cache_retrieve_character(no_such_character_key, flags, &character_header, &character_pixel_data);
                    if (status == _character_status_invalid)
                    {
                        unsigned long null_character_key = static_cast<unsigned long>(font_index) << 16;
                        status = font_cache_retrieve_character(null_character_key, flags, &character_header, &character_pixel_data);
                    }
                }

                if (status == _character_status_ready)
                {
                    character_data_index = character_data_allocate(font_cache, key, character_header, character_header->packed_size, character_pixel_data);
                    if (character_data_index != _character_data_index_none)
                    {
                        s_character_datum const * character = character_get(character_data_index);
                        assert_tag_debug_untracked_jul_11_2011(2069, character->character.packed_size>0);
                        result_character = &character->character;
                    }
                    else
                    {
                        generate_event(_event_error, "fonts: character 0x%08X packed_size %d was retrieved but failed data allocation!", key, character_header->packed_size);
                        status = _character_status_invalid;
                    }
                }
                else if (status == _character_status_invalid)
                {
                    character_data_index = character_data_allocate(font_cache, key, NULL, 0, NULL);
                }
            }
        }

        if (character_data_index != _character_data_index_none)
        {
            character_data_touch(character_data_index);
        }
    }

    if (status == _character_status_ready)
    {
        assert_tag_debug_untracked_jul_11_2011(2098, key!=NONE);
        assert_tag_debug_untracked_jul_11_2011(2099, font_in_emergency_mode() || character_data_index!=_character_data_index_none);
        assert_tag_debug_untracked_jul_11_2011(2100, result_character!=NULL);
        if (out_character_key != NULL)
        {
            *out_character_key = key;
        }
        if (out_character_data_index != NULL)
        {
            *out_character_data_index = character_data_index;
        }
        if (out_character != NULL)
        {
            *out_character = result_character;
        }
    }

    return status;
}

static e_character_data_index character_data_find(unsigned long key)
{
    e_character_data_index index = _character_data_index_none;
    g_font_cache_globals->character_hash_table.find(&key, &index);
    return index;
}

static e_character_data_index character_data_allocate(
    c_font_cache_mt_safe * font_cache,
    unsigned long key,
    s_font_character const * character,
    long pixel_data_size,
    void const * pixel_data)
{
    e_character_data_index datum_index = character_data_find(key);
    if (datum_index == _character_data_index_none)
    {
        if (character != NULL)
        {
            assert_tag_debug_untracked_jul_11_2011(1203, font_character_validate(character));
            assert_tag_debug_untracked_jul_11_2011(1204, pixel_data_size==character->packed_size);
            assert_tag_debug_untracked_jul_11_2011(1205, pixel_data!=NULL);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(1210, pixel_data_size==0);
            assert_tag_debug_untracked_jul_11_2011(1211, pixel_data==NULL);
        }

        datum_index = static_cast<e_character_data_index>(lruv_block_new(g_font_cache_globals->character_cache, pixel_data_size + static_cast<long>(sizeof(s_character_datum)), 1));
        if (datum_index != _character_data_index_none)
        {
            s_character_datum * character_datum = character_get(datum_index);
            character_datum_initialize(character_datum, key, g_font_cache_globals->time, 0, character, pixel_data_size, pixel_data);
            if (g_font_cache_globals->character_hash_table.add(&character_datum->key, &datum_index))
            {
            }
            else
            {
                generate_event(_event_error, "fonts: character 0x%08X '%s' failed to add to hash table", datum_index, key);
                character_data_free(font_cache, datum_index);
                datum_index = _character_data_index_none;
            }
        }
    }
    return datum_index;
}

static void character_datum_initialize(
    s_character_datum * character_datum,
    unsigned long key,
    long last_used_time,
    short retry_count,
    s_font_character const * character,
    long pixel_data_size,
    void const * pixel_data)
{
    datum_clear(character_datum, sizeof(s_character_datum));
    character_datum->key = key;
    character_datum->last_used_time = last_used_time;
    character_datum->hardware_block_index = NONE;
    if (character != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(1355, font_character_validate(character));
        assert_tag_debug_untracked_jul_11_2011(1356, pixel_data_size==character->packed_size);
        assert_tag_debug_untracked_jul_11_2011(1357, pixel_data!=NULL);
        character_datum->character = *character;
        void * pixel_address = offset_pointer(character_datum, sizeof(s_character_datum));
        memcpy(pixel_address, pixel_data, static_cast<size_t>(pixel_data_size));
    }
}

static e_character_status font_cache_retrieve_character(
    unsigned long key,
    c_font_cache_flags flags,
    s_font_character const ** out_character,
    void const ** out_pixel_data)
{
    e_character_status status = _character_status_invalid;

    if (static_cast<e_font_index>(static_cast<short>((key >> 16) & 0xFFFF)) == _font_index_fallback)
    {
        e_utf32 utf_character = static_cast<e_utf32>(key & 0xFFFF);
        if (fallback_font_get_character(utf_character, out_character, out_pixel_data))
        {
            status = _character_status_ready;
        }
    }

    if (status == _character_status_invalid && !font_in_emergency_mode())
    {
        s_font_package_file_header const * package_file_header = font_get_package_header_internal();
        if (package_file_header != NULL)
        {
            long package_index = font_package_table_find_character(package_file_header, key);
            if (package_index != NONE)
            {
                s_font_package const * package = NULL;
                e_font_package_status package_status = font_package_get(package_index, flags, key, &package);
                if (package_status == _font_package_ready)
                {
                    s_font_character const * character = font_package_get_character(package, key);
                    if (character != NULL)
                    {
                        assert_tag_debug_untracked_jul_11_2011(2152, font_character_validate(character));
                        *out_character = character;
                        *out_pixel_data = offset_pointer(character, sizeof(s_font_character));
                        status = _character_status_ready;
                    }
                    else
                    {
                        status = _character_status_invalid;
                    }
                }
                else
                {
                    status = (package_status != _font_package_unavailable) ? _character_status_loading : _character_status_invalid;
                }
            }
        }
    }

    return status;
}
