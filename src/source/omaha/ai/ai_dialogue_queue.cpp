/* ---------- headers */

#include "omaha\ai\ai_dialogue_queue.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\ai_globals.h"
#include "omaha\ai\clump.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\unit_dialogue.h"
#include "omaha\units\units.h"

/* ---------- constants */

static long const k_object_dialogue_mask = _object_type_mask_mover | FLAG(_object_type_projectile);

/* ---------- definitions */

/* ---------- prototypes */

static bool queue_add_record(team_dialogue_state * dialogue_state, long new_record_index);
static void queued_vocalization_push_back(s_vocalization_record const * queued, s_vocalization_record * record);
static bool dialogue_still_desirable(ai_dialogue_definitions const * dialogue_globals, long record_index, bool * still_notify);
static bool high_priority_record(long record_index);
static bool queue_remove_record(team_dialogue_state * dialogue_state, long record_index);
static void record_delete(long record_index);
static void multi_deletion_mark(team_dialogue_state * dialogue_state, long root_record_index);
static void ai_dialogue_queue_flush(short team_index);

/* ---------- globals */

/* ---------- private variables */

static float const k_min_vocalization_interval = 0.2f;

/* ---------- public code */

void ai_dialogue_initialize_queues(void)
{
    for (short team_index = 0; team_index < k_dialogue_team_count; team_index++)
    {
        team_dialogue_state * dialogue_state = &g_team_dialogue_state[team_index];

        dialogue_state->first_record_index = NONE;
        dialogue_state->queued_records = 0;
        dialogue_state->obsess_unit_index = NONE;
    }
}

float ai_dialogue_queue_unit_vocalization_weight(long unit_index, short vocalization_index)
{
    float weight = 1.0f;
    ai_dialogue_definitions const * dialogue_globals = ai_dialogue_globals_get();

    if (dialogue_globals != 0)
    {
        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        s_unit_speech * unit_speech = static_cast<s_unit_speech *>(object_header_block_get(unit_index, &unit->unit.speech_storage));
        team_dialogue_state const * dialogue_state = team_dialogue_state_get(reinterpret_cast<c_game_team const *>(&unit->unit.team)->get_campaign_team());
        long record_index = dialogue_state->first_record_index;
        long time = game_time_get();
        long desired_start_time = static_cast<long>(static_cast<float>(time) + 0.5f);
        short future_ticks = static_cast<short>(game_seconds_to_ticks_round(1.0f));

        if (unit_speech->current.priority > 0 && time + unit_speech->sound_timer > desired_start_time)
        {
            weight = 0.5f;
        }
        else
        {
            while (record_index != NONE)
            {
                s_vocalization_record const * record = DATUM_GET(vocalization_record_data, s_vocalization_record const, record_index);

                if (record->start_time > desired_start_time + future_ticks)
                {
                    break;
                }
                else if (record->speaker_unit_index == unit_index)
                {
                    weight = 0.5f;
                    break;
                }

                record_index = record->next_record_index;
            }
        }
    }

    return weight;
}

long ai_queue_dialogue(
    c_dialogue_event const * event,
    long unit_index,
    short vocalization_index,
    long sound_definition_index,
    long sound_permutation_index,
    long desired_start_time,
    long responding_to_record_index,
    ai_information_packet const * ai_packet)
{
    long new_record_index = datum_new(vocalization_record_data);

    if (new_record_index != NONE)
    {
        ai_dialogue_definitions const * dialogue_globals = ai_dialogue_globals_get();
        s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, new_record_index);
        ::vocalization * vocalization = static_cast<::vocalization *>(tag_block_get_element_with_size(&dialogue_globals->vocalizations, vocalization_index, sizeof(::vocalization)));
        object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        bool exhausted_permutations = false;
        bool allowed = true;
        bool ok = true;

        record->next_record_index = NONE;
        record->speaker_unit_index = unit_index;
        record->vocalization_index = vocalization_index;
        record->sound_definition_index = sound_definition_index;
        record->sound_permutation_index = sound_permutation_index;
        record->same_team_response = false;
        record->dialogue_team_index = dialogue_team_get(reinterpret_cast<c_game_team const *>(&unit->unit.team)->get_campaign_team());
        record->required_dialogue_state = event->m_required_state;

        if (responding_to_record_index != NONE)
        {
            s_vocalization_record const * responding_to_record = DATUM_GET(vocalization_record_data, s_vocalization_record const, responding_to_record_index);

            record->same_team_response = responding_to_record->dialogue_team_index == record->dialogue_team_index;
        }

        record->started = false;
        record->notified = false;
        record->responding_to_record_index = responding_to_record_index;
        record->remove = false;
        record->priority = vocalization->priority;

        allowed = unit_dialog_pick_deterministic_sound_permutation(
            unit_index,
            vocalization_index,
            true,
            sound_definition_index,
            &sound_definition_index,
            &record->deterministic_permutation,
            &exhausted_permutations);

        if (allowed)
        {
            float const k_duration_fraction = 0.75f;

            record->creation_time = desired_start_time + game_seconds_to_ticks_round(vocalization->pre_delay);
            record->start_time = record->creation_time;
            record->notification_delay = static_cast<short>(game_seconds_to_ticks_round(vocalization->notification_delay));
            record->post_delay = static_cast<short>(game_seconds_to_ticks_round(vocalization->post_delay));
            record->allowable_queue_delay = static_cast<short>(game_seconds_to_ticks_round(vocalization->allowable_queue_delay));
            record->duration = static_cast<short>(k_duration_fraction * static_cast<float>(unit_dialogue_get_speech_duration(record->priority, record->sound_definition_index, &record->deterministic_permutation)) + static_cast<float>(record->post_delay));
            record->ai_packet = *ai_packet;

            if (responding_to_record_index != NONE && !record->same_team_response)
            {
                record->allowable_queue_delay = static_cast<short>(game_seconds_to_ticks_round(0.25f));
            }

            record->variant_designator = unit_get_dialogue_variant(unit_index);

            team_dialogue_state * dialogue_state = team_dialogue_state_get(reinterpret_cast<c_game_team const *>(&unit->unit.team)->get_campaign_team());
            allowed = queue_add_record(dialogue_state, new_record_index);
        }

        if (!allowed)
        {
            datum_delete(vocalization_record_data, new_record_index);
            new_record_index = NONE;
        }
    }

    return new_record_index;
}

void ai_dialogue_queue_update(void)
{
    ai_dialogue_definitions const * dialogue_globals = ai_dialogue_globals_get();
    long current_time = game_time_get();

    for (short team_index = 0; team_index < k_dialogue_team_count; team_index++)
    {
        team_dialogue_state * dialogue_state = &g_team_dialogue_state[team_index];
        long record_index = dialogue_state->first_record_index;

        while (record_index != NONE)
        {
            s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, record_index);

            if (!record->remove)
            {
                if (record->start_time < current_time)
                {
                    if (!record->started)
                    {
                        ::vocalization * vocalization = static_cast<::vocalization *>(tag_block_get_element_with_size(&dialogue_globals->vocalizations, record->vocalization_index, sizeof(::vocalization)));
                        bool still_notify = false;

                        if (dialogue_still_desirable(dialogue_globals, record_index, &still_notify))
                        {
                            if (unit_test_speech(record->speaker_unit_index, record->priority, NONE, 0))
                            {
                                unit_speech_item speech;

                                speech.priority = static_cast<char>(vocalization->priority);
                                speech.vocalization_index = record->vocalization_index;
                                speech.sound_definition_index = record->sound_definition_index;
                                speech.dialogue_effect_id = record->sound_permutation_index;
                                speech.ai_notification_delay = record->notification_delay;
                                speech.pause_time = record->post_delay;
                                speech.vocalization_record_index = record_index;
                                speech.ai = record->ai_packet;
                                speech.deterministic_permutation = record->deterministic_permutation;
                                speech.permutation_valid = true;

                                unit_speak(record->speaker_unit_index, &speech);

                                record->started = true;
                            }
                        }
                        else
                        {
                            if (still_notify)
                            {
                                ai_dialogue_notify(record->speaker_unit_index, record->priority, NONE, NONE, &record->ai_packet);
                            }

                            multi_deletion_mark(dialogue_state, record_index);
                        }
                    }
                }
                else
                {
                    break;
                }
            }

            record_index = record->next_record_index;
        }

        multi_deletion_remove_marked(dialogue_state);
    }
}

void ai_dialogue_queue_vocalization_notify(long unit_index, long record_index, ai_information_packet * ai_information)
{
    if (record_index != NONE)
    {
        s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, record_index);

        record->notified = true;
    }
}

void ai_dialogue_queue_vocalization_finished(long unit_index, long record_index)
{
    object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));

    if (record_index != NONE)
    {
        team_dialogue_state * dialogue_state = team_dialogue_state_get(reinterpret_cast<c_game_team const *>(&unit->unit.team)->get_campaign_team());

        if (queue_remove_record(dialogue_state, record_index))
        {
            record_delete(record_index);
        }
    }
}

void multi_deletion_remove_marked(team_dialogue_state * dialogue_state)
{
    long * prev_ref = &dialogue_state->first_record_index;

    while (*prev_ref != NONE)
    {
        s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, *prev_ref);

        if (record->remove)
        {
            long next_record_index = record->next_record_index;

            record_delete(*prev_ref);

            *prev_ref = next_record_index;
            dialogue_state->queued_records--;
        }
        else
        {
            prev_ref = &record->next_record_index;
        }
    }
}

void ai_dialogue_queue_vocalization_interrupted(long unit_index, long record_index)
{
    object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));

    if (record_index != NONE)
    {
        team_dialogue_state * dialogue_state = team_dialogue_state_get(reinterpret_cast<c_game_team const *>(&unit->unit.team)->get_campaign_team());
        s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, record_index);

        if (!record->notified)
        {
            if (high_priority_record(record_index))
            {
                ai_dialogue_notify(record->speaker_unit_index, record->priority, NONE, NONE, &record->ai_packet);
            }

            multi_deletion_mark(dialogue_state, record_index);
        }
        else
        {
            record->remove = true;
        }

        multi_deletion_remove_marked(dialogue_state);
    }
}

void ai_dialogue_queue_handle_unit_death(long unit_index)
{
    object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
    team_dialogue_state * dialogue_state = team_dialogue_state_get(reinterpret_cast<c_game_team const *>(&unit->unit.team)->get_campaign_team());
    long record_index = dialogue_state->first_record_index;

    while (record_index != NONE)
    {
        s_vocalization_record const * record = DATUM_GET(vocalization_record_data, s_vocalization_record const, record_index);
        long next_record_index = record->next_record_index;

        if (record->speaker_unit_index == unit_index)
        {
            if (queue_remove_record(dialogue_state, record_index))
            {
                record_delete(record_index);
            }
        }

        record_index = next_record_index;
    }
}

void ai_dialogue_queue_handle_object_deleted(long object_deleted_index)
{
    if (TEST_BIT(k_object_dialogue_mask, object_get_type(object_deleted_index)))
    {
        for (short team_index = 0; team_index < k_dialogue_team_count; team_index++)
        {
            team_dialogue_state * dialogue_state = &g_team_dialogue_state[team_index];
            long record_index = dialogue_state->first_record_index;

            while (record_index != NONE)
            {
                s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, record_index);
                long next_record_index = record->next_record_index;
                bool want_to_delete = false;

                if (record->speaker_unit_index == object_deleted_index)
                {
                    want_to_delete = true;
                }
                else if (record->ai_packet.listener_object_index == object_deleted_index)
                {
                    if (!record->started)
                    {
                        want_to_delete = true;
                    }
                    else
                    {
                        record->ai_packet.listener_object_index = NONE;
                    }
                }

                if (want_to_delete)
                {
                    bool removed = queue_remove_record(dialogue_state, record_index);

                    assert_decomp(removed, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_dialogue_queue.cpp", 802);

                    record_delete(record_index);
                }
                else if (record->ai_packet.information_data.information_type == _ai_information_target_knowledge
                    && record->ai_packet.information_data.target_knowledge.object_index == object_deleted_index)
                {
                    record->ai_packet.information_data.target_knowledge.object_index = NONE;
                }

                record_index = next_record_index;
            }
        }
    }
}

void ai_dialogue_queue_obsess(long unit_index)
{
    bool obsess = game_is_lost();

    for (short team_index = 0; team_index < k_dialogue_team_count; team_index++)
    {
        ai_dialogue_queue_flush(team_index);

        team_dialogue_state * dialogue_state = &g_team_dialogue_state[team_index];

        if (obsess)
        {
            dialogue_state->obsess_unit_index = unit_index;
        }
    }
}

s_vocalization_record * ai_dialogue_queue_next_vocalization_for_unit(long unit_index)
{
    object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
    s_vocalization_record * result = 0;
    team_dialogue_state const * dialogue_state = team_dialogue_state_get(reinterpret_cast<c_game_team const *>(&unit->unit.team)->get_campaign_team());
    long record_index = dialogue_state->first_record_index;

    while (record_index != NONE)
    {
        s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, record_index);

        if (record->speaker_unit_index == unit_index && !record->remove && !record->started)
        {
            result = record;
            break;
        }

        record_index = record->next_record_index;
    }

    return result;
}

void ai_dialogue_render_queue(void)
{
    float x_step;
    real_point3d cursor;
    real_rectangle2d bounds;
    render_projection const * view_proj = c_view_stack::top()->get_rasterizer_projection();
    bounds = view_proj->projection_bounds;

    bounds.x0 *= 0.9f;
    bounds.x1 *= 0.9f;
    bounds.y0 *= 0.9f;
    bounds.y1 *= 0.9f;

    x_step = 0.5f * (bounds.x1 - bounds.x0);
    char buffer[200];
    vector3d step_vec;

    set_real_vector3d(&step_vec, 0.0f, 0.08f * bounds.x0, 0.0f);
    matrix4x3_transform_vector(&view_proj->view_to_world, &step_vec, &step_vec);

    for (short team_index = 0; team_index < k_dialogue_team_count; team_index++)
    {
        team_dialogue_state * dialogue_state = &g_team_dialogue_state[team_index];
        long record_index = dialogue_state->first_record_index;

        set_real_point3d(&cursor, bounds.x0 + static_cast<float>(team_index) * x_step, bounds.y1, -1.0f);
        matrix4x3_transform_point(&view_proj->view_to_world, &cursor, &cursor);

        while (record_index != NONE)
        {
            s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, record_index);
            long variant = record->deterministic_permutation.permutation_index;
            char vocalization_name[128];

            vocalization_get_name(record->vocalization_index, vocalization_name, sizeof(vocalization_name));
            csnzprintf(
                buffer,
                sizeof(buffer),
                "%d  %d: %s   (%s %i)",
                record->creation_time,
                record->start_time,
                vocalization_get_line(record->vocalization_index),
                vocalization_name,
                variant);

            argb_color const * color;

            if (record->notified)
            {
                assert_decomp(record->started, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_dialogue_queue.cpp", 934);
                color = global_real_argb_green;
            }
            else if (record->started)
            {
                color = global_real_argb_yellow;
            }
            else
            {
                color = global_real_argb_red;
            }

            render_debug_string_at_point(&cursor, buffer, color);
            point_from_line3d(&cursor, &step_vec, 1.0f, &cursor);

            record_index = record->next_record_index;
        }
    }
}

/* ---------- private code */

static bool queue_add_record(team_dialogue_state * dialogue_state, long new_record_index)
{
    s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, new_record_index);
    bool result = false;
    bool allowed = true;

    if (dialogue_state->obsess_unit_index != NONE)
    {
        allowed = false;

        if (record->speaker_unit_index == dialogue_state->obsess_unit_index
            || record->ai_packet.listener_object_index == dialogue_state->obsess_unit_index)
        {
            allowed = true;
        }
    }

    if (allowed)
    {
        long record_index = dialogue_state->first_record_index;
        long prev_record_index = NONE;
        long next_record_index = NONE;

        while (record_index != NONE)
        {
            s_vocalization_record const * queued_record = DATUM_GET(vocalization_record_data, s_vocalization_record const, record_index);

            queued_vocalization_push_back(queued_record, record);

            if (record->start_time <= queued_record->start_time)
            {
                next_record_index = record_index;
                break;
            }
            else
            {
                prev_record_index = record_index;
                record_index = queued_record->next_record_index;
            }
        }

        {
        bool place = false;

        if (record->start_time - record->creation_time <= record->allowable_queue_delay)
        {
            if (record->same_team_response
                && record->responding_to_record_index != NONE
                && record->responding_to_record_index != prev_record_index)
            {
                place = false;
            }
            else
            {
                place = true;
            }
        }
        else
        {
            place = false;
        }

        if (place)
        {
            s_vocalization_record * prev_record = (prev_record_index != NONE)
                ? DATUM_GET(vocalization_record_data, s_vocalization_record, prev_record_index)
                : 0;

            if (prev_record != 0)
            {
                prev_record->next_record_index = new_record_index;
            }
            else
            {
                dialogue_state->first_record_index = new_record_index;
            }

            record->next_record_index = next_record_index;
            dialogue_state->queued_records++;

            if (next_record_index != NONE)
            {
                prev_record = DATUM_GET(vocalization_record_data, s_vocalization_record, new_record_index);

                long * next_ref = &prev_record->next_record_index;

                while (next_record_index != NONE)
                {
                    s_vocalization_record * next_record = DATUM_GET(vocalization_record_data, s_vocalization_record, next_record_index);

                    next_record->start_time = int_floor(next_record->start_time, prev_record->start_time + game_seconds_to_ticks_round(k_min_vocalization_interval));

                    queued_vocalization_push_back(prev_record, next_record);

                    if (next_record->remove)
                    {
                    }
                    else if (next_record->start_time - next_record->creation_time > next_record->allowable_queue_delay
                        || (next_record->same_team_response
                            && next_record->responding_to_record_index != NONE
                            && next_record->responding_to_record_index != prev_record_index))
                    {
                        multi_deletion_mark(dialogue_state, next_record_index);
                    }
                    else
                    {
                        prev_record = next_record;
                        prev_record_index = next_record_index;
                    }

                    next_record_index = next_record->next_record_index;
                }
            }

            result = true;
        }
        }
    }

    multi_deletion_remove_marked(dialogue_state);

    return result;
}

static void queued_vocalization_push_back(s_vocalization_record const * queued, s_vocalization_record * record)
{
    ai_dialogue_definitions const * dialogue_globals = ai_dialogue_globals_get();

    if (record->start_time >= queued->start_time && record->start_time < queued->start_time + queued->duration)
    {
        bool subsequent = false;
        bool simultaneous = abs(record->start_time - queued->start_time) < 3;
        ::vocalization * vocalization = static_cast<::vocalization *>(tag_block_get_element_with_size(&dialogue_globals->vocalizations, record->vocalization_index, sizeof(::vocalization)));

        if (!(VALID_INDEX(vocalization->priority, NUMBEROF(global_dialogue_priorities)))
            && !assert_handle("VALID_INDEX(vocalization->priority, NUMBEROF(global_dialogue_priorities))", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_dialogue_queue.cpp", 227))
        {
            do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0);
        }

        if (queued->started
            && queued->speaker_unit_index == record->speaker_unit_index
            && record->priority < _dialogue_priority_react)
        {
            subsequent = true;
        }
        else if (global_dialogue_priorities[vocalization->priority].overlap_priority >= queued->priority)
        {
            subsequent = false;
        }
        else if (!queued->started && record->priority > queued->priority && simultaneous)
        {
            subsequent = false;
        }
        else if (!queued->started
            && record->priority == queued->priority
            && simultaneous
            && record->responding_to_record_index != NONE
            && queued->responding_to_record_index == NONE)
        {
            subsequent = false;
        }
        else
        {
            subsequent = true;
        }

        if (subsequent)
        {
            record->start_time = queued->start_time + queued->duration;
        }
    }
}

static bool dialogue_still_desirable(ai_dialogue_definitions const * dialogue_globals, long record_index, bool * still_notify)
{
    bool result = false;
    long current_time = game_time_get();
    s_vocalization_record const * record = DATUM_GET(vocalization_record_data, s_vocalization_record const, record_index);
    ::vocalization * vocalization = static_cast<::vocalization *>(tag_block_get_element_with_size(&dialogue_globals->vocalizations, record->vocalization_index, sizeof(::vocalization)));

    if (still_notify != 0)
    {
        *still_notify = false;
    }

    if (!ai_globals_dialogue_enabled())
    {
        result = false;
    }
    else if (current_time - record->creation_time <= game_seconds_to_ticks_round(vocalization->allowable_queue_delay))
    {
        result = true;

        object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(record->speaker_unit_index, _object_type_mask_unit));

        if (unit->object.damage_flags.test(_object_dead_bit))
        {
            result = false;
        }
        else if (unit->unit.actor_index != NONE)
        {
            actor_datum const * actor = DATUM_GET(actor_data, actor_datum const, unit->unit.actor_index);

            if (actor->combat_status > vocalization->max_combat_status)
            {
                result = false;
            }
            else if (record->required_dialogue_state != _prop_dialogue_state_none
                && (actor->clump_index == NONE
                    || clump_dialogue_state_get(DATUM_GET(clump_data, clump_datum const, actor->clump_index)) != record->required_dialogue_state))
            {
                result = false;
            }
            else if (VALID_INDEX(ai_information_packet_dialogue_index(record->ai_packet), k_dialogue_type_count)
                && record->ai_packet.listener_object_index != NONE)
            {
                switch (ai_information_packet_dialogue_index(record->ai_packet))
                {
                case _dialogue_curse:
                case _dialogue_threaten:
                case _dialogue_strike:
                case _dialogue_gloat:
                case _dialogue_betray:
                case _dialogue_forgive:
                case _dialogue_reanimate:
                {
                    object_datum const * listener_object = static_cast<object_datum const *>(object_try_and_get_and_verify_type(record->ai_packet.listener_object_index, static_cast<unsigned long>(NONE)));

                    if (listener_object == 0 || listener_object->object.damage_flags.test(_object_dead_bit))
                    {
                        result = false;
                    }
                }
                break;
                default:
                    break;
                }
            }
        }
    }

    if (!result && still_notify != 0)
    {
        *still_notify = high_priority_record(record_index);
    }

    return result;
}

static bool high_priority_record(long record_index)
{
    s_vocalization_record const * record = DATUM_GET(vocalization_record_data, s_vocalization_record const, record_index);
    bool high = false;

    if (record->ai_packet.information_data.information_type != _ai_information_none)
    {
        high = true;
    }

    return high;
}

static bool queue_remove_record(team_dialogue_state * dialogue_state, long record_index)
{
    long * temp_record_index;
    bool result = false;

    for (temp_record_index = &dialogue_state->first_record_index; *temp_record_index != NONE; )
    {
        s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, *temp_record_index);

        if (*temp_record_index == record_index)
        {
            *temp_record_index = record->next_record_index;
            result = true;
            break;
        }
        else
        {
            temp_record_index = &record->next_record_index;
        }
    }

    if (result)
    {
        dialogue_state->queued_records--;
        assert_decomp(dialogue_state->queued_records >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_dialogue_queue.cpp", 425);
    }

    return result;
}

static void record_delete(long record_index)
{
    s_vocalization_record const * record = DATUM_GET(vocalization_record_data, s_vocalization_record const, record_index);

    if (record->speaker_unit_index != NONE)
    {
        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(record->speaker_unit_index, _object_type_mask_unit));
        s_unit_speech * speech = static_cast<s_unit_speech *>(object_header_block_get(record->speaker_unit_index, &unit->unit.speech_storage));

        if (speech->current.vocalization_record_index == record_index)
        {
            speech->current.vocalization_record_index = NONE;
        }
    }

    datum_delete(vocalization_record_data, record_index);
}

static void multi_deletion_mark(team_dialogue_state * dialogue_state, long root_record_index)
{
    s_vocalization_record * root_record = DATUM_GET(vocalization_record_data, s_vocalization_record, root_record_index);
    long record_index = root_record->next_record_index;

    root_record->remove = true;

    while (record_index != NONE)
    {
        s_vocalization_record * queued = DATUM_GET(vocalization_record_data, s_vocalization_record, record_index);

        if (queued->responding_to_record_index != NONE)
        {
            s_vocalization_record const * original = static_cast<s_vocalization_record const *>(datum_try_and_get(vocalization_record_data, queued->responding_to_record_index));

            if (original != 0 && original->remove)
            {
                queued->remove = true;
            }
        }

        record_index = queued->next_record_index;
    }
}

static void ai_dialogue_queue_flush(short team_index)
{
    team_dialogue_state * dialogue_state = &g_team_dialogue_state[team_index];
    long record_index = dialogue_state->first_record_index;

    while (record_index != NONE)
    {
        s_vocalization_record * record = DATUM_GET(vocalization_record_data, s_vocalization_record, record_index);

        record->remove = true;
        record_index = record->next_record_index;
    }

    multi_deletion_remove_marked(dialogue_state);
}
