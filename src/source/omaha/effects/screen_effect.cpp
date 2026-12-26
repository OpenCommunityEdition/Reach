/* ---------- headers */

#include "omaha\effects\screen_effect.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\camera\director.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\math\color_math.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render_cameras.h"
#include "graphicslib\render_time.h"
#include "omaha\render\render_debug.h"
#include "omaha\render_methods\render_method_types.h"
#include "omaha\render\render_objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_group_definitions.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\screen_effect.cpp"

/* ---------- external declarations */

extern float angle_between_vectors3d(vector3d const * a, vector3d const * b);
extern float real_min_with_1(float value);
extern float tan(float x);
extern float atan(float x);

/* ---------- constants */

#undef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#undef MIN
#define MIN(a, b) ((a) > (b) ? (b) : (a))

#undef PIN
#define PIN(v, lo, hi) (MAX(v, lo) < (hi) ? MAX(v, lo) : (hi))

/* ---------- prototypes */

void __tls_set_g_screen_effect_data_allocator(void * new_address);
static void screen_effect_definition_accumulate(long definition_index, float falloff, float time, s_screen_effect_settings * settings, s_screen_effect_shader_sample_result * shader_result);
static void debug_screen_effect(long definition_index, long effect_index, s_screen_effect_datum * datum, float falloff);

/* ---------- globals */

bool g_render_screen_effects = true;
float g_screen_effect_hud_alpha_scale = 1.0f;
float g_screen_effect_user_camera_shake[k_number_of_output_users];
static char g_debug_screen_effect_buffer[2048];
bool g_render_debug_screen_effects = false;

__declspec(thread) s_data_array * screen_effect_data;

t_restricted_allocation_manager<4, 0, 0, &__tls_set_g_screen_effect_data_allocator> g_screen_effect_data_allocator;

static s_tag_struct_legacy_vtable screen_effect_scalar_function_struct_vtable;
static s_tag_struct_manual_fixup_definition screen_effect_scalar_function_struct_manual_fixup;
static s_tag_struct_legacy_vtable screen_effect_scalar_object_function_struct_vtable;
static s_tag_struct_manual_fixup_definition screen_effect_scalar_object_function_struct_manual_fixup;
static s_tag_struct_manual_fixup_definition single_screen_effect_struct_definition_manual_fixup;
static s_tag_struct_manual_fixup_definition area_screen_effect_struct_definition_manual_fixup;

s_tag_group_legacy_vtable legacy_area_screen_effect_vtable;
s_tag_group_stream_definition legacy_area_screen_effect_stream_definition;
s_tag_group_sync_definition legacy_area_screen_effect_xsync_declaration;

static c_legacy_tag_struct_vtable_shim screen_effect_scalar_function_struct_vtable_shim(
    &screen_effect_scalar_function_struct_vtable, &screen_effect_scalar_function_struct_manual_fixup);
static c_legacy_tag_struct_vtable_shim screen_effect_scalar_object_function_struct_vtable_shim(
    &screen_effect_scalar_object_function_struct_vtable, &screen_effect_scalar_object_function_struct_manual_fixup);

static s_tag_field screen_effect_scalar_function_struct_fields[] =
{
    { _field_custom, 0, 0, reinterpret_cast<void const *>(-1) },
    { _field_struct, "Mapping", &mapping_function },
    { _field_terminator }
};

static s_tag_struct_definition screen_effect_scalar_function_struct =
{
    "screen_effect_scalar_function_struct",
    "screen_effect_scalar_function_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1057,
    { { 0xD2D2C2B8, 0xA3D24359, 0x8D127DD8, 0x7EB7F3D8 } },
    screen_effect_scalar_function_struct_fields,
    sizeof(c_function_definition), "sizeof(s_screen_effect_scalar_function)",
    0, 'sfqx', -1, 0, 0, 0, 0, 0, false,
    &screen_effect_scalar_function_struct_vtable_shim
};

static s_tag_field screen_effect_scalar_object_function_struct_fields[] =
{
    { _field_string_id, "Input Variable!", 0, reinterpret_cast<void const *>('fnin') },
    { _field_string_id, "Range Variable!", 0, reinterpret_cast<void const *>('fnir') },
    { _field_custom, 0, 0, reinterpret_cast<void const *>(-1) },
    { _field_struct, "Mapping", &mapping_function },
    { _field_terminator }
};

static s_tag_struct_definition screen_effect_scalar_object_function_struct =
{
    "screen_effect_scalar_object_function_struct",
    "screen_effect_scalar_object_function_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1067,
    { { 0x92C128E6, 0x4B424665, 0x80E1707B, 0xCE6CDB1D } },
    screen_effect_scalar_object_function_struct_fields,
    2 * sizeof(long) + sizeof(c_function_definition), "sizeof(s_screen_effect_scalar_object_function)",
    0, 'sfrx', -1, 0, 0, 0, 0, 0, false,
    &screen_effect_scalar_object_function_struct_vtable_shim
};

static char const * area_screen_effect_global_flags_definition_strings[] =
{
    "play sequentially - ignore delay settings",
    "debug this screen effect",
    "force delete when attached to dead object",
    "force max one per object"
};

static s_string_list_definition area_screen_effect_global_flags_definition =
{
    "area_screen_effect_global_flags_definition",
    4,
    area_screen_effect_global_flags_definition_strings,
    0,
    0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1096 }
};

static char const * area_screen_effect_global_hidden_flags_definition_strings[] =
{
    "update thread",
    "render thread"
};

static s_string_list_definition area_screen_effect_global_hidden_flags_definition =
{
    "area_screen_effect_global_hidden_flags_definition",
    2,
    area_screen_effect_global_hidden_flags_definition_strings,
    0,
    0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1109 }
};

static char const * area_screen_effect_flags_definition_strings[] =
{
    "debug disable",
    "allow effect outside radius",
    "unattached",
    "first person{first person only}",
    "third person{third person only}",
    "disable camera falloffs{cinematic}#disables distance and angle falloffs",
    "only affects attached object"
};

static s_string_list_definition area_screen_effect_flags_definition =
{
    "area_screen_effect_flags_definition",
    7,
    area_screen_effect_flags_definition_strings,
    0,
    0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1118 }
};

static char const * area_screen_effect_hidden_flags_definition_strings[] =
{
    "update thread",
    "render thread"
};

static s_string_list_definition area_screen_effect_hidden_flags_definition =
{
    "area_screen_effect_hidden_flags_definition",
    2,
    area_screen_effect_hidden_flags_definition_strings,
    0,
    0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1137 }
};

s_tag_reference_definition global_screen_shader_reference = { 0, 'rmss', 0 };

static s_tag_struct_legacy_vtable single_screen_effect_struct_definition_vtable = { 0, s_single_screen_effect_definition::postprocess, s_single_screen_effect_definition::on_new };
static c_legacy_tag_struct_vtable_shim single_screen_effect_struct_definition_vtable_shim(
    &single_screen_effect_struct_definition_vtable, &single_screen_effect_struct_definition_manual_fixup);

static s_tag_field single_screen_effect_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_word_flags, "flags", &area_screen_effect_flags_definition },
    { _field_word_flags, "hidden flags!", &area_screen_effect_hidden_flags_definition },
    { _field_explanation, "DISTANCE FALLOFF", "controls the maximum distance and the distance falloff of this effect\nNOTE: not used for scenario global effects" },
    { _field_real, "maximum distance:world units#the maximum distance this screen effect will affect" },
    { _field_struct, "distance falloff", &screen_effect_scalar_function_struct },
    { _field_explanation, "TIME EVOLUTION", "controls the lifetime and time falloff of this effect\nNOTE: not used for scenario global effects" },
    { _field_real, "delay:seconds#the effect will start after this many seconds (ignored if the play sequentially flag is set)" },
    { _field_real, "lifetime:seconds#the effect is destroyed after this many seconds (0 = never dies)" },
    { _field_struct, "time falloff", &screen_effect_scalar_function_struct },
    { _field_explanation, "ANGLE FALLOFF", "controls the falloff of this effect based on how close you are to looking directly at it\nNOTE: not used for scenario global effects" },
    { _field_struct, "angle falloff", &screen_effect_scalar_function_struct },
    { _field_explanation, "OBJECT FALLOFF", "applies a falloff based on an object function - ignored if the effect is not attached to an object" },
    { _field_struct, "object falloff", &screen_effect_scalar_object_function_struct },
    { _field_explanation, "EFFECTS", "a selection of effects to choose from\nin the case of overlapping effects, the maximum will be taken" },
    { _field_real, "exposure boost:stops#increase in exposure" },
    { _field_real, "exposure deboost:stops#decrease in exposure" },
    { _field_real, "hue left:degrees [0-360]#shifts hue R->G->B" },
    { _field_real, "hue right:degrees [0-360]#shifts hue B->G->R" },
    { _field_real, "saturation:[0-1]#increases saturation" },
    { _field_real, "desaturation:[0-1]#decreases saturation" },
    { _field_real, "contrast enhance:[0-1]#contrast increase" },
    { _field_real, "gamma enhance:[0-10]#gamma increase" },
    { _field_real, "gamma reduce:[0-10]#gamma increase" },
    { _field_real, "bright noise:[0-1]#add bright noise contribution, 0 turns it off, 1: full on" },
    { _field_real, "dark noise:[0-1]#add dark noise contribution, 0 turns it off, 1: full on" },
    { _field_real_rgb_color, "color filter#this color is multiplied on top" },
    { _field_real_rgb_color, "color floor#this color is subtracted" },
    { _field_real, "tron:[0-1]#adds a full-screen tron effect" },
    { _field_real, "motion suck:[-2, 2]#adds motion-blur towards or away from this screen effect" },
    { _field_real_vector_3d, "motion suck direction!:[do not edit]#do not edit" },
    { _field_real, "horizontal blur:[0-10] expensive#blurs the entire screen" },
    { _field_real, "vertical blur:[0-10] expensive#blurs the entire screen" },
    { _field_real, "vision mode:[0-1]#turns on the global vision mode" },
    { _field_real, "hud fade:[0-1]#fades the chud" },
    { _field_real, "fov in:[0-1]#zooms in the field of view" },
    { _field_real, "fov out:[0-1]#zooms out the field of view" },
    { _field_real, "screen shake:[0-1]#shakes the entire screen" },
    { _field_tag_reference, "shader effect#applies this shader to the entire screen", &global_screen_shader_reference },
    { _field_terminator }
};

static s_tag_struct_definition single_screen_effect_struct_definition =
{
    "single_screen_effect",
    "single_screen_effect",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1149,
    { { 0x2E559B36, 0x4E3546A7, 0xA1AE1E29, 0x90AA239F } },
    single_screen_effect_struct_definition_fields,
    sizeof(s_single_screen_effect_definition), "sizeof(s_single_screen_effect_definition)",
    0, 0xFFFFFFFF, -1, 0, 0, 0, 0, 0, false,
    &single_screen_effect_struct_definition_vtable_shim
};

static s_tag_block_definition single_screen_effect_block =
{
    "single_screen_effect",
    "single_screen_effect",
    s_area_screen_effect_definition::k_maximum_effects_per_tag,
    "s_area_screen_effect_definition::k_maximum_effects_per_tag",
    &single_screen_effect_struct_definition
};

static s_tag_struct_legacy_vtable area_screen_effect_struct_definition_vtable = { 0, s_area_screen_effect_definition::postprocess, s_area_screen_effect_definition::on_new };
static c_legacy_tag_struct_vtable_shim area_screen_effect_struct_definition_vtable_shim(
    &area_screen_effect_struct_definition_vtable, &area_screen_effect_struct_definition_manual_fixup);

static s_tag_field area_screen_effect_struct_definition_fields[] =
{
    { _field_word_flags, "global flags", &area_screen_effect_global_flags_definition },
    { _field_word_flags, "global hidden flags!", &area_screen_effect_global_hidden_flags_definition },
    { _field_block, "screen effects", &single_screen_effect_block },
    { _field_terminator }
};

static s_tag_struct_definition area_screen_effect_struct_definition =
{
    "area_screen_effect_struct_definition",
    "area_screen_effect_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1245,
    { { 0xE25095D4, 0x57E84346, 0xAA15B7AB, 0x8088091E } },
    area_screen_effect_struct_definition_fields,
    sizeof(s_area_screen_effect_definition), "sizeof(s_area_screen_effect_definition)",
    0, 0xFFFFFFFF, -1, 0, 0, 0, 0, 0, false,
    &area_screen_effect_struct_definition_vtable_shim
};

s_tag_block_definition area_screen_effect_block =
{
    "area_screen_effect_block",
    "area_screen_effect_block",
    1,
    "1",
    &area_screen_effect_struct_definition
};

/* ---------- tag groups */

#include "omaha\tag_files\tag_field_locator.h"

c_legacy_tag_group_vtable_shim legacy_area_screen_effect_vtable_shim(
    &legacy_area_screen_effect_vtable,
    &legacy_area_screen_effect_stream_definition,
    &legacy_area_screen_effect_xsync_declaration);

s_tag_group area_screen_effect_group =
{
    "area_screen_effect",
    2,
    'sefc',
    static_cast<unsigned long>(NONE),
    1,
    false,
    &legacy_area_screen_effect_vtable_shim,
    &area_screen_effect_block,
    { 0 }
};

s_tag_reference_definition global_area_screen_effect_reference = { 0, 'sefc', 0 };

#include "omaha\objects\object_definitions.h"

/* ---------- public code */

void __tls_set_g_screen_effect_data_allocator(void * new_address)
{
    data_set_new_base_address(&screen_effect_data, static_cast<s_data_array *>(new_address));
}

c_global_screen_effect_state::c_global_screen_effect_state(void)
{
    for (unsigned long index = 0; index < k_maximum_global_screen_effects; index++)
    {
        m_screen_effects[index].tag_index = NONE;
        m_screen_effects[index].alpha = 0.0f;
        m_screen_effects[index].time_input = 0.0f;
    }
}

void c_global_screen_effect_state::add_screen_effect(long tag_index, float time_input)
{
    bool added = false;
    if (!(tag_index != NONE))
    {
        if (!assert_handle("tag_index!=NONE", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 114))
        {
            if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
        }
    }

    for (unsigned long index = 0; index < k_maximum_global_screen_effects && !added; index++)
    {
        if (m_screen_effects[index].tag_index == NONE)
        {
            m_screen_effects[index].tag_index = tag_index;
            m_screen_effects[index].alpha = 1.0f;
            m_screen_effects[index].time_input = time_input;
            added = true;
        }
    }

    if (!added)
    {
        if (!assert_handle("increase number of m_screen_effects", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 130))
        {
            if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
        }
    }
}

void screen_effect_initialize(void)
{
    screen_effect_data = data_new("screen_effect", 64, sizeof(s_screen_effect_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 138, &g_screen_effect_data_allocator);

    if (screen_effect_data == 0)
    {
        if (!assert_handle("couldn't allocate screen effect globals", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 141))
        {
            if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
        }
    }
}

void screen_effect_initialize_for_new_map(void)
{
    data_make_valid(screen_effect_data);
}

void screen_effect_dispose_from_old_map(void)
{
    data_make_invalid(screen_effect_data);
}

void screen_effect_dispose(void)
{
    if (screen_effect_data != 0)
    {
        data_dispose(screen_effect_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 165);
        screen_effect_data = 0;
    }
}

void screen_effect_reset(void)
{
    c_data_iterator<struct screen_effect_datum> iterator;
    iterator.begin(screen_effect_data);
    while (iterator.next())
    {
        screen_effect_destroy(iterator.get_index());
    }

    screen_effect_dispose_from_old_map();
    screen_effect_initialize_for_new_map();
}

void screen_effect_update(float dt)
{
    for (long screen_effect_index = data_next_index(screen_effect_data, NONE);
        screen_effect_index != NONE;
        screen_effect_index = data_next_index(screen_effect_data, screen_effect_index))
    {
        s_screen_effect_datum * screen_effect = s_screen_effect_datum::get(screen_effect_index);
        screen_effect->time_accumulator += dt;

        bool alive = false;
        s_area_screen_effect_definition const * definition = s_area_screen_effect_definition::get(screen_effect->definition_index);
        for (long index = 0; index < definition->effects.count; index++)
        {
            s_single_screen_effect_definition const * effect = definition->get_effect(index);
            if (effect->lifetime <= 0.0f || screen_effect->time_accumulator <= effect->lifetime + effect->time_delay)
            {
                alive = true;
            }
        }

        if (alive)
        {
            alive = screen_effect->update_position();
        }

        if (!alive && !screen_effect->flags.test(s_screen_effect_datum::_screen_effect_datum_persist_if_object_dies_bit))
        {
            screen_effect_destroy(screen_effect_index);
        }
    }
}

s_area_screen_effect_definition const * s_area_screen_effect_definition::get(long tag_index)
{
    return static_cast<s_area_screen_effect_definition const *>(tag_get(0x73656663UL, tag_index));
}

s_single_screen_effect_definition const * s_area_screen_effect_definition::get_effect(long index) const
{
    return static_cast<s_single_screen_effect_definition const *>(tag_block_get_element_with_size(&effects, index, sizeof(s_single_screen_effect_definition)));
}

s_single_screen_effect_definition * s_area_screen_effect_definition::get_effect_modifiable(long index) const
{
    return static_cast<s_single_screen_effect_definition *>(tag_block_get_element_with_size(&effects, index, sizeof(s_single_screen_effect_definition)));
}

s_screen_effect_datum * s_screen_effect_datum::get(long screen_effect_datum_index)
{
    return DATUM_GET(screen_effect_data, s_screen_effect_datum, screen_effect_datum_index);
}

bool s_screen_effect_datum::update_position(void)
{
    bool result = true;

    switch (position_type)
    {
    case _position_attached_to_object:
        {
            s_object_data * object = static_cast<s_object_data *>(object_try_and_get_and_verify_type(position.attached_to_object.object_index, 0xFFFFFFFFUL));
            if (object != 0)
            {
                real_matrix4x3 const * node_matrix = object_get_node_matrix(position.attached_to_object.object_index, position.attached_to_object.node_index);
                matrix4x3_transform_point(node_matrix, &position.attached_to_object.node_position, &world_position);

                if (flags.test(_screen_effect_datum_die_if_object_dead_bit) && object->damage_flags.test(_object_dead_bit))
                {
                    result = false;
                }
            }
            else
            {
                result = false;
            }
        }
        break;
    default:
        break;
    }

    return result;
}

long s_screen_effect_datum::get_attached_object_index(void)
{
    long result = NONE;

    switch (position_type)
    {
    case _position_attached_to_object:
        if (object_try_and_get_and_verify_type(position.attached_to_object.object_index, 0xFFFFFFFFUL) != 0)
        {
            result = position.attached_to_object.object_index;
        }
        break;
    default:
        break;
    }

    return result;
}

void screen_effect_destroy(long screen_effect_datum_index)
{
    datum_delete(screen_effect_data, screen_effect_datum_index);
}

long screen_effect_new(long definition_index, long object_index, short node_index, real_point3d const * position)
{
    s_area_screen_effect_definition const * definition = s_area_screen_effect_definition::get(definition_index);
    long screen_effect_index = NONE;

    if (definition->flags.test(s_area_screen_effect_definition::_area_screen_effect_allow_only_one_instance_per_object_bit))
    {
        for (long existing_index = data_next_index(screen_effect_data, NONE);
            existing_index != NONE;
            existing_index = data_next_index(screen_effect_data, existing_index))
        {
            s_screen_effect_datum * existing = s_screen_effect_datum::get(existing_index);
            if (existing->definition_index == definition_index && existing->get_attached_object_index() == object_index)
            {
                goto end_screen_effect_new;
            }
        }
    }

    screen_effect_index = datum_new(screen_effect_data);
    if (screen_effect_index != NONE)
    {
        s_screen_effect_datum * screen_effect = s_screen_effect_datum::get(screen_effect_index);
        screen_effect->definition_index = definition_index;

        if (object_index != NONE)
        {
            screen_effect->position_type = s_screen_effect_datum::_position_attached_to_object;
            screen_effect->position.attached_to_object.object_index = object_index;
            screen_effect->position.attached_to_object.node_index = node_index;
            screen_effect->position.attached_to_object.node_position = *position;
            screen_effect->flags.set(
                s_screen_effect_datum::_screen_effect_datum_die_if_object_dead_bit,
                definition->flags.test(s_area_screen_effect_definition::_area_screen_effect_force_delete_when_attached_to_dead_object_bit));
            screen_effect->update_position();
        }
        else
        {
            screen_effect->position_type = s_screen_effect_datum::_position_fixed_worldspace;
            screen_effect->world_position = *position;
        }

        screen_effect->time_accumulator = 0.0f;
    }

end_screen_effect_new:
    return screen_effect_index;
}

void s_screen_effect_settings::set_defaults(void)
{
    exposure_boost = 0.0f;
    exposure_deboost = 0.0f;
    hue_left = 0.0f;
    hue_right = 0.0f;
    saturation = 0.0f;
    desaturation = 0.0f;
    contrast_enhance = 0.0f;
    gamma_enhance = 0.0f;
    gamma_reduce = 0.0f;
    bright_noise = 0.0f;
    dark_noise = 0.0f;
    set_real_linear_rgb_color(&color_filter, 1.0f, 1.0f, 1.0f);
    set_real_linear_rgb_color(&color_floor, 0.0f, 0.0f, 0.0f);
    tron = 0.0f;
    motion_suck = 0.0f;
    motion_suck_direction.i = 0.0f;
    motion_suck_direction.j = 0.0f;
    motion_suck_direction.k = 0.0f;
    horizontal_blur = 0.0f;
    vertical_blur = 0.0f;
    vision_mode = 0.0f;
    hud_fade = 0.0f;
}

void s_screen_effect_camera_settings::set_defaults(void)
{
    fov_in = 0.0f;
    fov_out = 0.0f;
    screen_shake = 0.0f;
}

void s_screen_effect_shader_sample_result::set_defaults(void)
{
    for (long index = 0; index < k_maximum_screen_effect_shaders; index++)
    {
    }
    shader_count = 0;
}

void s_screen_effect_settings::accumulate_settings(s_screen_effect_settings const * source, vector3d const * direction, float falloff)
{
    falloff = PIN(falloff, 0.0f, 1.0f);

    exposure_boost = MAX(exposure_boost, falloff * source->exposure_boost);
    exposure_deboost = MAX(exposure_deboost, falloff * source->exposure_deboost);
    hue_left = MAX(hue_left, falloff * source->hue_left);
    hue_right = MAX(hue_right, falloff * source->hue_right);
    saturation = MAX(saturation, falloff * source->saturation);
    desaturation = MAX(desaturation, falloff * source->desaturation);
    contrast_enhance = MAX(contrast_enhance, falloff * source->contrast_enhance);
    gamma_enhance = MAX(gamma_enhance, falloff * source->gamma_enhance);
    gamma_reduce = MAX(gamma_reduce, falloff * source->gamma_reduce);
    bright_noise = MAX(bright_noise, falloff * source->bright_noise);
    dark_noise = MAX(dark_noise, falloff * source->dark_noise);

    color_filter.red = MIN(color_filter.red, (1.0f - falloff) + falloff * source->color_filter.red);
    color_filter.green = MIN(color_filter.green, (1.0f - falloff) + falloff * source->color_filter.green);
    color_filter.blue = MIN(color_filter.blue, (1.0f - falloff) + falloff * source->color_filter.blue);

    color_floor.red = MAX(color_floor.red, falloff * source->color_floor.red);
    color_floor.green = MAX(color_floor.green, falloff * source->color_floor.green);
    color_floor.blue = MAX(color_floor.blue, falloff * source->color_floor.blue);

    tron = MAX(tron, falloff * source->tron);
    horizontal_blur = MAX(horizontal_blur, falloff * source->horizontal_blur);
    vertical_blur = MAX(vertical_blur, falloff * source->vertical_blur);
    vision_mode = MAX(vision_mode, falloff * source->vision_mode);
    hud_fade = MAX(hud_fade, falloff * source->hud_fade);

    float motion_suck_scale = falloff * source->motion_suck;
    vector3d normalized_direction = *direction;
    normalize3d(&normalized_direction);

    motion_suck = MAX(motion_suck, motion_suck_scale);
    motion_suck_direction.i += normalized_direction.i * motion_suck_scale;
    motion_suck_direction.j += normalized_direction.j * motion_suck_scale;
    motion_suck_direction.k += normalized_direction.k * motion_suck_scale;
}

void s_screen_effect_camera_settings::accumulate_settings(s_screen_effect_camera_settings const * source, vector3d const * direction, float falloff)
{
    fov_in = MAX(fov_in, falloff * source->fov_in);
    fov_out = MAX(fov_out, falloff * source->fov_out);
    screen_shake = MAX(screen_shake, falloff * source->screen_shake);
}

void s_screen_effect_shader_sample_result::accumulate_settings(s_screen_effect_shader_settings const * settings, float falloff, float time, long object_index)
{
    if (!(falloff > 0.0f))
    {
        if (!assert_handle("falloff > 0.0f", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 465))
        {
            if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
        }
    }

    if (settings->screen_shader.index != NONE && shader_count < k_maximum_screen_effect_shaders)
    {
        c_render_method_shader_screen const * shader = c_render_method_shader_screen::get(settings->screen_shader.index);
        long insert_before;
        for (insert_before = 0; insert_before < shader_count; insert_before++)
        {
            if (shaders[insert_before].sort_order >= shader->sort_order)
            {
                break;
            }
        }

        if (!(insert_before >= 0 && insert_before < shader_count + 1))
        {
            if (!assert_handle("VALID_INDEX(insert_before, shader_count+1)", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 479))
            {
                if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
            }
        }

        for (long index = shader_count - 1; index >= insert_before; index--)
        {
            shaders[index + 1] = shaders[index];
        }

        shader_count++;
        s_screen_effect_shader_sample_entry * entry = &shaders[insert_before];
        entry->tag_index = settings->screen_shader.index;
        entry->falloff = falloff;
        entry->time = time;
        entry->object_index = object_index;
        entry->sort_order = shader->sort_order;
    }
}

bool s_single_screen_effect_definition::is_visible(float time, long attached_object_index, e_output_user_index output_user_index) const
{
    bool visible = false;

    if (!flags.test(_single_screen_effect_debug_disable_bit))
    {
        visible = (lifetime <= 0.0f || (time > time_delay && time <= lifetime + time_delay));

        if (visible && output_user_index != k_output_user_none)
        {
            if (flags.test(_single_screen_effect_first_person_only_bit)
                || flags.test(_single_screen_effect_third_person_only_bit)
                || flags.test(_single_screen_effect_unattached_bit))
            {
                long user_unit_index = player_mapping_get_unit_by_output_user(output_user_index);
                if (attached_object_index != NONE && (user_unit_index == attached_object_index || !flags.test(_single_screen_effect_only_affects_attached_object_bit)))
                {
                    if (render_object_is_first_person_or_child_weapon(output_user_index, attached_object_index))
                    {
                        if (!flags.test(_single_screen_effect_first_person_only_bit))
                        {
                            visible = false;
                        }
                    }
                    else if (render_object_is_third_person(output_user_index, attached_object_index))
                    {
                        if (!flags.test(_single_screen_effect_third_person_only_bit))
                        {
                            visible = false;
                        }
                    }
                    else
                    {
                        if (!flags.test(_single_screen_effect_unattached_bit))
                        {
                            visible = false;
                        }
                    }
                }
                else
                {
                    if (!flags.test(_single_screen_effect_unattached_bit))
                    {
                        visible = false;
                    }
                }
            }
        }
    }

    return visible;
}

float s_single_screen_effect_definition::evaluate_falloff(float distance_world, float angle_radians, float time_seconds, long object_index, float * out_time_input) const
{
    float falloff = 1.0f;

    if (!flags.test(_single_screen_effect_allow_effect_outside_radius_bit)
        && !flags.test(_single_screen_effect_disable_distance_angle_falloff_bit)
        && distance_world > radius)
    {
        falloff = 0.0f;
    }
    else
    {
        if (!flags.test(_single_screen_effect_disable_distance_angle_falloff_bit))
        {
            float distance_input = distance_world / radius;
            falloff *= distance_falloff.evaluate_scalar(PIN(distance_input, 0.0f, 1.0f), 0.5f);
        }

        if (lifetime <= k_real_epsilon)
        {
            *out_time_input = time_seconds;
        }
        else
        {
            *out_time_input = (time_seconds - time_delay) / lifetime;
            *out_time_input = PIN(*out_time_input, 0.0f, 1.0f);
        }

        falloff *= time_falloff.evaluate_scalar(*out_time_input, 0.5f);

        if (!flags.test(_single_screen_effect_disable_distance_angle_falloff_bit))
        {
            float angle_input = angle_radians / k_pi;
            falloff *= angle_falloff.evaluate_scalar(PIN(angle_input, 0.0f, 1.0f), 0.5f);
        }

        if (object_index != NONE)
        {
            float object_input = *out_time_input;
            switch (object_falloff_input)
            {
            case 0:
                break;
            default:
                object_input = object_get_function_value_simple(object_index, object_falloff_input, NONE);
                break;
            }

            float object_range = 0.5f;
            switch (object_falloff_range_input)
            {
            case 0:
                break;
            default:
                object_range = object_get_function_value_simple(object_index, object_falloff_range_input, NONE);
                break;
            }

            falloff *= object_falloff.evaluate_scalar(PIN(object_input, 0.0f, 1.0f), object_range);
        }
    }

    return falloff;
}

static void screen_effect_definition_accumulate(long definition_index, float falloff, float time, s_screen_effect_settings * settings, s_screen_effect_shader_sample_result * shader_result)
{
    s_area_screen_effect_definition const * definition = s_area_screen_effect_definition::get(definition_index);
    if (definition->hidden_flags.test(s_area_screen_effect_definition::_area_screen_effect_hidden_render_thread_bit))
    {
        for (long index = 0; index < definition->effects.count; index++)
        {
            s_single_screen_effect_definition const * effect = definition->get_effect(index);
            if (effect->hidden_flags.test(s_single_screen_effect_definition::_single_screen_effect_hidden_render_thread_bit))
            {
                settings->accumulate_settings(&effect->settings, global_zero_vector3d, falloff);
                shader_result->accumulate_settings(&effect->shader_settings, falloff, time, NONE);
                debug_screen_effect(definition_index, index, 0, falloff);
            }
        }
    }
}

static void debug_screen_effect(long definition_index, long effect_index, s_screen_effect_datum * datum, float falloff)
{
    if (definition_index != NONE)
    {
        s_area_screen_effect_definition const * definition = s_area_screen_effect_definition::get(definition_index);
        s_single_screen_effect_definition const * effect = definition->get_effect(effect_index);

        if (g_render_debug_screen_effects || definition->flags.test(s_area_screen_effect_definition::_area_screen_effect_debug_this_screen_effect_bit))
        {
            if (datum != 0)
            {
                argb_color color = falloff > 0.0f ? *global_real_argb_blue : *global_real_argb_red;
                render_debug_sphere(false, &datum->world_position, effect->radius, &color);
            }

            if (g_render_debug_screen_effects && falloff > 0.0f)
            {
                char line[256];
                csnzprintf(
                    line,
                    sizeof(line),
                    "%1.4f %s %d(%s)|n",
                    falloff,
                    tag_get_name(definition_index),
                    effect_index,
                    string_id_get_string_const(effect->name));
                csnzappendf(g_debug_screen_effect_buffer, sizeof(g_debug_screen_effect_buffer), line);
            }
        }
    }
}

void screen_effect_sample(
    e_output_user_index output_user_index,
    real_point3d const * sample_position,
    vector3d const * sample_forward,
    s_screen_effect_settings * result,
    s_screen_effect_shader_sample_result * shader_result)
{
    result->set_defaults();
    shader_result->set_defaults();

    if (!g_render_screen_effects)
    {
        return;
    }

    if (g_render_debug_screen_effects)
    {
        csnzprintf(g_debug_screen_effect_buffer, sizeof(g_debug_screen_effect_buffer), "|n|n|n|n|nalpha  area_screen_effect       index(name)|n");
    }

    scenario * current_scenario = global_scenario_get();
    if (current_scenario->global_screen_effect.index != NONE)
    {
        screen_effect_definition_accumulate(
            current_scenario->global_screen_effect.index,
            1.0f,
            g_render_time.four_hour_time,
            result,
            shader_result);
    }

    s_rain_parameters * rain_parameters = &c_player_view::g_current_view_rain_parameters;
    if (rain_parameters->screen_effect_index != NONE && rain_parameters->screen_effect_weight > 0.0f)
    {
        screen_effect_definition_accumulate(
            rain_parameters->screen_effect_index,
            real_min_with_1(rain_parameters->screen_effect_weight),
            g_render_time.four_hour_time,
            result,
            shader_result);
    }

    if (rain_parameters->screen_effect_index2 != NONE && rain_parameters->screen_effect_weight2 > 0.0f)
    {
        screen_effect_definition_accumulate(
            rain_parameters->screen_effect_index2,
            real_min_with_1(rain_parameters->screen_effect_weight2),
            g_render_time.four_hour_time,
            result,
            shader_result);
    }

    if (output_user_index != k_output_user_none)
    {
        long player_index = player_mapping_get_player_by_output_user(output_user_index);
        c_global_screen_effect_state global_screen_effect_state;
        director_get(output_user_index)->assemble_screen_effects(&global_screen_effect_state);
        real_point3d view_position;
        director_get(output_user_index)->get_position(&view_position);

        for (long state_index = 0; state_index < k_maximum_global_screen_effects; state_index++)
        {
            if (global_screen_effect_state.get_tag_index(state_index) != NONE)
            {
                s_area_screen_effect_definition const * definition = s_area_screen_effect_definition::get(global_screen_effect_state.get_tag_index(state_index));
                if (definition->hidden_flags.test(s_area_screen_effect_definition::_area_screen_effect_hidden_render_thread_bit))
                {
                    vector3d sample_to_point;
                    vector_from_points3d(sample_position, &view_position, &sample_to_point);
                    float distance = magnitude3d(&sample_to_point);
                    float angle = angle_between_vectors3d(&sample_to_point, sample_forward);
                    long attached_object_index = player_get_unit_index_even_if_dead(player_index);

                    for (long effect_index = 0; effect_index < definition->effects.count; effect_index++)
                    {
                        s_single_screen_effect_definition const * single_effect = definition->get_effect(effect_index);
                        float time = static_cast<float>(global_screen_effect_state.get_time_input(state_index));
                        if (single_effect->hidden_flags.test(s_single_screen_effect_definition::_single_screen_effect_hidden_render_thread_bit)
                            && single_effect->is_visible(time, attached_object_index, output_user_index))
                        {
                            float time_input = 0.0f;
                            float falloff = single_effect->evaluate_falloff(distance, angle, time, attached_object_index, &time_input);
                            if (falloff > 0.0f)
                            {
                                result->accumulate_settings(&single_effect->settings, &sample_to_point, falloff);
                                shader_result->accumulate_settings(&single_effect->shader_settings, falloff, time_input, attached_object_index);
                            }
                        }
                    }
                }
            }
        }
    }

    for (long screen_effect_index = data_next_index(screen_effect_data, NONE);
        screen_effect_index != NONE;
        screen_effect_index = data_next_index(screen_effect_data, screen_effect_index))
    {
        s_screen_effect_datum * screen_effect = s_screen_effect_datum::get(screen_effect_index);
        s_area_screen_effect_definition const * definition = s_area_screen_effect_definition::get(screen_effect->definition_index);
        if (definition->hidden_flags.test(s_area_screen_effect_definition::_area_screen_effect_hidden_render_thread_bit))
        {
            vector3d sample_to_point;
            vector_from_points3d(sample_position, &screen_effect->world_position, &sample_to_point);
            float distance = magnitude3d(&sample_to_point);
            float angle = angle_between_vectors3d(&sample_to_point, sample_forward);
            long attached_object_index = screen_effect->get_attached_object_index();

            for (long effect_index = 0; effect_index < definition->effects.count; effect_index++)
            {
                s_single_screen_effect_definition const * effect = definition->get_effect(effect_index);
                if (effect->hidden_flags.test(s_single_screen_effect_definition::_single_screen_effect_hidden_render_thread_bit)
                    && effect->is_visible(screen_effect->time_accumulator, attached_object_index, output_user_index))
                {
                    float time_input = 0.0f;
                    float falloff = effect->evaluate_falloff(distance, angle, screen_effect->time_accumulator, attached_object_index, &time_input);
                    debug_screen_effect(screen_effect->definition_index, effect_index, screen_effect, falloff);
                    if (falloff > 0.0f)
                    {
                        result->accumulate_settings(&effect->settings, &sample_to_point, falloff);
                        shader_result->accumulate_settings(&effect->shader_settings, falloff, time_input, attached_object_index);
                    }
                }
            }
        }
    }

    if (g_render_debug_screen_effects)
    {
        render_debug_string(g_debug_screen_effect_buffer);
    }
}

void screen_effect_sample_camera(
    e_output_user_index output_user_index,
    real_point3d const * sample_position,
    vector3d const * sample_forward,
    s_screen_effect_camera_settings * result)
{
    result->set_defaults();

    scenario * current_scenario = global_scenario_get();
    if (current_scenario->global_screen_effect.index != NONE)
    {
        s_area_screen_effect_definition const * definition = s_area_screen_effect_definition::get(current_scenario->global_screen_effect.index);
        if (definition->hidden_flags.test(s_area_screen_effect_definition::_area_screen_effect_hidden_update_thread_bit))
        {
            for (long effect_index = 0; effect_index < definition->effects.count; effect_index++)
            {
                s_single_screen_effect_definition const * single_effect = definition->get_effect(effect_index);
                if (single_effect->hidden_flags.test(s_single_screen_effect_definition::_single_screen_effect_hidden_update_thread_bit))
                {
                    result->accumulate_settings(&single_effect->camera_settings, global_zero_vector3d, 1.0f);
                }
            }
        }
    }

    if (output_user_index != k_output_user_none)
    {
        long player_index = player_mapping_get_player_by_output_user(output_user_index);
        c_global_screen_effect_state global_screen_effect_state;
        director_get(output_user_index)->assemble_screen_effects(&global_screen_effect_state);
        real_point3d view_position;
        director_get(output_user_index)->get_position(&view_position);

        for (long state_index = 0; state_index < k_maximum_global_screen_effects; state_index++)
        {
            if (global_screen_effect_state.get_tag_index(state_index) != NONE)
            {
                s_area_screen_effect_definition const * definition = s_area_screen_effect_definition::get(global_screen_effect_state.get_tag_index(state_index));
                vector3d sample_to_point;
                vector_from_points3d(sample_position, &view_position, &sample_to_point);
                float distance = magnitude3d(&sample_to_point);
                float angle = angle_between_vectors3d(&sample_to_point, sample_forward);
                long attached_object_index = player_get_unit_index_even_if_dead(player_index);

                if (definition->hidden_flags.test(s_area_screen_effect_definition::_area_screen_effect_hidden_update_thread_bit))
                {
                    for (long effect_index = 0; effect_index < definition->effects.count; effect_index++)
                    {
                        s_single_screen_effect_definition const * single_effect = definition->get_effect(effect_index);
                        float time = static_cast<float>(global_screen_effect_state.get_time_input(state_index));
                        if (single_effect->hidden_flags.test(s_single_screen_effect_definition::_single_screen_effect_hidden_update_thread_bit)
                            && single_effect->is_visible(time, attached_object_index, output_user_index))
                        {
                            float time_input = 0.0f;
                            float falloff = single_effect->evaluate_falloff(distance, angle, time, attached_object_index, &time_input);
                            if (falloff > 0.0f)
                            {
                                result->accumulate_settings(&single_effect->camera_settings, global_zero_vector3d, falloff);
                            }
                        }
                    }
                }
            }
        }
    }

    for (long screen_effect_index = data_next_index(screen_effect_data, NONE);
        screen_effect_index != NONE;
        screen_effect_index = data_next_index(screen_effect_data, screen_effect_index))
    {
        s_screen_effect_datum * screen_effect = s_screen_effect_datum::get(screen_effect_index);
        s_area_screen_effect_definition const * definition = s_area_screen_effect_definition::get(screen_effect->definition_index);
        if (definition->hidden_flags.test(s_area_screen_effect_definition::_area_screen_effect_hidden_update_thread_bit))
        {
            vector3d sample_to_point;
            vector_from_points3d(sample_position, &screen_effect->world_position, &sample_to_point);
            float distance = magnitude3d(&sample_to_point);
            float angle = angle_between_vectors3d(&sample_to_point, sample_forward);
            long attached_object_index = screen_effect->get_attached_object_index();

            for (long effect_index = 0; effect_index < definition->effects.count; effect_index++)
            {
                s_single_screen_effect_definition const * effect = definition->get_effect(effect_index);
                if (effect->hidden_flags.test(s_single_screen_effect_definition::_single_screen_effect_hidden_update_thread_bit)
                    && effect->is_visible(screen_effect->time_accumulator, attached_object_index, output_user_index))
                {
                    float time_input = 0.0f;
                    float falloff = effect->evaluate_falloff(distance, angle, screen_effect->time_accumulator, attached_object_index, &time_input);
                    if (falloff > 0.0f)
                    {
                        result->accumulate_settings(&effect->camera_settings, &sample_to_point, falloff);
                    }
                }
            }
        }
    }
}

float screen_effect_apply_field_of_view_scale(
    e_output_user_index output_user_index,
    real_point3d const * sample_position,
    vector3d const * sample_forward,
    float field_of_view)
{
    float scale;
    s_screen_effect_camera_settings camera_settings;
    screen_effect_sample_camera(output_user_index, sample_position, sample_forward, &camera_settings);

    float result = field_of_view;
    scale = camera_settings.fov_out - camera_settings.fov_in;
    if (fabs(scale) > k_real_epsilon)
    {
        result = atan(tan(result) * pow(2.0f, scale));
        result = PIN(result, k_horizontal_field_of_view_min, k_horizontal_field_of_view_max);
    }

    if (output_user_index >= 0 && output_user_index < k_number_of_output_users)
    {
        g_screen_effect_user_camera_shake[output_user_index] = camera_settings.screen_shake;
    }

    return result;
}

void screen_effect_get_camera_shake(e_output_user_index output_user_index, float * out_primary_shake, float * out_secondary_shake)
{
    if (output_user_index >= 0 && output_user_index < k_number_of_output_users)
    {
        *out_primary_shake = *out_secondary_shake = g_screen_effect_user_camera_shake[output_user_index];
    }
    else
    {
        *out_secondary_shake = 0.0f;
        *out_primary_shake = 0.0f;
    }
}

void screen_effect_set_hud_alpha_scale(float scale)
{
    g_screen_effect_hud_alpha_scale = scale;
}

float screen_effect_get_hud_alpha_scale(void)
{
    return g_screen_effect_hud_alpha_scale;
}

bool s_single_screen_effect_definition::on_new(void * element)
{
    s_single_screen_effect_definition * single_effect = static_cast<s_single_screen_effect_definition *>(element);

    single_effect->radius = 1.0f;

    c_function_definition_editor distance_editor(&single_effect->distance_falloff);
    distance_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    distance_editor.set_function_type(c_function_definition::_function_type_linear);
    distance_editor.calc_default_values();
    distance_editor.set_control_point_y(0, 0, 1.0f);
    distance_editor.set_control_point_y(0, 1, 0.0f);
    distance_editor.set_clamp_range_min(0.0f);
    distance_editor.set_clamp_range_max(1.0f);

    single_effect->time_delay = 0.0f;
    single_effect->lifetime = 1.0f;

    c_function_definition_editor time_editor(&single_effect->time_falloff);
    time_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    time_editor.set_function_type(c_function_definition::_function_type_linear);
    time_editor.calc_default_values();
    time_editor.set_control_point_y(0, 0, 1.0f);
    time_editor.set_control_point_y(0, 1, 0.0f);
    time_editor.set_clamp_range_min(0.0f);
    time_editor.set_clamp_range_max(1.0f);

    c_function_definition_editor angle_editor(&single_effect->angle_falloff);
    angle_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    angle_editor.set_function_type(c_function_definition::_function_type_linear);
    angle_editor.calc_default_values();
    angle_editor.set_control_point_y(0, 0, 1.0f);
    angle_editor.set_control_point_y(0, 1, 0.0f);
    angle_editor.set_clamp_range_min(0.0f);
    angle_editor.set_clamp_range_max(1.0f);

    c_function_definition_editor object_editor(&single_effect->object_falloff);
    object_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    object_editor.set_function_type(c_function_definition::_function_type_constant);
    object_editor.calc_default_values();
    object_editor.set_clamp_range_min(1.0f);
    object_editor.set_clamp_range_max(1.0f);

    single_effect->settings.set_defaults();
    single_effect->camera_settings.set_defaults();
    tag_reference_initialize(&single_effect->shader_settings.screen_shader);

    return true;
}

bool s_single_screen_effect_definition::postprocess(long tag_index, void * element, bool for_editor)
{
    if (!for_editor)
    {
        s_single_screen_effect_definition * effect = static_cast<s_single_screen_effect_definition *>(element);

        effect->radius = MAX(effect->radius, k_real_epsilon);
        effect->lifetime = MAX(effect->lifetime, 0.0f);
        effect->time_delay = MAX(effect->time_delay, 0.0f);

        effect->hidden_flags.set(
            _single_screen_effect_hidden_update_thread_bit,
            effect->camera_settings.fov_in >= 0.0f
                || effect->camera_settings.fov_out >= 0.0f
                || effect->camera_settings.screen_shake >= 0.0f);

        effect->hidden_flags.set(
            _single_screen_effect_hidden_render_thread_bit,
            effect->settings.horizontal_blur > 0.0f
                || effect->settings.vertical_blur > 0.0f
                || effect->settings.vision_mode > 0.0f
                || effect->settings.contrast_enhance > 0.0f
                || effect->settings.desaturation > 0.0f
                || effect->settings.exposure_boost > 0.0f
                || effect->settings.exposure_deboost > 0.0f
                || effect->settings.gamma_enhance > 0.0f
                || effect->settings.gamma_reduce > 0.0f
                || effect->settings.hue_left > 0.0f
                || effect->settings.hue_right > 0.0f
                || effect->settings.bright_noise > 0.0f
                || effect->settings.dark_noise > 0.0f
                || effect->settings.motion_suck != 0.0f
                || effect->settings.saturation > 0.0f
                || effect->settings.tron > 0.0f
                || effect->settings.color_filter.red < 1.0f
                || effect->settings.color_filter.green < 1.0f
                || effect->settings.color_filter.blue < 1.0f
                || effect->settings.color_floor.red > 0.0f
                || effect->settings.color_floor.green > 0.0f
                || effect->settings.color_floor.blue > 0.0f
                || effect->settings.hud_fade > 0.0f
                || reference_is_valid(&effect->shader_settings.screen_shader));
    }

    return true;
}

bool s_area_screen_effect_definition::postprocess(long tag_index, void * element, bool for_editor)
{
    if (!for_editor)
    {
        s_area_screen_effect_definition * effect = static_cast<s_area_screen_effect_definition *>(element);
        bool all_only_affects_attached_unit = true;
        float time = 0.0f;

        for (long index = 0; index < effect->effects.count; index++)
        {
            s_single_screen_effect_definition * single_effect = effect->get_effect_modifiable(index);

            if (single_effect->hidden_flags.test(s_single_screen_effect_definition::_single_screen_effect_hidden_update_thread_bit))
            {
                effect->hidden_flags.set(_area_screen_effect_hidden_update_thread_bit, true);
            }

            if (single_effect->hidden_flags.test(s_single_screen_effect_definition::_single_screen_effect_hidden_render_thread_bit))
            {
                effect->hidden_flags.set(_area_screen_effect_hidden_render_thread_bit, true);
            }

            all_only_affects_attached_unit &= single_effect->flags.test(s_single_screen_effect_definition::_single_screen_effect_only_affects_attached_object_bit);

            if (effect->flags.test(_area_screen_effect_play_sequentially_bit))
            {
                single_effect->time_delay = time;
                time += single_effect->lifetime;
            }
        }

        if (all_only_affects_attached_unit)
        {
            effect->flags.set(_area_screen_effect_force_delete_when_attached_to_dead_object_bit, true);
        }
    }

    return true;
}

bool s_area_screen_effect_definition::on_new(void * element)
{
    s_area_screen_effect_definition * effect = static_cast<s_area_screen_effect_definition *>(element);
    tag_block_resize(&effect->effects, 1);
    return true;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
