#ifndef __CHOCALATE_MOUNTAIN_DEFINITIONS_H__
#define __CHOCALATE_MOUNTAIN_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\render\\chocalate_mountain_definitions.h"

/* ---------- constants */

enum
{
    CHOCALATE_MOUNTAIN_TAG = 'chmt',
};

#ifndef VALID_INDEX
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#endif

/* ---------- definitions */

struct s_lightmap_sample;

struct s_per_object_type_mountain_data
{
    float m_min_luminance;
    float m_max_contrast;
    float m_max_contrast_distant;
    float m_bounce_to_ambient;
    float m_bounce_scale;

    static bool on_new(void *datum);
};

class c_chocolate_mountain
{
public:
    static bool postprocess(long tag_index, bool for_cache_file);
    static c_chocolate_mountain * get_modifiable(long tag_index);
    static c_chocolate_mountain const * get(long tag_index);
    static void get_chocolate_mountain_params(long object_type, float exposure_value, float *min_luminance, float *contrast, float *bounce_to_ambient, float *direct_scale);
    static void apply_chocolate_mountain(long object_type, float exposure_value, s_lightmap_sample *sample, float *out_scale);

    s_per_object_type_mountain_data const * get_object_type_data(long object_type) const
    {
        assert_tag_debug_untracked_jul_11_2011(50, VALID_INDEX(object_type, m_per_object_type_min_luminance.count));
        return static_cast<s_per_object_type_mountain_data const *>(
            tag_block_get_element_with_size(&m_per_object_type_min_luminance, object_type, sizeof(s_per_object_type_mountain_data)));
    }

    bool m_postprocessed;
    s_tag_block m_per_object_type_min_luminance;
};

/* ---------- prototypes */

/* ---------- globals */

extern bool render_debug_use_cholocate_mountain;
extern bool render_debug_use_contrast_adjustment;
extern bool render_debug_use_min_luminance;
extern bool render_debug_use_bounce_to_ambient;

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CHOCALATE_MOUNTAIN_DEFINITIONS_H__

