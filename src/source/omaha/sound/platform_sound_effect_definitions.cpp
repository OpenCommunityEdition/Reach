#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\platform_sound_effect_definitions.cpp"

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\real_decibel.h"
#include "omaha\sound\sound_effect_definition.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_platform_sound_playback_component_flag_bits
{
    _platform_sound_playback_component_dont_play_at_start_bit = 0,
    _platform_sound_playback_component_play_on_stop_bit,
    _platform_sound_playback_component_play_alternate_bit,
    _platform_sound_playback_component_sync_with_origin_looping_sound_bit,
    k_number_of_platform_sound_playback_component_flags
};

/* ---------- definitions */

struct s_platform_sound_playback_component_definition_v0
{
    s_tag_reference sound;
    real_decibel gain;
    unsigned long flags;
};

struct s_platform_sound_playback_component_definition
{
    s_tag_reference sound;
    real_decibel gain;
    c_flags_no_init<e_platform_sound_playback_component_flag_bits, unsigned long, k_number_of_platform_sound_playback_component_flags> flags;
};

struct s_platform_sound_playback_definition_v0
{
    s_tag_block sound_effects;
};

struct s_platform_sound_playback_definition
{
    unsigned long flags;
    s_tag_reference radio_effect;
    s_tag_block lowpass_effect;
    s_tag_block sound_components;
};

class c_platform_sound_playback_vtable
{
public:
    static s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(
        c_basic_buffer<void> & source_struct,
        s_tag_struct_definition const * source_struct_definition,
        c_basic_buffer<void> & dest_struct,
        s_tag_struct_definition const * dest_struct_definition,
        c_tag_allocator * allocator,
        bool source_from_disk);
};

/* ---------- prototypes */

/* ---------- globals */

extern s_tag_struct_definition platform_sound_playback_struct_v0;

c_tag_struct_vtable<c_null_tag_vtable> platform_sound_playback_component_block_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> platform_sound_playback_lowpass_block_struct_struct_vtable;
static s_tag_struct_legacy_vtable sound_effect_playback_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sound_effect_playback_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sound_effect_playback_block_struct_definition_vtable_shim(
    &sound_effect_playback_block_struct_definition_legacy_vtable,
    &sound_effect_playback_block_struct_definition_manual_fixup);
c_tag_struct_vtable<c_null_tag_vtable> platform_sound_playback_struct_v0_struct_vtable;
c_tag_struct_vtable<c_platform_sound_playback_vtable> platform_sound_playback_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> platform_sound_playback_block_struct_struct_vtable;
c_tag_group_vtable<c_null_tag_vtable> sound_effect_collection_vtable;
c_tag_struct_vtable<c_null_tag_vtable> sound_effect_collection_block_struct_struct_vtable;

/* ---------- public code */

s_tag_struct_definition * c_platform_sound_playback_vtable::get_fixup_source_definition_proc(void)
{
    return &platform_sound_playback_struct_v0;
}

bool c_platform_sound_playback_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source_struct,
    s_tag_struct_definition const * source_struct_definition,
    c_basic_buffer<void> & dest_struct,
    s_tag_struct_definition const * dest_struct_definition,
    c_tag_allocator * allocator,
    bool source_from_disk)
{
    s_platform_sound_playback_definition * new_definition;
    {
        s_platform_sound_playback_definition_v0 const * old_definition = source_struct.checked_cast();
        new_definition = dest_struct.checked_cast();
        if (old_definition->sound_effects.count > 0)
        {
            s_sound_effect_definition const * old_effect = static_cast<s_sound_effect_definition const *>(
                tag_block_get_element_with_size(&old_definition->sound_effects, 0, sizeof(s_sound_effect_definition)));
            for (long component_index = 0; component_index < old_effect->components.count; ++component_index)
            {
                s_platform_sound_playback_component_definition_v0 const * old_component = static_cast<s_platform_sound_playback_component_definition_v0 const *>(
                    tag_block_get_element_with_size(&old_effect->components, component_index, sizeof(s_platform_sound_playback_component_definition_v0)));
                long new_index = tag_block_add_element(&new_definition->sound_components);
#line 106
                assert_tag_debug_untracked_jul_11_2011(106, new_index==component_index);
                s_platform_sound_playback_component_definition * new_component = static_cast<s_platform_sound_playback_component_definition *>(
                    tag_block_get_element_with_size(&new_definition->sound_components, component_index, sizeof(s_platform_sound_playback_component_definition)));
                new_component->flags.set_unsafe(old_component->flags);
                new_component->gain = old_component->gain;
                new_component->sound = old_component->sound;
            }
        }
    }
    return true;
}
