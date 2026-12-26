/* ---------- headers */

#include "omaha\ai\ai_dialogue_importer.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\ai\ai_dialogue_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\dialogue_definitions.h"

/* ---------- external prototypes */

extern void reassign_tag_block_and_memory(s_tag_block * destination, s_tag_block * source);

/* ---------- public code */

void ai_fix_dialogue_tag(long dialogue_index)
{
    s_dialogue_definition * definition = static_cast<s_dialogue_definition *>(tag_get(DIALOGUE_DEFINITION_TAG, dialogue_index));
    long dialogue_globals_index = definition->global_dialogue_info.index;
    if (dialogue_globals_index != NONE)
    {
        ai_dialogue_definitions * ai_dialogue_globals = static_cast<ai_dialogue_definitions *>(tag_get(AI_DIALOGUE_GLOBALS_TAG, dialogue_globals_index));
        s_tag_block old_vocalizations;
        tag_block_initialize(&old_vocalizations, &sound_references_block);
        reassign_tag_block_and_memory(&old_vocalizations, &definition->vocalizations);
        tag_block_resize(&definition->vocalizations, ai_dialogue_globals->vocalizations.count);
        ai_fix_dialogue_vocalization(ai_dialogue_globals, definition, &old_vocalizations);

        for (long i = 0; i < old_vocalizations.count; i++)
        {
            s_vocalization_sound * entry = static_cast<s_vocalization_sound *>(
                tag_block_get_element_with_size(&old_vocalizations, i, sizeof(s_vocalization_sound)));
            for (long j = 0; j < entry->stimuli.count; j++)
            {
                s_vocalization_stimulus * mapping = static_cast<s_vocalization_stimulus *>(
                    tag_block_get_element_with_size(&entry->stimuli, j, sizeof(s_vocalization_stimulus)));
                if (mapping->sound.index != NONE)
                {
                    generate_event(_event_warning, "ai:dialogue: leaking combat dialog sound '%s'", mapping->sound.name);
                }
            }
        }

        tag_block_resize(&old_vocalizations, 0);
    }
    else
    {
        generate_event(_event_warning, "ai: No AI_DIALOGUE_GLOBALS tag loaded!");
    }
}

void ai_fix_dialogue_vocalization(ai_dialogue_definitions * globals, s_dialogue_definition * dialogue, s_tag_block * old_vocalizations)
{
    for (short i = 0; i < globals->vocalizations.count; i++)
    {
        vocalization_definition * vocalization = static_cast<vocalization_definition *>(
            tag_block_get_element_with_size(&globals->vocalizations, i, sizeof(vocalization_definition)));
        s_vocalization_sound * definition = static_cast<s_vocalization_sound *>(
            tag_block_get_element_with_size(&dialogue->vocalizations, i, sizeof(s_vocalization_sound)));
        bool found = false;
        definition->vocalization = vocalization->name;

        for (short j = 0; j < old_vocalizations->count; j++)
        {
            s_vocalization_sound * old_entry = static_cast<s_vocalization_sound *>(
                tag_block_get_element_with_size(old_vocalizations, j, sizeof(s_vocalization_sound)));
            if (old_entry->vocalization == definition->vocalization)
            {
                reassign_tag_block_and_memory(&definition->stimuli, &old_entry->stimuli);
                tag_block_delete_element(old_vocalizations, j);
                found = true;
                break;
            }
        }
    }
}
