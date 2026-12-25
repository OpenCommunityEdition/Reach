#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cutscene\\recorded_animation_definitions.cpp"

/* ---------- headers */

#include "omaha\cutscene\recorded_animation_definitions.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cutscene\recorded_animation_playback.h"
#include "omaha\cutscene\recorded_animation_playback_v1.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable recorded_animation_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition recorded_animation_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim recorded_animation_block_struct_definition_vtable_shim(&recorded_animation_block_struct_definition_legacy_vtable, &recorded_animation_block_struct_definition_manual_fixup);

/* ---------- public code */

void byte_swap_recording(void * element, void * data, long size, bool to_disk)
{
    recorded_animation_definition * recording = static_cast<recorded_animation_definition *>(element);
    switch (recording->version)
    {
    case 1:
    case 2:
    case 3:
        byte_swap_recording_stream_v1(data, size, recording->unit_control_data_version);
        break;
    case 4:
        byte_swap_recording_stream(data, size, recording->unit_control_data_version);
        break;
    }
}

short scenario_get_animation_by_name(scenario const * scenario, char const * animation_name)
{
    short index = NONE;
    for (short animation_index = 0; animation_index < scenario->recorded_animations.count; animation_index++)
    {
        recorded_animation_definition const * animation = static_cast<recorded_animation_definition const *>(tag_block_get_element_with_size(&scenario->recorded_animations, animation_index, sizeof(recorded_animation_definition)));
        if (csstricmp(animation->name, animation_name) == 0)
        {
            index = animation_index;
            break;
        }
    }
    return index;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_block_definition recorded_animation_block; // "?recorded_animation_block@@3Us_tag_block_definition@@A"
// struct s_tag_struct_definition recorded_animation_block_struct_definition; // "?recorded_animation_block_struct_definition@@3Us_tag_struct_definition@@A"
