/* ---------- headers */

#include "omaha\units\dialogue_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_field_locator.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\dialogue_definitions.cpp"

/* ---------- prototypes */

extern long const g_involuntary_vocalization_names[44];
extern void ai_fix_dialogue_tag(long tag_index);

bool sound_references_block_postprocess(long tag_index, void * address, bool new_tag);
bool vocalization_sound_reference_convert_v1_to_v2(unsigned long struct_tag, s_tag_field const * old_fields,
    long old_count, long old_element_size, void * old_elements, s_tag_field const * new_fields,
    long new_count, long new_element_size, void * new_elements);

bool dialogue_convert_v1_to_v2(unsigned long struct_tag, s_tag_field const * old_fields,
    long old_count, long old_element_size, void * old_elements, s_tag_field const * new_fields,
    long new_count, long new_element_size, void * new_elements);

/* ---------- globals */

bool prune_global_dialog_sounds;
s_tag_reference_definition global_dialogue_reference = { 0, 'adlg', NULL };
static s_tag_reference_definition vocalization_sound_reference =
{
    1UL << _tag_reference_definition_resolved_by_game_bit, 'snd!', NULL
};

static char const * sound_reference_flag_names_v1[] = { "new vocalization" };
static s_string_list_definition sound_reference_flags_v1 =
{
    "sound_reference_flags_v1", 1, sound_reference_flag_names_v1, NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 39 }
};

static s_tag_field g_vocalization_sound_references_fields_v1[] =
{
    { _field_word_flags, "flags", &sound_reference_flags_v1 },
    { _field_pad, "DARFA", reinterpret_cast<void const *>(2) },
    { _field_pad, "JNBMIW", reinterpret_cast<void const *>(20) },
    { _field_string_id, "vocalization^" },
    { _field_tag_reference, "sound", &vocalization_sound_reference },
    { _field_terminator }
};

static char const * vocalization_stimulus_flag_names[] =
{
    "additive#this stimulus should add to the default vocalization instead of replacing it",
    "don't suppress#this stimulus cannot be suppressed"
};

static s_string_list_definition vocalization_stimulus_flags =
{
    "vocalization_stimulus_flags", 2, vocalization_stimulus_flag_names, NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 64 }
};

static s_tag_struct_legacy_vtable vocalization_stimuli_block_definition_vtable;
static s_tag_struct_manual_fixup_definition vocalization_stimuli_block_definition_fixup;
static c_legacy_tag_struct_vtable_shim vocalization_stimuli_block_definition_struct_definition_vtable_shim(
    &vocalization_stimuli_block_definition_vtable, &vocalization_stimuli_block_definition_fixup);

static s_tag_field vocalization_stimuli_fields[] =
{
    { _field_word_flags, "flags", &vocalization_stimulus_flags },
    { _field_pad, "AN", reinterpret_cast<void const *>(2) },
    { _field_string_id, "stimulus^" },
    { _field_tag_reference, "sound", &vocalization_sound_reference },
    { _field_terminator }
};

static s_tag_struct_definition vocalization_stimuli_block_definition_struct_definition =
{
    "vocalization_stimuli_block_definition", "vocalization_stimuli_block_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 75,
    { { 0x8EA8B87C, 0xE73C4EE8, 0x8C95D4FE, 0xB6EF9EC6 } },
    vocalization_stimuli_fields, sizeof(s_vocalization_stimulus), "sizeof(s_vocalization_stimulus)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &vocalization_stimuli_block_definition_struct_definition_vtable_shim
};

static s_tag_block_definition vocalization_stimuli_block_definition =
{
    "vocalization_stimuli_block_definition", "vocalization_stimuli_block_definition",
    6, "6", &vocalization_stimuli_block_definition_struct_definition
};

static s_tag_field g_vocalization_sound_references_fields_v2[] =
{
    { _field_string_id, "vocalization^" },
    { _field_block, "stimuli", &vocalization_stimuli_block_definition, reinterpret_cast<void const *>('grid') },
    { _field_terminator }
};

static s_tag_struct_definition vocalization_sound_references_field_set[] =
{
    declare_legacy_field_set(g_vocalization_sound_references_fields_v1, "g_vocalization_sound_references_fields_v1", sizeof(s_vocalization_sound_v1), 0, -1, vocalization_sound_reference_convert_v1_to_v2),
    declare_legacy_field_set(g_vocalization_sound_references_fields_v2, "g_vocalization_sound_references_fields_v2", sizeof(s_vocalization_sound), 0, -1, NULL)
};

static s_tag_struct_legacy_vtable sound_references_block_vtable = { NULL, sound_references_block_postprocess };
static s_tag_struct_manual_fixup_definition sound_references_block_fixup;
static c_legacy_tag_struct_vtable_shim sound_references_block_struct_definition_vtable_shim(
    &sound_references_block_vtable, &sound_references_block_fixup);

static long const k_sound_reference_field_set_count = sizeof(vocalization_sound_references_field_set) / sizeof(vocalization_sound_references_field_set[0]);
static long const k_sound_reference_version = k_sound_reference_field_set_count - 1;

s_tag_struct_definition sound_references_block_struct_definition =
{
    "sound_references_block", "sound_references_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 129,
    { { 0x6751BC80, 0xAF514348, 0x886AF0F0, 0x68DB8F16 } },
    vocalization_sound_references_field_set[k_sound_reference_version].fields,
    vocalization_sound_references_field_set[k_sound_reference_version].struct_size,
    vocalization_sound_references_field_set[k_sound_reference_version].size_string,
    vocalization_sound_references_field_set[k_sound_reference_version].alignment_bits,
    -1, -1, NULL, k_sound_reference_version, vocalization_sound_references_field_set, k_sound_reference_field_set_count,
    k_sound_reference_version > 0 ? &vocalization_sound_references_field_set[k_sound_reference_version - 1] : NULL,
    false, &sound_references_block_struct_definition_vtable_shim
};

s_tag_block_definition sound_references_block =
{
    "sound_references_block", "sound_references_block", 500, "500", &sound_references_block_struct_definition
};

static char const * dialogue_flag_names[] = { "female" };
static s_string_list_definition dialogue_flags =
{
    "dialogue_flags", 1, dialogue_flag_names, NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 199 }
};

static s_tag_field g_dialogue_definition_fields_v1[] =
{
    { _field_tag_reference, "global dialogue info", &global_dialogue_reference },
    { static_cast<e_tag_field>(13), "flags", &dialogue_flags },
    { _field_pad, "OQQDQXISE", reinterpret_cast<void const *>(20) },
    { _field_block, "vocalizations", &sound_references_block },
    { _field_string_id, "mission dialogue designator#3-letter mission dialogue designator name" },
    { _field_terminator }
};

static s_tag_field g_dialogue_definition_fields_v2[] =
{
    { _field_tag_reference, "global dialogue info", &global_dialogue_reference },
    { static_cast<e_tag_field>(13), "flags", &dialogue_flags },
    { _field_block, "vocalizations", &sound_references_block },
    { _field_string_id, "mission dialogue designator#3-letter mission dialogue designator name" },
    { _field_terminator }
};

static s_tag_struct_definition dialogue_definition_field_set[] =
{
    declare_legacy_field_set(g_dialogue_definition_fields_v1, "g_dialogue_definition_fields_v1", sizeof(s_dialogue_definition_v1), 0, -1, dialogue_convert_v1_to_v2),
    declare_legacy_field_set(g_dialogue_definition_fields_v2, "g_dialogue_definition_fields_v2", sizeof(s_dialogue_definition), 0, -1, NULL)
};

c_tag_group_vtable<c_dialogue_definition_tag_vtable> dialogue_vtable;
c_tag_struct_vtable<c_dialogue_definition_tag_vtable> dialogue_block_struct_struct_vtable;

static s_tag_field dialogue_block_fields[] =
{
    { _field_tag_reference, "global dialogue info", &global_dialogue_reference },
    { static_cast<e_tag_field>(13), "flags", &dialogue_flags },
    { _field_block, "vocalizations", &sound_references_block },
    { _field_string_id, "mission dialogue designator#3-letter mission dialogue designator name" },
    { _field_terminator }
};

static s_tag_struct_definition dialogue_block_struct =
{
    "dialogue_block_struct", "dialogue_block_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 316,
    { { 0xAA0A2CFC, 0xE8A4480C, 0xAFF53536, 0x20BCFEF8 } },
    dialogue_block_fields, sizeof(s_dialogue_definition), "sizeof(s_dialogue_definition)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &dialogue_block_struct_struct_vtable
};

static s_tag_block_definition dialogue_block =
{
    "dialogue_block", "dialogue_block", 1, "1", &dialogue_block_struct
};

s_tag_group dialogue_group = { "dialogue", 0x102, 'udlg', -1, 1, false, &dialogue_vtable, &dialogue_block };

/* ---------- public code */

bool sound_references_block_postprocess(long tag_index, void * address, bool new_tag)
{
    s_vocalization_sound * sound = static_cast<s_vocalization_sound *>(address);
    if (!new_tag)
    {
        bool prune = prune_global_dialog_sounds;
        unsigned short scenario_flags;
        e_scenario_type scenario_type = global_scenario_try_and_get_type(&scenario_flags);
        switch (scenario_type)
        {
        case _scenario_type_main_menu:
            prune = true;
            break;

        case _scenario_type_multiplayer:
        case _scenario_type_multiplayer_shared:
            {
                bool voluntary = true;
                for (long index = 0; index < 44; ++index)
                {
                    if (sound->vocalization == g_involuntary_vocalization_names[index])
                    {
                        voluntary = false;
                        break;
                    }
                }
                if (voluntary)
                    prune = true;
                break;
            }

        case _scenario_type_solo:
            if (scenario_flags & (1 << _scenario_dont_use_campaign_sharing_bit))
                prune = true;
            break;
        }

        if (prune)
            tag_block_delete_all_elements(&sound->stimuli);
    }
    return true;
}

bool vocalization_sound_reference_convert_v1_to_v2(unsigned long struct_tag, s_tag_field const * old_fields,
    long old_count, long old_element_size, void * old_elements, s_tag_field const * new_fields,
    long new_count, long new_element_size, void * new_elements)
{
    assert_tag_debug_untracked_jul_11_2011(102, old_element_size==sizeof(s_vocalization_sound_v1));
    assert_tag_debug_untracked_jul_11_2011(103, new_element_size==sizeof(s_vocalization_sound));
    assert_tag_debug_untracked_jul_11_2011(104, old_count==1);
    assert_tag_debug_untracked_jul_11_2011(105, new_count==1);

    s_vocalization_sound_v1 const * old_sound = static_cast<s_vocalization_sound_v1 const *>(old_elements);
    s_vocalization_sound * new_sound = static_cast<s_vocalization_sound *>(new_elements);
    new_sound->vocalization = old_sound->vocalization;
    long added_element_index = tag_block_add_element(&new_sound->stimuli);
    assert_tag_debug_untracked_jul_11_2011(115, added_element_index == 0);

    s_vocalization_stimulus * stimulus = static_cast<s_vocalization_stimulus *>(
        tag_block_get_element_with_size(&new_sound->stimuli, added_element_index, sizeof(s_vocalization_stimulus)));
    stimulus->sound = old_sound->sound;
    return true;
}

bool dialogue_convert_v1_to_v2(unsigned long struct_tag, s_tag_field const * old_fields,
    long old_count, long old_element_size, void * old_elements, s_tag_field const * new_fields,
    long new_count, long new_element_size, void * new_elements)
{
    assert_tag_debug_untracked_jul_11_2011(257, old_element_size==sizeof(s_dialogue_definition_v1));
    assert_tag_debug_untracked_jul_11_2011(258, new_element_size==sizeof(s_dialogue_definition));
    assert_tag_debug_untracked_jul_11_2011(259, old_count==1);
    assert_tag_debug_untracked_jul_11_2011(260, new_count==1);

    s_dialogue_definition_v1 const * old_definition = static_cast<s_dialogue_definition_v1 const *>(old_elements);
    s_dialogue_definition * new_definition = static_cast<s_dialogue_definition *>(new_elements);

    new_definition->global_dialogue_info = old_definition->global_dialogue_info;
    new_definition->flags = old_definition->flags;
    new_definition->vocalizations = old_definition->vocalizations;
    new_definition->mission_dialogue_designator = old_definition->mission_dialogue_designator;
    return true;
}

bool dialogue_postprocess(long tag_index, bool new_tag)
{
    ai_fix_dialogue_tag(tag_index);
    return true;
}

bool c_dialogue_definition_tag_vtable::postprocess_tag(long tag_index, bool new_tag)
{
    return dialogue_postprocess(tag_index, new_tag);
}

unsigned long c_dialogue_definition_tag_vtable::get_xsync_version_flags(unsigned long version)
{
    return prune_global_dialog_sounds ? 5 : 1;
}

bool c_dialogue_definition_tag_vtable::on_new_proc(void * address)
{
    s_dialogue_definition * definition = static_cast<s_dialogue_definition *>(address);
    tag_reference_set(&definition->global_dialogue_info, 'adlg', "ai\\ai_dialogue_globals");
    return true;
}
