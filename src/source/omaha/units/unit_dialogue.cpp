/* ---------- headers */

#include "omaha\units\unit_dialogue.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\actor_stimulus.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\ai.h"
#include "omaha\ai\ai_debug.h"
#include "omaha\ai\ai_dialogue.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\ai\ai_globals.h"
#include "omaha\ai\ai_information.h"
#include "omaha\animations\animation_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\data_mining\data_mine_usability.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\game_time.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\model_definitions.h"
#include "omaha\objects\damage_effect_definitions.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\game_sound_deterministic.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\dialogue_definitions.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\unit_dialogue.cpp"

/* ---------- external prototypes */

extern char * csnzprintf(char * buffer, unsigned int buffer_size, char const * format, ...);
extern void interpolate_scalar(float * value, float target, float rate);

/* ---------- constants */

enum
{
    _object_mask_unit = 0x1003,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long unit_get_dialogue_variant(long unit_index)
{
    long result = 0;
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    if (unit_speech->dialogue_index != NONE)
    {
        s_dialogue_definition * dialogue_definition = static_cast<s_dialogue_definition *>(tag_get(DIALOGUE_DEFINITION_TAG, unit_speech->dialogue_index));
        result = dialogue_definition->mission_dialogue_designator;
    }
    return result;
}

long unit_get_dialogue(long unit_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    return unit_speech->dialogue_index;
}

bool unit_can_vocalize(long unit_index, short vocalization_index, long * out_sound_definition_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    ai_dialogue_definitions * dialogue_globals = ai_dialogue_globals_get();
    long sound_definition_index = NONE;
    bool result = false;
    bool has_stimulus;
    bool suppress_speech = unit->unit.actor_index != NONE && !ai_globals_actor_dialogue_enabled(unit->unit.actor_index);
    has_stimulus = false;

    if (unit->unit.actor_index != NONE)
    {
        for (long stimulus_index = 0; stimulus_index < dialogue_globals->stimuli.count; stimulus_index++)
        {
            c_stimulus_type stimulus;
            stimulus = *static_cast<long *>(tag_block_get_element_with_size(&dialogue_globals->stimuli, stimulus_index, 4));
            if (actor_stimulus_test(unit->unit.actor_index, stimulus))
            {
                has_stimulus = true;
                break;
            }
        }
    }

    if (!suppress_speech && unit_speech->dialogue_index != NONE)
    {
        s_dialogue_definition * dialogue_definition = static_cast<s_dialogue_definition *>(tag_get(DIALOGUE_DEFINITION_TAG, unit_speech->dialogue_index));
        if (vocalization_index >= 0 && vocalization_index < dialogue_definition->vocalizations.count)
        {
            s_dialogue_vocalization_entry * vocalization_entry = static_cast<s_dialogue_vocalization_entry *>(tag_block_get_element_with_size(&dialogue_definition->vocalizations, vocalization_index, 16));
            long default_mapping_index = NONE;
            long matched_mapping_index = NONE;

            for (long mapping_index = 0; mapping_index < vocalization_entry->mappings.count; mapping_index++)
            {
                s_dialogue_vocalization_mapping * mapping = static_cast<s_dialogue_vocalization_mapping *>(tag_block_get_element_with_size(&vocalization_entry->mappings, mapping_index, 24));
                if (mapping->stimulus == 0 && default_mapping_index == NONE && (!has_stimulus || mapping->flags.test(_dialog_definition_stimulus_flag_1)))
                {
                    default_mapping_index = mapping_index;
                }
                else if (mapping->stimulus != 0 && matched_mapping_index == NONE)
                {
                    c_stimulus_type mapping_stimulus;
                    mapping_stimulus = mapping->stimulus;
                    if (unit->unit.actor_index != NONE && actor_stimulus_test(unit->unit.actor_index, mapping_stimulus))
                    {
                        matched_mapping_index = mapping_index;
                    }
                }

                if (matched_mapping_index != NONE && default_mapping_index != NONE)
                {
                    break;
                }
            }

            if (matched_mapping_index != NONE)
            {
                s_dialogue_vocalization_mapping * mapping = static_cast<s_dialogue_vocalization_mapping *>(tag_block_get_element_with_size(&vocalization_entry->mappings, matched_mapping_index, 24));
                sound_definition_index = mapping->sound.index;
                if (sound_definition_index != NONE)
                {
                    result = !game_sound_deterministic_sound_delayed(sound_definition_index);
                }
            }
            else if (default_mapping_index != NONE)
            {
                s_dialogue_vocalization_mapping * mapping = static_cast<s_dialogue_vocalization_mapping *>(tag_block_get_element_with_size(&vocalization_entry->mappings, default_mapping_index, 24));
                sound_definition_index = mapping->sound.index;
                if (sound_definition_index != NONE)
                {
                    result = !game_sound_deterministic_sound_delayed(sound_definition_index);
                }
            }
        }
    }

    if (*out_sound_definition_index != 0)
    {
        *out_sound_definition_index = sound_definition_index;
    }

    if (!suppress_speech && !result && ai_debug.ai_dialogue_test_mode)
    {
        ai_dialogue_definitions * globals = ai_dialogue_globals_get();
        s_vocalization_definition * vocalization = static_cast<s_vocalization_definition *>(tag_block_get_element_with_size(&globals->vocalizations, vocalization_index, 100));
        if (vocalization->m_unknown_54 != 0)
        {
            result = true;
        }
    }

    return result;
}

bool unit_test_speech(long unit_index, short priority, short vocalization_index, long * sound_definition_index_reference)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    long sound_definition_index = NONE;
    bool result = false;
    bool disabled = unit->unit.actor_index != NONE && !ai_globals_actor_dialogue_enabled(unit->unit.actor_index);
    bool driver_muted = false;
    if (unit->unit.parent_seat_unit_index != NONE)
    {
        long parent_object_index = unit->object.parent_object_index;
        short parent_seat_index = unit->unit.parent_seat_index;
        if (parent_object_index != NONE && object_get_type(parent_object_index) == _object_type_vehicle && unit_seat_is_driver(parent_object_index, parent_seat_index))
        {
            if (((1 << vehicle_get_type(ai_get_root_vehicle(parent_object_index))) & 0x2924) != 0)
            {
                driver_muted = true;
            }
        }
    }

    if (!disabled && !driver_muted)
    {
        if (sound_definition_index_reference != NULL)
        {
            sound_definition_index = *sound_definition_index_reference;
        }
        if (sound_definition_index == NONE && vocalization_index != NONE)
        {
            unit_can_vocalize(unit_index, vocalization_index, &sound_definition_index);
        }
        if (sound_definition_index != NONE || (ai_debug.ai_dialogue_test_mode || vocalization_index == NONE))
        {
            if (!unit->object.damage_flags.test(_object_dead_bit) || priority == _dialogue_priority_death)
            {
                short current_priority = unit_speech->current.priority;
                if (current_priority == _dialogue_priority_none)
                {
                    result = true;
                }
                else
                {
                    switch (priority)
                    {
                    case _dialogue_priority_involuntary:
                        if (current_priority >= _dialogue_priority_act && !unit_speech->notified_ai)
                        {
                            result = false;
                        }
                        else
                        {
                            result = priority > current_priority;
                        }
                        break;
                    case _dialogue_priority_scream:
                    case _dialogue_priority_scripted:
                        result = priority >= current_priority;
                        break;
                    default:
                        if (priority < _dialogue_priority_react && current_priority < _dialogue_priority_react)
                        {
                            result = false;
                        }
                        else
                        {
                            result = priority > current_priority;
                        }
                        break;
                    }
                }
            }
        }
    }

    if (sound_definition_index_reference != NULL)
    {
        *sound_definition_index_reference = sound_definition_index;
    }

    return result;
}

short unit_dialogue_get_speech_duration(short priority, long sound_definition_index, s_game_sound_deterministic_permutation const * deterministic_permutation)
{
    short result;
#line 320
    assert_tag_debug_untracked_jul_11_2011(320, deterministic_permutation);
    if (sound_definition_index != NONE)
    {
#line 325
        assert_tag_debug_untracked_jul_11_2011(325, game_sound_deterministic_permutation_valid(sound_definition_index,deterministic_permutation));
        result = static_cast<short>(game_seconds_to_ticks_round(game_sound_deterministic_get_permutation_playing_time(sound_definition_index, deterministic_permutation)));
    }
    else if (priority == _dialogue_priority_involuntary)
    {
        result = static_cast<short>(game_seconds_to_ticks_round(0.5f));
    }
    else
    {
        result = static_cast<short>(game_seconds_to_ticks_round(1.5f));
    }
    return result;
}

void unit_speak(long unit_index, unit_speech_item const * speech_item)
{
    static long s_profile_definition_index = profiler_add_new_definition("unit_speak", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 344);
    c_profile_instance profile_scope(s_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_scope.begin();
    }

    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
#line 349
    assert_tag_debug_untracked_jul_11_2011(349, speech_item);

    if (!unit->object.damage_flags.test(_object_dead_bit) || speech_item->priority == _dialogue_priority_death)
    {
        if (unit_speech->current.priority > _dialogue_priority_none)
        {
            unit_dialogue_interrupt(unit_index);
        }
        if (unit_speech->impulse_sound_index != NONE)
        {
        }
        unit_speech->current = *speech_item;
        unit_speech->played = false;
        unit_speech->notified_ai = false;
        unit_speech->finished = false;
        unit_speech->impulse_sound_index = NONE;
        unit_speech->post_delay_timer = unit_speech->current.pause_time;
        unit_speech->ai_delay_timer = unit_speech->current.ai_notification_delay;
        if (unit_speech->current.sound_definition_index != NONE && !unit_speech->current.permutation_valid)
        {
            bool const allow_skip = true;
            unit_speech->current.permutation_valid = unit_dialog_pick_deterministic_sound_permutation(
                unit_index,
                unit_speech->current.vocalization_index,
                allow_skip,
                unit_speech->current.sound_definition_index,
                &unit_speech->current.sound_definition_index,
                &unit_speech->current.deterministic_permutation,
                NULL);
        }
        if (unit_speech->current.permutation_valid)
        {
            unit_speech->sound_timer = unit_dialogue_get_speech_duration(
                speech_item->priority,
                unit_speech->current.sound_definition_index,
                &speech_item->deterministic_permutation);
        }
        else
        {
            unit_speech->sound_timer = 0;
            unit_speech->current.sound_definition_index = NONE;
        }
        if (unit_speech->current.sound_definition_index != NONE && !ai_global_state->dialogue_enabled)
        {
            unit_speech->current.sound_definition_index = NONE;
        }
    }

    profile_scope.end();
}

void unit_notify_impulse_sound(long unit_index, long sound_definition_index, s_game_sound_deterministic_permutation const * deterministic_permutation, long impulse_sound_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
#line 426
    assert_tag_debug_untracked_jul_11_2011(426, game_sound_deterministic_permutation_valid(sound_definition_index, deterministic_permutation));

    long lookup_definition_index = sound_definition_index;
    unit_test_speech(unit_index, _dialogue_priority_scripted, NONE, &lookup_definition_index);

    {
        unit_speech_item speech;
        memset(&speech, 0, sizeof(speech));
        speech.priority = _dialogue_priority_scripted;
        speech.vocalization_index = NONE;
        speech.sound_definition_index = sound_definition_index;
        speech.deterministic_permutation = *deterministic_permutation;
        speech.permutation_valid = true;
        speech.pause_time = static_cast<short>(game_seconds_to_ticks_round(0.8f));
        speech.vocalization_record_index = NONE;
        ai_information_packet_new(&speech.ai);

        unit_speak(unit_index, &speech);
    }
    if (unit_speech->current.sound_definition_index == sound_definition_index)
    {
        unit_speech->impulse_sound_index = impulse_sound_index;
        unit_speech->played = true;
        ai_dialogue_started(unit_index, &unit_speech->current);
    }
}

unit_speech_item::unit_speech_item(void)
{
    memset(this, 0, sizeof(*this));
}

s_game_sound_deterministic_permutation::s_game_sound_deterministic_permutation(void)
{
}

bool unit_is_speaking(long unit_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    return unit_speech->current.priority > _dialogue_priority_none;
}

long unit_get_current_dialogue_effect_id(long unit_index)
{
    long dialogue_effect_label = 0;
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    bool actor_effect_disabled = false;
    if (unit->unit.actor_index != NONE && !ai_globals_actor_dialogue_effect_enabled(unit->unit.actor_index))
    {
        actor_effect_disabled = true;
    }
    bool vocalization_disabled = false;
    if (unit_speech->current.vocalization_index != NONE)
    {
        ai_dialogue_definitions * dialogue_globals = ai_dialogue_globals_get();
        s_vocalization_definition * vocalization = static_cast<s_vocalization_definition *>(tag_block_get_element_with_size(&dialogue_globals->vocalizations, unit_speech->current.vocalization_index, 100));
        vocalization_disabled = (vocalization->flags & 8) != 0;
    }
    if (!actor_effect_disabled && !vocalization_disabled)
    {
        if (unit_speech->current.dialogue_effect_id != -1 && unit_speech->current.dialogue_effect_id != 0)
        {
            dialogue_effect_label = unit_speech->current.dialogue_effect_id;
        }
        else
        {
            dialogue_effect_label = unit_speech->dialogue_effect_id;
        }
    }
    return dialogue_effect_label;
}

bool unit_make_damage_dialogue(long unit_index, long damage_effect_definition_index, bool died, bool died_instantly, float body_damage, float shield_damage, long unit_ping_type)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    short vocalization_type = NONE;
    bool spoke = false;
    bool pain_major = false;
    {
        short damage_category = 0;
        bool flaming_override = false;

        if (damage_effect_definition_index != NONE)
        {
            s_damage_effect_definition * damage_definition = static_cast<s_damage_effect_definition *>(tag_get(DAMAGE_EFFECT_DEFINITION_TAG, damage_effect_definition_index));
            damage_category = damage_definition->damage.category;
            flaming_override = damage_definition->damage.flags.test(_damage_causes_flaming_death_bit);
        }

        if (died)
        {
            long actor_index = unit->unit.actor_index;
            bool flying = false;
            bool berserker = false;
            e_damage_death_vocalization death_vocalization = _damage_death_vocalization_default;

            if (damage_effect_definition_index != NONE)
            {
                s_damage_effect_definition * damage_effect_definition = static_cast<s_damage_effect_definition *>(tag_get(DAMAGE_EFFECT_DEFINITION_TAG, damage_effect_definition_index));
                flying = damage_effect_definition->damage.instantaneous_acceleration >= 2.0f;
                death_vocalization = damage_effect_definition->damage.death_vocalization_enum;
            }

            if (actor_index != NONE)
            {
                c_character_runtime_properties<c_character_general_properties_internal> general_properties;
                actor_get_character_definition_properties<c_character_general_properties_internal, 0x6C>(actor_index, general_properties);
                if ((general_properties.m_properties.flags & 0x800) != 0)
                {
                    berserker = true;
                }
            }

            if (death_vocalization != _damage_death_vocalization_default)
            {
                switch (death_vocalization)
                {
                case _damage_death_vocalization_1:
                    vocalization_type = 0;
                    break;
                case _damage_death_vocalization_2:
                    vocalization_type = 1;
                    break;
                case _damage_death_vocalization_3:
                    vocalization_type = 2;
                    break;
                case _damage_death_vocalization_4:
                    vocalization_type = 3;
                    break;
                case _damage_death_vocalization_5:
                    vocalization_type = 4;
                    break;
                case _damage_death_vocalization_6:
                    vocalization_type = 5;
                    break;
                case _damage_death_vocalization_7:
                    vocalization_type = 6;
                    break;
                case _damage_death_vocalization_8:
                    vocalization_type = 7;
                    break;
                case _damage_death_vocalization_9:
                    vocalization_type = 8;
                    break;
                case _damage_death_vocalization_10:
                    vocalization_type = 9;
                    break;
                case _damage_death_vocalization_11:
                    vocalization_type = 13;
                    break;
                default:
#line 580
                    halt_tag_debug_untracked_jul_11_2011(580, "unreachable");
                    break;
                }
            }
            else if (flaming_override)
            {
                vocalization_type = 2;
            }
            else if (berserker)
            {
                vocalization_type = 9;
            }
            else if (damage_category == 13)
            {
                vocalization_type = NONE;
            }
            else if (damage_category == 1)
            {
                vocalization_type = 1;
            }
            else if (flying)
            {
                vocalization_type = 8;
            }
            else if (damage_category == 3 || damage_category == 4 || damage_category == 9)
            {
                vocalization_type = 2;
            }
            else if (died_instantly)
            {
                vocalization_type = 13;
            }
            else
            {
                vocalization_type = 0;
            }
        }
        else if (unit_speech->damage_major_timer == 0)
        {
            bool pain_body = body_damage > 0.0f;
            pain_major = unit_ping_type == 2;
            if (damage_category == 1)
            {
                vocalization_type = 18;
            }
            else if (pain_major)
            {
                if (pain_body)
                {
                    vocalization_type = 16;
                }
                else
                {
                    vocalization_type = 17;
                }
            }
            else if (unit_speech->damage_minor_timer == 0 && unit_speech->damage_minor_sounds < 3)
            {
                if (unit_speech->current.priority == _dialogue_priority_none || _real_random(get_random_seed_address(), "unit-minor-damage-chance", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 651) < 0.4f)
                {
                    if (pain_body)
                    {
                        vocalization_type = 14;
                    }
                    else
                    {
                        vocalization_type = 17;
                    }
                }
            }
        }

        if (vocalization_type != NONE)
        {
            short vocalization_index = NONE;
            long sound_definition_index = NONE;
            short priority = died ? _dialogue_priority_death : _dialogue_priority_involuntary;
            vocalization_index = ai_dialogue_get_involuntary_vocalization_index(vocalization_type);
            if (vocalization_index != NONE && unit_test_speech(unit_index, priority, vocalization_index, &sound_definition_index))
            {
                bool skip = false;
                if (unit->unit.parent_seat_unit_index != NONE)
                {
                    ai_dialogue_definitions * dialogue_globals = ai_dialogue_globals_get();
                    s_vocalization_definition * vocalization = static_cast<s_vocalization_definition *>(tag_block_get_element_with_size(&dialogue_globals->vocalizations, vocalization_index, 100));
                    float skip_fraction = vocalization->skip_fraction;
                    skip = _real_random(get_random_seed_address(), "unit-damage-dialogue-skip-fraction", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 688) < skip_fraction;
                }
                if (!skip)
                {
                    unit_speech_item speech;
                    memset(&speech, 0, sizeof(speech));
                    speech.priority = static_cast<char>(priority);
                    speech.vocalization_index = vocalization_index;
                    speech.sound_definition_index = sound_definition_index;
                    speech.pause_time = static_cast<short>(game_seconds_to_ticks_round(0.25f));
                    speech.vocalization_record_index = NONE;
                    ai_information_packet_new(&speech.ai);
                    unit_speak(unit_index, &speech);
                    spoke = true;
                }
            }
        }
    }

    if (spoke)
    {
        if (pain_major)
        {
            unit_speech->damage_major_timer = static_cast<short>(game_seconds_to_ticks_round(2.0f));
        }
        else
        {
            unit_speech->damage_minor_timer = static_cast<short>(game_seconds_to_ticks_round(0.5f));
            unit_speech->damage_minor_decay_timer = static_cast<short>(game_seconds_to_ticks_round(1.5f));
            unit_speech->damage_minor_sounds++;
            if (unit_speech->damage_minor_sounds == 3)
            {
                unit_speech->damage_minor_timer = static_cast<short>(game_seconds_to_ticks_round(2.0f));
            }
        }
    }

    return spoke;
}

bool unit_grunt(long unit_index, short grunt_type)
{
    return unit_grunt(unit_index, grunt_type, NONE, _dialogue_priority_react, NULL);
}

bool unit_grunt(long unit_index, short grunt_type, short vocalization_index, short priority)
{
    return unit_grunt(unit_index, grunt_type, vocalization_index, priority, NULL);
}

bool unit_grunt(long unit_index, short grunt_type, short vocalization_index, short priority, s_game_sound_deterministic_permutation * deterministic_permutation)
{
    s_vocalization_record * record = ai_dialogue_queue_next_vocalization_for_unit(unit_index);
    bool result = false;
    if (record != NULL && record->start_time - game_time_get() < game_seconds_to_ticks_round(1.0f))
    {
        result = false;
    }
    else if (unit_is_speaking(unit_index))
    {
        result = false;
    }
    else
    {
        result = unit_scream(unit_index, grunt_type, vocalization_index, priority, NULL, deterministic_permutation);
    }
    return result;
}

bool unit_scream(long unit_index, short scream_type, short vocalization_index, ai_information_packet const * ai_packet)
{
    return unit_scream(unit_index, scream_type, vocalization_index, _dialogue_priority_scream, ai_packet, NULL);
}

bool unit_scream(long unit_index, short scream_type, short vocalization_index, short priority, ai_information_packet const * ai_packet)
{
    return unit_scream(unit_index, scream_type, vocalization_index, priority, ai_packet, NULL);
}

bool unit_scream(long unit_index, short scream_type, short vocalization_index, short priority, ai_information_packet const * ai_packet, s_game_sound_deterministic_permutation * deterministic_permutation)
{
    bool spoke = false;
    if (vocalization_index == NONE)
    {
#line 816
        assert_tag_debug_untracked_jul_11_2011(816, scream_type != NONE);
        vocalization_index = ai_dialogue_get_involuntary_vocalization_index(scream_type);
    }
    if (vocalization_index != NONE)
    {
        long sound_definition_index = NONE;
        if (unit_test_speech(unit_index, priority, vocalization_index, &sound_definition_index))
        {
            unit_speech_item speech;
            memset(&speech, 0, sizeof(speech));
            speech.priority = static_cast<char>(priority);
            speech.vocalization_index = vocalization_index;
            speech.sound_definition_index = sound_definition_index;
            speech.pause_time = static_cast<short>(game_seconds_to_ticks_round(0.25f));
            speech.vocalization_record_index = NONE;
            if (deterministic_permutation != NULL && game_sound_deterministic_permutation_valid(sound_definition_index, deterministic_permutation))
            {
                speech.deterministic_permutation = *deterministic_permutation;
                speech.permutation_valid = true;
            }
            if (ai_packet != NULL)
            {
                speech.ai = *ai_packet;
            }
            else
            {
                ai_information_packet_new(&speech.ai);
            }
            unit_speak(unit_index, &speech);
            spoke = true;
        }
    }
    return spoke;
}

void unit_dialogue_update_loops(long unit_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    long sprint_vocalization = ai_dialogue_get_involuntary_vocalization_index(32);
    long sprint_stop = ai_dialogue_get_involuntary_vocalization_index(33);
    bool sprinting = unit_is_sprinting(unit_index);
    bool was_sprinting = unit_speech->current.vocalization_index == sprint_vocalization;
    bool loop_ending = unit_speech->sound_timer == 1;
    long vocalization_index = NONE;

    if (sprinting && (!was_sprinting || loop_ending))
    {
        vocalization_index = sprint_vocalization;
    }
    else if (!sprinting && was_sprinting && loop_ending)
    {
        vocalization_index = sprint_stop;
    }

    long priority = _dialogue_priority_scream;
    long sound_definition_index = NONE;
    if (vocalization_index != NONE && unit_test_speech(unit_index, static_cast<short>(priority), static_cast<short>(vocalization_index), &sound_definition_index))
    {
        unit_speech_item speech;
        speech.priority = static_cast<char>(priority);
        speech.vocalization_index = static_cast<short>(vocalization_index);
        speech.sound_definition_index = sound_definition_index;
        speech.vocalization_record_index = NONE;
        ai_information_packet_new(&speech.ai);
        bool const allow_skip = true;
        if (unit_dialog_pick_deterministic_sound_permutation(unit_index, static_cast<short>(vocalization_index), allow_skip, sound_definition_index, &speech.sound_definition_index, &speech.deterministic_permutation, NULL))
        {
            speech.permutation_valid = true;
            unit_speak(unit_index, &speech);
        }
    }
}

void unit_dialogue_update(long unit_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    unit_dialogue_update_loops(unit_index);
    if (unit_speech->damage_minor_decay_timer > 0)
    {
        unit_speech->damage_minor_decay_timer--;
        if (unit_speech->damage_minor_decay_timer == 0 && unit_speech->damage_minor_sounds > 0)
        {
            unit_speech->damage_minor_sounds--;
            unit_speech->damage_minor_decay_timer = static_cast<short>(game_seconds_to_ticks_round(1.5f));
        }
    }
    if (unit_speech->damage_major_timer > 0)
    {
        unit_speech->damage_major_timer--;
    }
    if (unit_speech->damage_minor_timer > 0)
    {
        unit_speech->damage_minor_timer--;
    }
    if (unit_speech->current.priority > _dialogue_priority_none)
    {
        if (!unit_speech->played)
        {
            if (unit_speech->current.sound_definition_index != NONE)
            {
                long effect_label = unit_get_current_dialogue_effect_id(unit_index);
#line 957
                assert_tag_debug_untracked_jul_11_2011(957, unit_speech->current.permutation_valid);
#line 958
                assert_tag_debug_untracked_jul_11_2011(958, game_sound_deterministic_permutation_valid(unit_speech->current.sound_definition_index, &unit_speech->current.deterministic_permutation));
                unit_speech->impulse_sound_index = c_game_sound_impulse_parameters(unit_speech->current.sound_definition_index, 1.0f)
                    .set_playback_label(effect_label)
                    .set_deterministic_permutation(&unit_speech->current.deterministic_permutation)
                    .submit_attached_sound_from_marker(unit_index, k_unit_marker_name_head);
            }
            ai_dialogue_started(unit_index, &unit_speech->current);
            unit_speech->played = true;
        }
        if (unit_speech->ai_delay_timer > 0)
        {
            unit_speech->ai_delay_timer--;
        }
        if (unit_speech->sound_timer > 0)
        {
#line 985
            assert_tag_debug_untracked_jul_11_2011(985, unit_speech->current.priority > _dialogue_priority_none);
            unit_speech->sound_timer--;
            if (unit_speech->sound_timer == 0)
            {
                unit_speech->impulse_sound_index = NONE;
            }
        }
        else
        {
            if (!unit_speech->finished)
            {
                unit_speech->finished = true;
            }
            if (unit_speech->post_delay_timer > 0)
            {
                unit_speech->post_delay_timer--;
            }
        }
    }
    if (unit_speech->current.priority > _dialogue_priority_none && unit_speech->ai_delay_timer == 0 && !unit_speech->notified_ai)
    {
        ai_dialogue_notify(unit_index, unit_speech->current.priority, unit_speech->current.vocalization_index, unit_speech->current.vocalization_record_index, &unit_speech->current.ai);
        unit_speech->notified_ai = true;
    }
    if (unit_speech->current.priority > _dialogue_priority_none && unit_speech->sound_timer == 0 && unit_speech->post_delay_timer == 0)
    {
        if (!unit_speech->notified_ai)
        {
            ai_dialogue_notify(unit_index, unit_speech->current.priority, unit_speech->current.vocalization_index, unit_speech->current.vocalization_record_index, &unit_speech->current.ai);
            unit_speech->notified_ai = true;
        }
        ai_dialogue_finished(unit_index, unit_speech->current.priority, unit_speech->current.vocalization_index, unit_speech->current.vocalization_record_index, &unit_speech->current.ai);
        unit_speech->current.priority = _dialogue_priority_none;
    }
    interpolate_scalar(&unit->unit.mouth_aperture, 0.0f, 0.1f);
}

c_game_sound_impulse_parameters & c_game_sound_impulse_parameters::set_playback_label(long playback_label)
{
    m_playback_label = playback_label;
    return *this;
}

c_game_sound_impulse_parameters & c_game_sound_impulse_parameters::set_deterministic_permutation(s_game_sound_deterministic_permutation const * deterministic_permutation)
{
    m_deterministic_permutation = deterministic_permutation;
    return *this;
}

bool unit_dialog_pick_deterministic_sound_permutation(long unit_index, short vocalization_index, bool allow_skip, long sound_definition_index, long * out_final_sound_definition_index, s_game_sound_deterministic_permutation * out_sound_permutation, bool * out_succeeded)
{
#line 1069
    assert_tag_debug_untracked_jul_11_2011(1069, out_final_sound_definition_index);
#line 1070
    assert_tag_debug_untracked_jul_11_2011(1070, out_sound_permutation);

    bool picked = false;
    *out_final_sound_definition_index = sound_definition_index;
    game_sound_deterministic_make_permutation_invalid(out_sound_permutation);
    game_sound_deterministic_pick_permutation(sound_definition_index, allow_skip, out_sound_permutation, &picked);

    if (picked)
    {
        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
        s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
        if (unit_speech->dialogue_index != NONE)
        {
            s_dialogue_definition * dialogue_definition = static_cast<s_dialogue_definition *>(tag_get(DIALOGUE_DEFINITION_TAG, unit_speech->dialogue_index));
            if (vocalization_index >= 0 && vocalization_index < dialogue_definition->vocalizations.count)
            {
                s_dialogue_vocalization_entry * vocalization_entry = static_cast<s_dialogue_vocalization_entry *>(tag_block_get_element_with_size(&dialogue_definition->vocalizations, vocalization_index, 16));
                bool use_fallback = false;
                for (long mapping_index = 0; mapping_index < vocalization_entry->mappings.count; mapping_index++)
                {
                    s_dialogue_vocalization_mapping * mapping = static_cast<s_dialogue_vocalization_mapping *>(tag_block_get_element_with_size(&vocalization_entry->mappings, mapping_index, 24));
                    if (mapping->sound.index == sound_definition_index)
                    {
                        if (mapping->stimulus != 0 && mapping->flags.test(_dialog_definition_stimulus_flag_0))
                        {
                            use_fallback = true;
                        }
                        break;
                    }
                }
                if (use_fallback)
                {
                    for (long mapping_index = 0; mapping_index < vocalization_entry->mappings.count; mapping_index++)
                    {
                        s_dialogue_vocalization_mapping * mapping = static_cast<s_dialogue_vocalization_mapping *>(tag_block_get_element_with_size(&vocalization_entry->mappings, mapping_index, 24));
                        if (mapping->sound.index != sound_definition_index && mapping->stimulus == 0)
                        {
                            *out_final_sound_definition_index = mapping->sound.index;
                            game_sound_deterministic_pick_permutation(*out_final_sound_definition_index, allow_skip, out_sound_permutation, &picked);
                            break;
                        }
                    }
                }
            }
        }
    }

    if (out_succeeded != NULL)
    {
        *out_succeeded = picked;
    }
    return game_sound_deterministic_permutation_valid(*out_final_sound_definition_index, out_sound_permutation);
}

void unit_dialogue_interrupt(long unit_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    if (unit_speech->current.vocalization_record_index != NONE)
    {
        ai_dialogue_queue_vocalization_interrupted(unit_index, unit_speech->current.vocalization_record_index);
    }
    unit_speech->current.priority = _dialogue_priority_none;
}

void unit_dialogue_handle_unit_death(long unit_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    if (unit_speech->current.priority > _dialogue_priority_none && unit_speech->current.priority < _dialogue_priority_death)
    {
        unit_dialogue_interrupt(unit_index);
    }
}

void unit_dialogue_handle_object_deleted(long unit_index, long deleted_object_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    if (unit_speech->current.priority > _dialogue_priority_none)
    {
        if (unit_speech->current.ai.listener_object_index == deleted_object_index)
        {
            unit_speech->current.ai.listener_object_index = NONE;
        }
        if (unit_speech->current.ai.information_data.information_type == _ai_information_target_knowledge && unit_speech->current.ai.information_data.target_knowledge.object_index == deleted_object_index)
        {
            unit_speech->current.ai.information_data.target_knowledge.object_index = NONE;
        }
    }
}

void unit_handle_animation_dialogue_event(long unit_index, s_animation_event_data const * event_data)
{
    static long s_profile_definition_index = profiler_add_new_definition("animation_dialogue_event", 3, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1199);
    c_profile_instance profile_scope(s_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_scope.begin();
    }

    if (event_data->dialogue_event.dialogue_event_index >= 0 && event_data->dialogue_event.dialogue_event_index < 15)
    {
        short involuntary_type = NONE;
        switch (event_data->dialogue_event.dialogue_event_index)
        {
        case 0:
            involuntary_type = 25;
            break;
        case 1:
            involuntary_type = 23;
            break;
        case 2:
            involuntary_type = 24;
            break;
        case 3:
            involuntary_type = 22;
            break;
        case 4:
            involuntary_type = 27;
            break;
        case 5:
            involuntary_type = 28;
            break;
        case 6:
            involuntary_type = 29;
            break;
        case 7:
            involuntary_type = 30;
            break;
        case 8:
            involuntary_type = 31;
            break;
        case 9:
            involuntary_type = 32;
            break;
        case 10:
            involuntary_type = 33;
            break;
        case 11:
            involuntary_type = 10;
            break;
        case 12:
            involuntary_type = 11;
            break;
        case 13:
            involuntary_type = 12;
            break;
        case 14:
            involuntary_type = 13;
            break;
        }
        if (involuntary_type != NONE)
        {
            short vocalization_index = ai_dialogue_get_involuntary_vocalization_index(involuntary_type);
            if (vocalization_index != NONE)
            {
                ai_dialogue_definitions * dialogue_globals = ai_dialogue_globals_get();
                if (dialogue_globals != NULL)
                {
                    s_vocalization_definition * vocalization = static_cast<s_vocalization_definition *>(tag_block_get_element_with_size(&dialogue_globals->vocalizations, vocalization_index, 100));
                    unit_scream(unit_index, involuntary_type, vocalization_index, vocalization->priority, NULL);
                }
            }
        }
    }
}

char * unit_describe_speech(long unit_index, bool full_path, short buffer_size, char * buffer)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    if (unit_speech->current.priority == _dialogue_priority_none)
    {
        csnzprintf(buffer, buffer_size, "<none>");
    }
    else
    {
        char const * name = "<none>";
        if (unit_speech->current.sound_definition_index != NONE)
        {
            name = tag_get_name(unit_speech->current.sound_definition_index);
        }
        if (full_path)
        {
            short slashes = 2;
            char const * cursor = name;
            while (slashes > 0 && cursor != NULL)
            {
                cursor = strchr(cursor, '\\');
                if (cursor != NULL)
                {
                    cursor++;
                    name = cursor;
                }
            }
        }
        else
        {
            char const * last_slash = strrchr(name, '\\');
            if (last_slash != NULL)
            {
                name = last_slash + 1;
            }
        }
        if (unit_speech->current.vocalization_index == NONE)
        {
            csnzprintf(buffer, buffer_size, "%s", name);
        }
    }
    return buffer;
}

void unit_dialogue_set(long unit_index, long dialogue_index, long designator, long dialogue_effect_id)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
    unit_speech->dialogue_index = dialogue_index;
    unit_speech->designator = designator;
    unit_speech->dialogue_effect_id = dialogue_effect_id;
}

void unit_dialogue_setup(long unit_index, long dialogue_index, long dialogue_effect_id)
{
    if (dialogue_index != NONE)
    {
        s_dialogue_definition * dialogue = static_cast<s_dialogue_definition *>(tag_get(DIALOGUE_DEFINITION_TAG, dialogue_index));
        unit_dialogue_set(unit_index, dialogue_index, dialogue->mission_dialogue_designator, dialogue_effect_id);
    }
}

void unit_dialogue_setup_from_model(long unit_index, bool female_voice)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
    unit_definition * definition = static_cast<unit_definition *>(tag_get(UNIT_DEFINITION_TAG, unit->object.definition_index));
    s_model_definition * model = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, definition->object.model.index));
    long dialogue_index = (female_voice && model->default_dialogue_female.index != NONE)
        ? model->default_dialogue_female.index
        : model->default_dialogue.index;
    unit_dialogue_setup(unit_index, dialogue_index, model->default_dialogue_sound_effect_id);
}

void data_mine_insert_unit_dialogue(long unit_index, s_unit_speech const * unit_speech, bool spoken)
{
    if (unit_index != NONE && unit_speech != NULL)
    {
        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_mask_unit));
        if (unit->unit.actor_index != NONE
            && unit_speech->current.vocalization_index != NONE
            && unit_speech->current.sound_definition_index != NONE
            && unit_speech->current.deterministic_permutation.pitch_range_index != NONE)
        {
            actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, unit->unit.actor_index));
            sound_definition * the_sound_definition = static_cast<sound_definition *>(tag_get(SOUND_DEFINITION_TAG, unit_speech->current.sound_definition_index));
            s_sound_pitch_range * sound_pitch_range = sound_definition_get_pitch_range(the_sound_definition, unit_speech->current.deterministic_permutation.pitch_range_index);
            s_sound_permutation * permutation = sound_pitch_range_get_permutation(the_sound_definition, sound_pitch_range, unit_speech->current.deterministic_permutation.permutation_index);
            c_datamine datamine(0, "unit dialog", 2, "sound", "dialog");
            char vocalization_name[64];
            vocalization_get_name(unit_speech->current.vocalization_index, vocalization_name, sizeof(vocalization_name));
            datamine.add_long("unit index", unit_index);
            datamine.add_string("unit description", object_describe(unit_index));
            datamine.add_long("actor type", actor->meta.type);
            datamine.add_long("vocalization index", unit_speech->current.vocalization_index);
            datamine.add_string("vocalization name", vocalization_name);
            datamine.add_string("sound definition name", data_mine_get_tag_name(unit_speech->current.sound_definition_index));
            datamine.add_long("permutation index", unit_speech->current.deterministic_permutation.permutation_index);
            datamine.add_string("permutation name", string_id_get_string_const(sound_permutation_get_name(the_sound_definition, permutation)));
            datamine.add_float("skip fraction", sound_permutation_get_skip_fraction(the_sound_definition, permutation));
            datamine.add_long("spoken", spoken);
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
