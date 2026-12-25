#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cutscene\\cinematic_scripting.cpp"
/* ---------- headers */

#include "omaha\cutscene\cinematic_scripting.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\animations\mixing_board\channels\facial_animation_channel.h"
#include "omaha\camera\camera_scripting.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cutscene\cinematic_lighting.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\cutscene\cinematics_definitions.h"
#include "omaha\game\game.h"
#include "omaha\game\players.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\hs\hs_library_external.h"
#include "omaha\items\weapons.h"
#include "omaha\main\main.h"
#include "omaha\math\integer_math.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\scenery.h"
#include "omaha\render\render.h"
#include "omaha\render\render_objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_zone_sets.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\unit_scripting.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_cinematic_definition * get_cinematic(long cinematic_index)
{
    s_cinematic_definition * cinematic = NULL;
    if (cinematic_index >= 0 && cinematic_index < global_scenario_get()->cinematics.count)
    {
        s_cinematic_reference * cinematic_reference = static_cast<s_cinematic_reference *>(tag_block_get_element_with_size(&global_scenario_get()->cinematics, cinematic_index, sizeof(s_cinematic_reference)));
        if (cinematic_reference->cinematic_reference.index != NONE)
        {
            cinematic = static_cast<s_cinematic_definition *>(tag_get(CINEMATIC_DEFINITION_TAG, cinematic_reference->cinematic_reference.index));
        }
    }
    return cinematic;
}

s_cinematic_scene * get_scene(s_cinematic_definition const * cinematic, long scene_index)
{
    s_cinematic_scene * scene = NULL;
    if (scene_index >= 0 && scene_index < cinematic->scenes.count)
    {
        s_cinematic_scene_reference * scene_reference = static_cast<s_cinematic_scene_reference *>(tag_block_get_element_with_size(&cinematic->scenes, scene_index, sizeof(s_cinematic_scene_reference)));
        if (scene_reference->scene_reference.index != NONE)
        {
            scene = static_cast<s_cinematic_scene *>(tag_get(CINEMATIC_SCENE_DEFINITION_TAG, scene_reference->scene_reference.index));
        }
    }
    return scene;
}

bool cinematic_index_is_valid(long cinematic_index)
{
    bool valid = false;
    if (cinematic_index != NONE)
    {
        valid = global_cinematic_zone_is_active(cinematic_index);
        valid = true;
    }
    return valid;
}

s_cinematic_scene const * get_active_cinematic_scene(long scene_index)
{
    s_cinematic_scene const * scene = NULL;
    long cinematic_tag_index = cinematic_get_tag_index();
    if (cinematic_tag_index != NONE)
    {
        s_cinematic_definition const * cinematic = static_cast<s_cinematic_definition const *>(tag_get(CINEMATIC_DEFINITION_TAG, cinematic_tag_index));
        scene = get_scene(cinematic, scene_index);
    }
    return scene;
}

s_scene_shot * get_shot(s_cinematic_scene const * scene, long shot_index)
{
    s_scene_shot * shot = NULL;
    if (shot_index >= 0 && shot_index < scene->shots.count)
    {
        shot = static_cast<s_scene_shot *>(tag_block_get_element_with_size(&scene->shots, shot_index, sizeof(s_scene_shot)));
    }
    return shot;
}

s_scene_object * get_scene_object(s_cinematic_scene const * scene, long object_index)
{
    s_scene_object * scene_object = NULL;
    if (object_index >= 0 && object_index < scene->objects.count)
    {
        scene_object = static_cast<s_scene_object *>(tag_block_get_element_with_size(&scene->objects, object_index, sizeof(s_scene_object)));
    }
    return scene_object;
}

bool cinematic_scripting_should_reset_object_lighting(s_cinematic_scene const * scene)
{
    long const k_maximum_default_lighting_reset_object_count = 100;
    return scene->lighting_reset == _scene_reset_object_lighting_reset
        || (scene->lighting_reset == _scene_reset_object_lighting_default
            && scene->objects.count < k_maximum_default_lighting_reset_object_count);
}

bool cinematic_scripting_object_coop_flags_valid(long scene_index, long object_index)
{
    bool coop_flags_valid = false;
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_object * scene_object = get_scene_object(scene, object_index);
        if (scene_object != NULL)
        {
            coop_flags_valid = (scene_object->override_creation_flags & (1 << (game_coop_player_count() - 1))) == 0;
        }
    }
    return coop_flags_valid;
}

void cinematic_scripting_fade_out(float red, float green, float blue, short ticks)
{
    if (cinematic_get_early_exit() != _cinematic_early_exit_state_script_done)
    {
        cinematic_fade_out(red, green, blue, ticks);
    }
}

void cinematic_scripting_create_object(long scene_index, long scene_object_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_object * scene_object = get_scene_object(scene, scene_object_index);
        if (scene_object != NULL)
        {
            long object_name_index = scenario_object_name_index_from_string(global_scenario_get(), scene_object->name);
            if (TEST_BIT(scene_object->flags, _scene_object_flag_effect_object_bit))
            {
                hs_object_create_if_necessary(static_cast<short>(object_name_index));
            }
            else
            {
                hs_object_create_anew(static_cast<short>(object_name_index));
            }

            long object_index = object_index_from_name_index(static_cast<short>(object_name_index));
            if (object_index != NONE)
            {
                hs_object_hide(object_index, false);
                object_set_always_active(object_index, true);
                object_cinematic_visibility(object_index, true);
            }
        }
    }
}

void cinematic_scripting_create_cinematic_object(long scene_index, long scene_object_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_object * scene_object = get_scene_object(scene, scene_object_index);
        if (scene_object != NULL)
        {
            cinematic_object_create_from_cinematic_scene(scene_object->name);
            long object_index = cinematic_object_get_internal(scene_object->name);
            if (object_index != NONE)
            {
                hs_object_hide(object_index, false);
                object_set_always_active(object_index, true);
                object_cinematic_visibility(object_index, true);
            }
        }
    }
}

void cinematic_scripting_start_animation(long scene_index, long scene_object_index, long animation_name)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_object * scene_object = get_scene_object(scene, scene_object_index);
        if (scene_object != NULL)
        {
            if (!TEST_BIT(scene_object->flags, _scene_object_flag_effect_object_bit))
            {
                long object_index = cinematic_scripting_get_object(scene_index, scene_object_index);
                if (object_index != NONE)
                {
                    object_datum * object = static_cast<object_header_datum *>(datum_get(object_header_data, object_index))->datum;
                    if (FLAG(object->object.m_object_identifier.get_type()) & FLAG(_object_type_scenery))
                    {
                        long relative_object_index = cinematic_object_get_internal(scene->anchor_name);
                        scenery_animation_start_relative(object_index, scene_object->animation_graph_index, animation_name, relative_object_index);
                    }
                    else if (FLAG(object->object.m_object_identifier.get_type()) & _object_type_mask_unit)
                    {
                        long relative_object_index = cinematic_object_get_internal(scene->anchor_name);
                        unit_start_user_animation_relative(object_index, scene_object->animation_graph_index, animation_name, false, relative_object_index);
                        unit_scripting_limit_lipsync_to_mouth_only(object_index, true);
                        if (TEST_BIT(scene_object->flags, _scene_object_flag_no_english_lipsync_bit))
                        {
                            c_animation_manager * animation_manager = static_cast<c_animation_manager *>(object_header_block_get(object_index, &object->object.animation));
                            if (animation_manager != NULL)
                            {
                                c_facial_animation_channel * facial_animation_channel = animation_manager->get_mixing_board_facial_animation_channel();
                                if (facial_animation_channel != NULL)
                                {
                                    facial_animation_channel->suppress_lipsync_for_english(true);
                                }
                            }
                        }
                    }
                    else
                    {
                        generate_event(_event_error, "hs:cinematics: Object %s is of type %d, which is neither a scenery nor a unit type.", string_id_get_string_const(scene_object->name), object->object.m_object_identifier.get_type());
                    }
                }
            }
            else
            {
                generate_event(_event_error, "hs:cinematics: Failed to animate object %s because it is marked as an effect object.", string_id_get_string_const(scene_object->name));
            }
        }
    }
}

void c_facial_animation_channel::suppress_lipsync_for_english(bool suppress)
{
    m_state_flags.set(k_facial_animation_state_ignore_english_cinematic_bit, suppress);
}

void cinematic_scripting_create_and_animate_cinematic_object(long scene_index, long shot_index, long scene_object_index, long animation_name, bool create)
{
    cinematic_scripting_create_and_animate_object(scene_index, shot_index, scene_object_index, animation_name, create);
}

void cinematic_scripting_create_and_animate_cinematic_object_no_animation(long scene_index, long shot_index, long scene_object_index, bool create)
{
    cinematic_scripting_create_and_animate_object(scene_index, shot_index, scene_object_index, _string_id_empty_string, create);
}

void cinematic_scripting_create_and_animate_object_no_animation(long scene_index, long shot_index, long scene_object_index, bool create)
{
    cinematic_scripting_create_and_animate_object(scene_index, shot_index, scene_object_index, _string_id_empty_string, create);
}

void cinematic_scripting_create_and_animate_object(long scene_index, long shot_index, long scene_object_index, long animation_name, bool create)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_object * scene_object = get_scene_object(scene, scene_object_index);
        if (scene_object != NULL && cinematic_scripting_object_coop_flags_valid(scene_index, scene_object_index) && create)
        {
            if (TEST_BIT(scene_object->flags, _scene_object_flag_cinematic_object_bit))
            {
                if (cinematic_get_debug_mode())
                {
                    cinematic_scripting_create_cinematic_object(scene_index, scene_object_index);
                }
            }
            else if (TEST_BIT(scene_object->flags, _scene_object_flag_placed_object_bit))
            {
                if (cinematic_get_debug_mode())
                {
                    cinematic_scripting_create_object(scene_index, scene_object_index);
                }
                else
                {
                    cinematic_scripting_create_object(scene_index, scene_object_index);
                }
            }
            else
            {
                cinematic_scripting_create_cinematic_object(scene_index, scene_object_index);
            }

            long object_index = cinematic_scripting_get_object(scene_index, scene_object_index);
            if (object_index != NONE)
            {
                object_set_shadowless(object_index, !scene_object->lightmap_shadow_shots.test(shot_index));
                if (cinematic_scripting_should_reset_object_lighting(scene))
                {
                    render_object_invalidate_render_state(object_index);
                }
            }

            if (!TEST_BIT(scene_object->flags, _scene_object_flag_effect_object_bit))
            {
                cinematic_scripting_start_animation(scene_index, scene_object_index, animation_name);
            }
        }
    }
}

long cinematic_scripting_get_object_attachment(long scene_index, long scene_object_index, long attachment_index)
{
    long object_index = NONE;
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_object * scene_object = get_scene_object(scene, scene_object_index);
        if (scene_object != NULL && attachment_index >= 0 && attachment_index < scene_object->attachments.count)
        {
            s_scene_object_attachment * attachment = static_cast<s_scene_object_attachment *>(tag_block_get_element_with_size(&scene_object->attachments, attachment_index, sizeof(s_scene_object_attachment)));
            object_index = cinematic_object_get_internal(attachment->object_name);
        }
    }
    return object_index;
}

long cinematic_scripting_get_object(long scene_index, long scene_object_index)
{
    long object_index = NONE;
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_object * scene_object = get_scene_object(scene, scene_object_index);
        if (scene_object != NULL)
        {
            if (TEST_BIT(scene_object->flags, _scene_object_flag_player_object_bit))
            {
                if (cinematic_get_debug_mode())
                {
                    object_index = cinematic_object_get_internal(scene_object->name);
                }
                else if (scene_object->name == _string_id_player0)
                {
                    player_datum * player = static_cast<player_datum *>(player_try_and_get_absolute(0));
                    object_index = player->unit_index;
                }
                else if (scene_object->name == _string_id_player1)
                {
                    player_datum * player = static_cast<player_datum *>(player_try_and_get_absolute(1));
                    object_index = player->unit_index;
                }
                else if (scene_object->name == _string_id_player2)
                {
                    player_datum * player = static_cast<player_datum *>(player_try_and_get_absolute(2));
                    object_index = player->unit_index;
                }
                else if (scene_object->name == _string_id_player3)
                {
                    player_datum * player = static_cast<player_datum *>(player_try_and_get_absolute(3));
                    object_index = player->unit_index;
                }
            }
            else if (TEST_BIT(scene_object->flags, _scene_object_flag_cinematic_object_bit))
            {
                if (cinematic_get_debug_mode())
                {
                    object_index = cinematic_object_get_internal(scene_object->name);
                }
                else
                {
                    object_index = object_index_from_name_index(scenario_object_name_index_from_string(global_scenario_get(), scene_object->name));
                }
            }
            else if (TEST_BIT(scene_object->flags, _scene_object_flag_placed_object_bit))
            {
                if (cinematic_get_debug_mode())
                {
                    object_index = object_index_from_name_index(scenario_object_name_index_from_string(global_scenario_get(), scene_object->name));
                }
                else
                {
                    object_index = object_index_from_name_index(scenario_object_name_index_from_string(global_scenario_get(), scene_object->name));
                }
            }
            else
            {
                object_index = cinematic_object_get_internal(scene_object->name);
            }
        }
    }
    return object_index;
}

long cinematic_scripting_get_object_by_name(long object_name)
{
    long cinematic_tag_index = cinematic_get_tag_index();
    if (cinematic_tag_index != NONE)
    {
        s_cinematic_definition const * cinematic = static_cast<s_cinematic_definition const *>(tag_get(CINEMATIC_DEFINITION_TAG, cinematic_tag_index));
        for (long scene_index = 0; scene_index < cinematic->scenes.count; scene_index++)
        {
            s_cinematic_scene const * scene = get_scene(cinematic, scene_index);
            if (scene != NULL)
            {
                for (long scene_object_index = 0; scene_object_index < scene->objects.count; scene_object_index++)
                {
                    s_scene_object const * scene_object = static_cast<s_scene_object const *>(tag_block_get_element_with_size(&scene->objects, scene_object_index, sizeof(s_scene_object)));
                    if (scene_object->name == object_name)
                    {
                        long object_index = cinematic_scripting_get_object(scene_index, scene_object_index);
                        if (object_index != NONE)
                        {
                            return object_index;
                        }
                    }

                    for (long attachment_index = 0; attachment_index < scene_object->attachments.count; attachment_index++)
                    {
                        s_scene_object_attachment const * attachment = static_cast<s_scene_object_attachment const *>(tag_block_get_element_with_size(&scene_object->attachments, attachment_index, sizeof(s_scene_object_attachment)));
                        if (object_name == attachment->object_name)
                        {
                            long object_index = cinematic_scripting_get_object_attachment(scene_index, scene_object_index, attachment_index);
                            if (object_index != NONE)
                            {
                                return object_index;
                            }
                        }
                    }
                }
            }
        }
    }
    return NONE;
}

long cinematic_scripting_get_unit_by_name(long object_name)
{
    long object_index = cinematic_scripting_get_object_by_name(object_name);
    if (object_try_and_dynamic_cast_to_unit(object_index) == NULL)
    {
        object_index = NONE;
    }
    return object_index;
}

long cinematic_scripting_get_weapon_by_name(long object_name)
{
    long object_index = cinematic_scripting_get_object_by_name(object_name);
    if (object_try_and_dynamic_cast_to_weapon(object_index) == NULL)
    {
        object_index = NONE;
    }
    return object_index;
}

void cinematic_scripting_create_scene(long scene_index)
{
    cinematic_set_shot(cinematic_tag_reference_get_scene(scene_index), 0);
}

void cinematic_scripting_destroy_object(long scene_index, long scene_object_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_object * scene_object = get_scene_object(scene, scene_object_index);
        if (scene_object != NULL)
        {
            long object_index = cinematic_scripting_get_object(scene_index, scene_object_index);
            if (object_index != NONE)
            {
                object_datum * object = static_cast<object_header_datum *>(datum_get(object_header_data, object_index))->datum;
                if (!TEST_BIT(scene_object->flags, _scene_object_flag_cinematic_object_bit))
                {
                    hs_object_hide(object_index, true);
                    object_set_always_active(object_index, false);
                    object_cinematic_visibility(object_index, false);
                }

                if (FLAG(object->object.m_object_identifier.get_type()) & _object_type_mask_unit)
                {
                    unit_scripting_limit_lipsync_to_mouth_only(object_index, false);
                }
            }
        }
    }
}

void cinematic_scripting_destroy_objects(long scene_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        for (long scene_object_index = 0; scene_object_index < scene->objects.count; scene_object_index++)
        {
            cinematic_scripting_destroy_object(scene_index, scene_object_index);
        }
    }
}

void cinematic_scripting_destroy_scene(long scene_index)
{
    cinematic_lights_destroy();
    cinematic_clips_destroy();
    render_animate_exposure_fade_out(0.0f);
    cinematic_scripting_destroy_objects(scene_index);
}

void cinematic_scripting_start_effect(long scene_index, long shot_index, long effect_index, long object_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_shot * shot = get_shot(scene, shot_index);
        if (shot != NULL && effect_index >= 0 && effect_index < shot->effects.count)
        {
            s_scene_shot_effect * effect = static_cast<s_scene_shot_effect *>(tag_block_get_element_with_size(&shot->effects, effect_index, sizeof(s_scene_shot_effect)));
            hs_effect_new_from_object_marker(effect->effect.index, object_index, effect->marker_name);
            if (effect->effect.index != NONE)
            {
                char string[500];
                csnzprintf(string, sizeof(string), "EFFECT START: %s", tag_name_strip_path(tag_get_name(effect->effect.index)));
                cinematic_print(string);
            }
        }
    }
}

void cinematic_scripting_start_music(long scene_index, long shot_index, long music_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_shot * shot = get_shot(scene, shot_index);
        if (shot != NULL && music_index >= 0 && music_index < shot->music.count)
        {
            s_scene_shot_music * music = static_cast<s_scene_shot_music *>(tag_block_get_element_with_size(&shot->music, music_index, sizeof(s_scene_shot_music)));
            if (music->sound.group_tag == SOUND_DEFINITION_TAG)
            {
                scripted_sound_new(music->sound.index, NONE, 1.0f);
            }
            else if (music->sound.group_tag == LOOPING_SOUND_DEFINITION_TAG)
            {
                scripted_looping_sound_start(music->sound.index, NONE, 1.0f);
            }

            if (music->sound.index != NONE)
            {
                char string[500];
                csnzprintf(string, sizeof(string), "MUSIC START: %s", tag_name_strip_path(tag_get_name(music->sound.index)));
                cinematic_print(string);
            }
        }
    }
}

void cinematic_scripting_start_dialogue(long scene_index, long shot_index, long dialogue_index, long object_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_shot * shot = get_shot(scene, shot_index);
        if (shot != NULL && dialogue_index >= 0 && dialogue_index < shot->dialogue.count)
        {
            s_scene_shot_dialogue * dialogue = static_cast<s_scene_shot_dialogue *>(tag_block_get_element_with_size(&shot->dialogue, dialogue_index, sizeof(s_scene_shot_dialogue)));
            long sound_index = dialogue->sound.index;
            long subtitle_id = dialogue->subtitle;
            long player_index = cinematic_get_local_player_to_display();
            if (player_index != NONE && player_get_female_voice(player_index))
            {
                if (dialogue->female_sound.index != NONE)
                {
                    sound_index = dialogue->female_sound.index;
                }

                if (dialogue->female_subtitle != _string_id_empty_string)
                {
                    subtitle_id = dialogue->female_subtitle;
                }
            }

            float sound_duration;
            untracked_scripted_sound_new_with_effect_id(sound_index, object_index, dialogue->scale, dialogue->effect_id, &sound_duration);
            hs_subtitle(subtitle_id, sound_duration, dialogue->character);
            if (sound_index != NONE)
            {
                char string[500];
                csnzprintf(string, sizeof(string), "DIALOGUE START: %s", tag_name_strip_path(tag_get_name(sound_index)));
                cinematic_print(string);
            }
        }
    }
}

void cinematic_scripting_stop_music(long scene_index, long shot_index, long music_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_shot * shot = get_shot(scene, shot_index);
        if (shot != NULL && music_index >= 0 && music_index < shot->music.count)
        {
            s_scene_shot_music * music = static_cast<s_scene_shot_music *>(tag_block_get_element_with_size(&shot->music, music_index, sizeof(s_scene_shot_music)));
            if (music->sound.group_tag == LOOPING_SOUND_DEFINITION_TAG)
            {
                scripted_looping_sound_stop(music->sound.index);
            }

            if (music->sound.index != NONE)
            {
                char string[500];
                csnzprintf(string, sizeof(string), "MUSIC STOP: %s", tag_name_strip_path(tag_get_name(music->sound.index)));
                cinematic_print(string);
            }
        }
    }
}

void cinematic_scripting_start_screen_effect(long scene_index, long shot_index, long screen_effect_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_shot * shot = get_shot(scene, shot_index);
        if (shot != NULL && screen_effect_index >= 0 && screen_effect_index < shot->screen_effects.count)
        {
            s_scene_shot_screen_effect * screen_effect = static_cast<s_scene_shot_screen_effect *>(tag_block_get_element_with_size(&shot->screen_effects, screen_effect_index, sizeof(s_scene_shot_screen_effect)));
            if (screen_effect->end_tick > screen_effect->start_tick)
            {
                cinematic_screen_effect_new(scene_index, shot_index, screen_effect_index);
            }
        }
    }
}

void cinematic_scripting_stop_screen_effect(long scene_index, long shot_index, long screen_effect_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_shot * shot = get_shot(scene, shot_index);
        if (shot != NULL && screen_effect_index >= 0 && screen_effect_index < shot->screen_effects.count)
        {
            cinematic_screen_effect_destroy(scene_index, shot_index, screen_effect_index);
        }
    }
}

void cinematic_scripting_set_user_input_constraints(long scene_index, long shot_index, long constraints_index)
{
    s_cinematic_scene const * scene = get_active_cinematic_scene(scene_index);
    if (scene != NULL)
    {
        s_scene_shot * shot = get_shot(scene, shot_index);
        if (shot != NULL && constraints_index >= 0 && constraints_index < shot->user_input_constraints.count)
        {
            s_scene_shot_user_input_constraints * user_input_constraint = static_cast<s_scene_shot_user_input_constraints *>(tag_block_get_element_with_size(&shot->user_input_constraints, constraints_index, sizeof(s_scene_shot_user_input_constraints)));
            scripted_camera_set_cinematic_shot_user_input_constraints(user_input_constraint->ticks, user_input_constraint->bounds, user_input_constraint->value);

            char string[500];
            csnzprintf(string, sizeof(string), "USER INPUT CONSTRAINTS SET: (%d,%d, %d, %d), %f over %d ticks", user_input_constraint->bounds.x0, user_input_constraint->bounds.x1, user_input_constraint->bounds.y0, user_input_constraint->bounds.y1, user_input_constraint->value, user_input_constraint->ticks);
            cinematic_print(string);
        }
    }
}

void cinematic_scripting_clean_up(long cinematic_zone_index)
{
    main_deactivate_cinematic_zone(cinematic_zone_index);
}

/* ---------- private code */
