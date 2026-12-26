/* ---------- headers */

#include "omaha\render\chocalate_mountain_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\math\real_math.h"
#include "omaha\render\camera_fx_settings.h"
#include "omaha\render\lightmap_sample.h"
#include "omaha\render\render_cameras.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\visibility\visibility_collection.h"
#include "omaha\visibility\visibility_collection_render.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool render_debug_use_cholocate_mountain = true;
bool render_debug_use_contrast_adjustment = true;
bool render_debug_use_min_luminance = true;
bool render_debug_use_bounce_to_ambient = true;

static s_tag_struct_legacy_vtable per_object_type_relative_min_luminance_block_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    s_per_object_type_mountain_data::on_new,
};
static s_tag_struct_manual_fixup_definition const per_object_type_relative_min_luminance_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim per_object_type_relative_min_luminance_block_struct_definition_vtable_shim(
    &per_object_type_relative_min_luminance_block_struct_definition_legacy_vtable,
    &per_object_type_relative_min_luminance_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chocolate_mountain_new_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const chocolate_mountain_new_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chocolate_mountain_new_struct_definition_vtable_shim(
    &chocolate_mountain_new_struct_definition_legacy_vtable,
    &chocolate_mountain_new_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_chocolate_mountain_new_vtable =
{
    c_chocolate_mountain::postprocess,
};
s_tag_group_stream_definition legacy_chocolate_mountain_new_stream_definition;
s_tag_group_sync_definition legacy_chocolate_mountain_new_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_chocolate_mountain_new_vtable_shim(
    &legacy_chocolate_mountain_new_vtable,
    &legacy_chocolate_mountain_new_stream_definition,
    &legacy_chocolate_mountain_new_xsync_declaration);

/* ---------- public code */

bool s_per_object_type_mountain_data::on_new(void *datum)
{
    s_per_object_type_mountain_data *data = static_cast<s_per_object_type_mountain_data *>(datum);
    data->m_min_luminance = -1.0f;
    data->m_max_contrast = 0.0f;
    data->m_max_contrast_distant = 0.0f;
    data->m_bounce_to_ambient = 2.0f;
    data->m_bounce_scale = 1.0f;
    return true;
}

bool c_chocolate_mountain::postprocess(long tag_index, bool for_cache_file)
{
    c_chocolate_mountain *mountain = get_modifiable(tag_index);

    switch (mountain->m_postprocessed)
    {
    case 0:
        for (long index = 0; index < mountain->m_per_object_type_min_luminance.count; index++)
        {
            s_per_object_type_mountain_data *data = const_cast<s_per_object_type_mountain_data *>(mountain->get_object_type_data(index));
            data->m_max_contrast_distant = 0.0f;
            data->m_bounce_to_ambient = 2.0f;
            data->m_bounce_scale = 1.0f;
        }
        mountain->m_postprocessed = 1;
        break;
    }

    if (!for_cache_file)
    {
        for (long index = 0; index < mountain->m_per_object_type_min_luminance.count; index++)
        {
            s_per_object_type_mountain_data *data = const_cast<s_per_object_type_mountain_data *>(mountain->get_object_type_data(index));
            if (data->m_max_contrast_distant <= 0.0f)
            {
                data->m_max_contrast_distant = data->m_max_contrast;
            }
            if (data->m_max_contrast > k_real_epsilon)
            {
                data->m_max_contrast_distant = data->m_max_contrast_distant - data->m_max_contrast;
            }
            else
            {
                data->m_max_contrast_distant = 0.0f;
            }
        }
    }

    return true;
}

c_chocolate_mountain * c_chocolate_mountain::get_modifiable(long tag_index)
{
    return static_cast<c_chocolate_mountain *>(tag_get(CHOCALATE_MOUNTAIN_TAG, tag_index));
}

c_chocolate_mountain const * c_chocolate_mountain::get(long tag_index)
{
    return static_cast<c_chocolate_mountain const *>(tag_get(CHOCALATE_MOUNTAIN_TAG, tag_index));
}

void c_chocolate_mountain::get_chocolate_mountain_params(
    long object_type,
    float exposure_value,
    float *min_luminance,
    float *contrast,
    float *bounce_to_ambient,
    float *direct_scale)
{
    *min_luminance = -1.0f;
    *contrast = 0.0f;
    *bounce_to_ambient = 2.0f;
    *direct_scale = 1.0f;

    if (render_debug_use_cholocate_mountain && global_scenario_get()->chocolate_mountain_settings.index != NONE)
    {
        c_chocolate_mountain const *mountain = get(global_scenario_get()->chocolate_mountain_settings.index);
        if (VALID_INDEX(object_type, mountain->m_per_object_type_min_luminance.count))
        {
            s_per_object_type_mountain_data const *data = mountain->get_object_type_data(object_type);
            *contrast = data->m_max_contrast + data->m_max_contrast_distant * real_pin_0_1(exposure_value * (1.0f / 22.0f) + (-3.0f / 22.0f));
            *bounce_to_ambient = data->m_bounce_to_ambient;
            *direct_scale = data->m_bounce_scale;
            *min_luminance = data->m_min_luminance;

            if (*min_luminance > 0.0f)
            {
                c_visibility_collection *current_collection = get_global_camera_collection();
                s_visibility_input *current_input = current_collection->get_input();
                c_player_view *player_view = c_player_view::get_global_player_view(current_input->player_window_index);

                if (player_view != NULL)
                {
                    float exposure = 1.0f;
                    if (cinematic_in_progress())
                    {
                        exposure = player_view->m_window_game_state->m_camera_fx_values.get_render_exposure();
                    }
                    else
                    {
                        exposure = player_view->m_render_exposure;
                    }

                    *min_luminance = *min_luminance / exposure;
                }
            }
        }
    }
}

void c_chocolate_mountain::apply_chocolate_mountain(
    long object_type,
    float exposure_value,
    s_lightmap_sample *sample,
    float *out_scale)
{
    float min_luminance;
    float contrast_adjustment;
    float bounce_to_ambient;
    float direct_scale;

    get_chocolate_mountain_params(object_type, exposure_value, &min_luminance, &contrast_adjustment, &bounce_to_ambient, &direct_scale);

    if (render_debug_use_bounce_to_ambient && bounce_to_ambient > k_real_epsilon)
    {
        sample->m_dual_vmf.lights[1].color.red += bounce_to_ambient * sample->m_secondary_analytical_light.color.red;
        sample->m_dual_vmf.lights[1].color.green += bounce_to_ambient * sample->m_secondary_analytical_light.color.green;
        sample->m_dual_vmf.lights[1].color.blue += bounce_to_ambient * sample->m_secondary_analytical_light.color.blue;
    }

    sample->m_secondary_analytical_light.color.red *= direct_scale;
    sample->m_secondary_analytical_light.color.green *= direct_scale;
    sample->m_secondary_analytical_light.color.blue *= direct_scale;

    if (render_debug_use_contrast_adjustment && contrast_adjustment > k_real_epsilon)
    {
        sample->adjust_contrast(contrast_adjustment, true);
    }

    if (render_debug_use_min_luminance && min_luminance > k_real_epsilon)
    {
        float intensity = sample->get_intensity(true);
        intensity = real_max(intensity, k_real_epsilon);
        *out_scale = real_max(min_luminance / intensity, 1.0f);
    }
}
