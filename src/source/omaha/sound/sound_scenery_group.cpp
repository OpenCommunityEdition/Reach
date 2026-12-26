/* ---------- headers */

#include "omaha\sound\sound_scenery_group.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\sound\sound_scenery.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const sound_scenery_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const sound_scenery_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim sound_scenery_struct_definition_vtable_shim(
    &sound_scenery_struct_definition_legacy_vtable,
    &sound_scenery_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_sound_scenery_vtable = { postprocess_sound_scenery_definition, NULL, NULL, NULL };
s_tag_group_stream_definition legacy_sound_scenery_stream_definition;
s_tag_group_sync_definition legacy_sound_scenery_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_sound_scenery_vtable_shim(
    &legacy_sound_scenery_vtable,
    &legacy_sound_scenery_stream_definition,
    &legacy_sound_scenery_xsync_declaration);

/* ---------- public code */

bool postprocess_sound_scenery_definition(long tag_index, bool for_editor)
{
    if (!for_editor)
    {
        s_sound_scenery_definition * definition = static_cast<s_sound_scenery_definition *>(tag_get(SOUND_SCENERY_DEFINITION_TAG, tag_index));
        definition->runtime_minimum_distance = k_real_max;
        definition->runtime_inner_cone_angle = k_half_circle;
        definition->runtime_outer_cone_angle = k_half_circle;
        definition->object.bounding_radius = 1.0f;

        for (long attachment_index = 0, attachment_count = definition->object.attachments.count; attachment_index < attachment_count; ++attachment_index)
        {
            s_global_object_attachment_block const * attachment = static_cast<s_global_object_attachment_block const *>(
                tag_block_get_element_with_size(&definition->object.attachments, attachment_index, sizeof(s_global_object_attachment_block)));
            if (attachment->type.group_tag == LOOPING_SOUND_DEFINITION_TAG && attachment->type.index != NONE)
            {
                looping_sound_definition const * looping_sound = static_cast<looping_sound_definition const *>(tag_get(LOOPING_SOUND_DEFINITION_TAG, attachment->type.index));
                definition->runtime_minimum_distance = CEILING(definition->runtime_minimum_distance, looping_sound->runtime_minimum_distance);
                definition->runtime_maximum_distance = MAX(definition->runtime_maximum_distance, looping_sound->runtime_maximum_distance);

                if (looping_sound->tracks.count)
                {
                    looping_sound_track const * track = static_cast<looping_sound_track const *>(
                        tag_block_get_element_with_size(&looping_sound->tracks, 0, sizeof(looping_sound_track)));
                    if (track->loop.index != NONE)
                    {
                        sound_definition const * sound = static_cast<sound_definition const *>(tag_get(SOUND_DEFINITION_TAG, track->loop.index));
                        if (!sound_definition_get_playback_parameters(sound)->flags.test(_sound_playback_non_directional_bit))
                        {
                            definition->runtime_inner_cone_angle = sound->playback.inner_cone_angle;
                            definition->runtime_outer_cone_angle = sound->playback.outer_cone_angle;
                        }
                    }
                }
            }
        }
        definition->runtime_minimum_distance = CEILING(definition->runtime_maximum_distance, definition->runtime_minimum_distance);
    }

    return true;
}
