/* ---------- headers */

#include "omaha\interface\chud\chud_messaging.h"

#include <math.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_player.h"
#include "omaha\cseries\cseries.h"
#include "omaha\devices\devices.h"
#include "omaha\game\fire_teams.h"
#include "omaha\game\game.h"
#include "omaha\game\game_currency.h"
#include "omaha\game\game_engine_display.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_commendations.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\game\player_rewards\player_medals.h"
#include "omaha\game\players.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\interface\chud\chud_globals_definitions.h"
#include "omaha\interface\user_interface_text.h"
#include "omaha\items\item_definitions.h"
#include "omaha\items\weapon_definitions.h"
#include "omaha\items\weapons.h"
#include "omaha\main\main_render.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\objects.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\text_group.h"
#include "omaha\text\unicode.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicle_definitions.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_messaging.cpp"

#define TAG_GET(tag, type, index) static_cast<type *>(tag_get((tag), (index)))
#define TAG_BLOCK_GET_ELEMENT(block, index, type) static_cast<type *>(tag_block_get_element_with_size((block), (index), sizeof(type)))

static float const k_maximum_state_timer_msec = k_real_max / 2.0f;

#ifndef __WEAPON_DEFINITION_TAG_DEFINED__
#define __WEAPON_DEFINITION_TAG_DEFINED__
enum
{
    WEAPON_DEFINITION_TAG = 'weap',
};
#endif

/* ---------- prototypes */

bool chud_strings_equal(wchar_t const * string_a, wchar_t const * string_b);
bool chud_chars_equal(wchar_t char_a, wchar_t char_b);
void chud_post_action_response(long player_index);
void chud_set_state_text_from_buffer(long player_index, wchar_t const * buffer, long new_state_sound_index, c_chud_messaging_manager::e_chud_state_text_placement placement);
void chud_set_state_text(long player_index, long string_id, long new_state_sound_index, c_chud_messaging_manager::e_chud_state_text_placement placement);
void chud_post_directive_response(long player_index);
bool chud_weapon_state_is_depleted(weapon_interface_state const * state);

/* ---------- globals */

bool chud_debug_messages;

/* ---------- private variables */

static long chud_debug_message_counter;

/* ---------- public code */

void chud_messaging_clear(long player_index)
{
    if (player_index != NONE)
    {
        c_chud_messaging_manager::get(player_index)->clear_messages();
    }
}

void chud_messaging_post(long player_index, long string_id, e_chud_message_context context)
{
    if (player_index != NONE)
    {
        c_static_wchar_string<256> normal_text;
        chud_get_string_for_player(player_index, string_id, &normal_text);
        chud_messaging_post(player_index, normal_text.get_string(), context);
    }
}

void chud_messaging_post(long player_index, wchar_t const * buffer, e_chud_message_context context)
{
    if (player_index != NONE)
    {
        c_chud_messaging_manager::get(player_index)->post(buffer, context);
    }
}

void chud_messaging_post_medal(long player_index, long medal_name)
{
    if (player_index != NONE)
    {
        c_chud_messaging_manager::get(player_index)->post_medal(medal_name);
    }
}

void chud_messaging_post_primary(long player_index, wchar_t const * buffer, long duration_in_ticks, e_chud_message_context context)
{
    (void)context;
    if (player_index != NONE)
    {
        c_chud_messaging_manager::get(player_index)->set_state_text_from_buffer(buffer, duration_in_ticks, NONE, c_chud_messaging_manager::_chud_state_text_bottom_primary);
    }
}

void chud_messaging_post_progression_toast(long player_index, long name, float duration_seconds)
{
    if (player_index != NONE)
    {
        c_chud_messaging_manager::get(player_index)->post_progression_toast(name, duration_seconds);
    }
}

void chud_messaging_post_commendation_callout(long player_index, long name, float duration_seconds, e_commendation_progression_level new_level)
{
    if (player_index != NONE)
    {
        c_chud_messaging_manager::get(player_index)->post_commendation_callout(name, duration_seconds, new_level);
    }
}

void chud_messaging_special_load(bool begin)
{
    if (game_is_campaign())
    {
        long string_id = begin ? 711 : 712;
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next())
        {
            chud_messaging_clear(iterator.get_index());
            chud_messaging_post(iterator.get_index(), string_id, _chud_message_context_neutral);
        }
    }
}

void chud_messaging_special_saving(bool begin)
{
    if (game_is_campaign())
    {
        long saving_string = begin ? 713 : 714;
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next())
        {
            chud_messaging_clear(iterator.get_index());
            chud_messaging_post(iterator.get_index(), saving_string, _chud_message_context_neutral);
        }
    }
}

void chud_messaging_special_autosave(bool begin)
{
    if (game_is_campaign())
    {
        long string_id = begin ? 709 : 710;
        c_player_in_game_iterator iterator;
        iterator.begin();
        while (iterator.next())
        {
            chud_messaging_clear(iterator.get_index());
            chud_messaging_post(iterator.get_index(), string_id, _chud_message_context_neutral);
        }
    }
}

void chud_messaging_picked_up_weapon(long player_index, long weapon_definition_index)
{
    if (main_render_get_player_window_count() < 2 && player_index != NONE)
    {
        item_definition const * definition = TAG_GET(ITEM_DEFINITION_TAG, item_definition, weapon_definition_index);
        chud_messaging_post(player_index, definition->item.picked_up_message, _chud_message_context_self);
    }
}

void chud_messaging_picked_up_powerup(long player_index, long powerup_definition_index)
{
    if (main_render_get_player_window_count() < 2 && player_index != NONE)
    {
        item_definition const * definition = TAG_GET(ITEM_DEFINITION_TAG, item_definition, powerup_definition_index);
        chud_messaging_post(player_index, definition->item.picked_up_message, _chud_message_context_self);
    }
}

void chud_messaging_enable(long player_index, bool enable_messages)
{
    c_chud_messaging_manager::get(player_index)->enable(enable_messages);
}

void c_chud_messaging_manager::update(void)
{
    chud_post_action_response(player_try_and_get_player_index_from_absolute_player_index(m_absolute_player_index));
    chud_post_directive_response(player_try_and_get_player_index_from_absolute_player_index(m_absolute_player_index));
    update_messages();
    update_medals();
    update_state_messages();
    update_progression_toasts();
    update_commendation_callouts();
}

void c_chud_messaging_manager::update_state_messages(void)
{
    for (long state_message_index = 0; state_message_index < k_chud_state_placement_count; state_message_index++)
    {
        s_state_message * state_message = &m_state_messages[state_message_index];
        if (state_message->valid && !state_message->precached)
        {
            c_font_cache_mt_safe font_cache;
            c_chud_draw_string draw_string;
            if (draw_string.precache_wchar_string_for_font(&font_cache, m_state_message_text[state_message_index], get_messaging_font_id()))
            {
                state_message->precached = true;
                state_message->precached_time = game_time_get();
            }
        }

        if (state_message->precached)
        {
            if (state_message_index < _chud_state_text_bottom_state)
            {
                float const k_pop_time = 0.05f;
                long elapsed_ticks = game_time_get() - state_message->precached_time;
                float pop_time = static_cast<float>(elapsed_ticks) / game_seconds_to_ticks_real(k_pop_time);
                pop_time = MIN(pop_time, 1.0f);
                state_message->character_scale = 1.0f + (1.0f - pop_time);
                state_message->flash = 0.25f - (0.25f * pop_time);
            }
            else
            {
                state_message->character_scale = 1.0f;
                state_message->flash = 0.0f;
            }

            if (state_message->active_ticks > 0)
            {
                long age_ticks = game_time_get() - state_message->precached_time;
                float const fade_seconds = 2.0f;
                float fade_time = static_cast<float>(age_ticks - state_message->active_ticks) / game_seconds_to_ticks_real(fade_seconds);
                fade_time = PIN(fade_time, 0.0f, 1.0f);
                state_message->alpha *= 1.0f - fade_time;
            }
            else
            {
                state_message->alpha = 1.0f;
            }
        }
    }
}

void c_chud_messaging_manager::update_progression_toasts(void)
{
    float current_time = static_cast<float>(game_time_get());
    for (long toast_index = 0; toast_index < k_progression_toast_count; toast_index++)
    {
        if (current_time - static_cast<float>(m_progression_toast_activation[toast_index].post_time) > static_cast<float>(m_progression_toast_activation[toast_index].duration_ticks))
        {
            m_progression_toast_activation[toast_index].valid = false;
        }
    }
}

void c_chud_messaging_manager::update_commendation_callouts(void)
{
    if (game_time_get() - m_commendation_callouts[0].post_time > m_commendation_callouts[0].duration_ticks)
    {
        for (long callout_index = 1; callout_index < k_commendation_callout_count; callout_index++)
        {
            if (m_commendation_callouts[callout_index - 1].valid)
            {
                m_commendation_callouts[callout_index - 1] = m_commendation_callouts[callout_index];
            }
        }
        m_commendation_callouts[k_commendation_callout_count - 1].valid = false;
        m_commendation_callouts[0].post_time = game_time_get();
        m_commendation_callouts[0].post_time += 10;
    }
}

void c_chud_messaging_manager::update_messages(void)
{
    float const k_pop_time = 0.25f;
    float const k_fade_start_time = 3.5f;
    float const k_fade_stop_time = 5.0f;
    float current_time = static_cast<float>(game_time_get());
    for (long message_index = k_normal_message_count - 1; message_index >= 0; message_index--)
    {
        if (m_message_valid[message_index])
        {
            s_normal_message * message = &m_messages[message_index];
            if (!message->precached)
            {
                c_font_cache_mt_safe font_cache;
                c_chud_draw_string draw_string;
                if (draw_string.precache_wchar_string_for_font(&font_cache, m_message_text[message_index], get_messaging_font_id()))
                {
                    message->precached = true;
                    message->precached_time = game_time_get();
                }
            }

            if (current_time - static_cast<float>(message->precached_time) > game_seconds_to_ticks_real(k_fade_stop_time))
            {
                delete_message(message_index);
            }
            else if (message->precached)
            {
                long ticks_since_precached = static_cast<long>(current_time - static_cast<float>(message->precached_time));
                float pop_time = static_cast<float>(ticks_since_precached) / game_seconds_to_ticks_real(k_pop_time);
                pop_time = MIN(pop_time, 1.0f);
                message->scale = 0.2f + (0.8f * pop_time);
                message->alpha = 0.2f + (0.8f * pow(pop_time, 0.5f));

                float fade_time = static_cast<float>(ticks_since_precached - game_seconds_to_ticks_round(k_fade_start_time)) / game_seconds_to_ticks_real(k_fade_stop_time - k_fade_start_time);
                fade_time = PIN(fade_time, 0.0f, 1.0f);
                message->alpha *= 1.0f - fade_time;

                {
                    float const k_flash_duration = 0.5f;
                    float flash_time = (current_time - static_cast<float>(message->precached_time)) / game_seconds_to_ticks_real(k_flash_duration);
                    message->flash = 1.0f - MIN(flash_time, 1.0f);
                }
            }
        }
    }
}

void c_chud_messaging_manager::update_medals(void)
{
    float const fade_duration = 1.0f;
    float current_time = static_cast<float>(game_time_get());
    for (long medal_index = k_medal_count - 1; medal_index >= 0; medal_index--)
    {
        s_medal * medal = &m_medals[medal_index];
        if (medal->valid)
        {
            if (current_time - static_cast<float>(medal->post_time) > static_cast<float>(medal->duration_ticks))
            {
                delete_medal(medal_index);
            }
            else
            {
                long ticks_since_posted = static_cast<long>(current_time - static_cast<float>(medal->post_time));
                float fade_time = static_cast<float>(ticks_since_posted - (medal->duration_ticks - game_seconds_to_ticks_round(fade_duration))) / game_seconds_to_ticks_real(fade_duration);
                fade_time = PIN(fade_time, 0.0f, 1.0f);
                medal->alpha = 1.0f - fade_time;
            }
        }
    }
}

void c_chud_messaging_manager::initialize(long absolute_player_index)
{
    m_absolute_player_index = absolute_player_index;
    reset();
}

void c_chud_messaging_manager::reset(void)
{
    clear_messages();
    clear_medals();
    clear_progression_toasts();
    clear_commendation_callouts();
}

void c_chud_messaging_manager::delete_message(long message_index)
{
    for (long index = message_index + 1; index < k_normal_message_count; index++)
    {
        m_message_valid[index - 1] = m_message_valid[index];
        m_messages[index - 1] = m_messages[index];
        m_message_text[index - 1] = m_message_text[index];
    }
    m_message_valid[k_normal_message_count - 1] = false;
}

long c_chud_messaging_manager::get_new_message_index(void)
{
    long new_message_index = NONE;
    for (long message_index = 0; message_index < k_normal_message_count; message_index++)
    {
        if (!m_message_valid[message_index])
        {
            new_message_index = message_index;
            break;
        }
    }
    if (new_message_index == NONE)
    {
        delete_message(0);
        new_message_index = k_normal_message_count - 1;
    }
    return new_message_index;
}

void c_chud_messaging_manager::delete_medal(long medal_index)
{
    for (long index = medal_index + 1; index < k_medal_count; index++)
    {
        m_medals[index - 1] = m_medals[index];
    }
    m_medals[k_medal_count - 1].valid = false;
}

long c_chud_messaging_manager::get_new_medal_index(void)
{
    long new_medal_index = NONE;
    for (long medal_index = 0; medal_index < k_medal_count; medal_index++)
    {
        s_medal * medal = &m_medals[medal_index];
        if (!medal->valid)
        {
            new_medal_index = medal_index;
            break;
        }
    }
    if (new_medal_index == NONE)
    {
        delete_medal(0);
        new_medal_index = k_medal_count - 1;
    }
    return new_medal_index;
}

void c_chud_messaging_manager::post(wchar_t const * buffer, e_chud_message_context context)
{
    if (buffer != NULL && buffer[0] != L'\0')
    {
        long message_index = get_new_message_index();
        s_normal_message * message = &m_messages[message_index];
        m_message_valid[message_index] = true;
        m_message_text[message_index].set(buffer);
        message->precached = false;
        message->post_time = game_time_get();
        message->context = context;
        message->alpha = 0.0f;
    }
}

void c_chud_messaging_manager::post_medal(long medal_name)
{
    long medal_index = get_new_medal_index();
    s_medal * medal = &m_medals[medal_index];
    medal->valid = true;
    medal->name = medal_name;
    medal->post_time = game_time_get();
    medal->duration_ticks = game_seconds_to_ticks_round(5.0f);
    medal->alpha = 0.0f;
}

void c_chud_messaging_manager::post_progression_toast(long name, float duration_seconds)
{
    if (name != -1)
    {
        long available_toast_index = 0;
        long active_progression_toast_index = -1;
        for (long toast_index = 0; toast_index < k_progression_toast_count; toast_index++)
        {
            if (!m_progression_toast_activation[toast_index].valid)
            {
                available_toast_index = toast_index;
            }
            else if (m_progression_toasts[toast_index].name == name)
            {
                active_progression_toast_index = toast_index;
            }
        }

        if (active_progression_toast_index >= 0 && active_progression_toast_index < k_progression_toast_count)
        {
#line 624
            assert_tag_debug_untracked_jul_11_2011(624, m_progression_toast_activation[active_progression_toast_index].valid);
#line 625
            assert_tag_debug_untracked_jul_11_2011(625, m_progression_toasts[active_progression_toast_index].name==name);
            m_progression_toast_activation[active_progression_toast_index].post_time = game_time_get();
            m_progression_toast_activation[active_progression_toast_index].duration_ticks = game_seconds_to_ticks_round(duration_seconds);
        }
        else if (available_toast_index >= 0 && available_toast_index < k_progression_toast_count)
        {
            m_progression_toast_activation[available_toast_index].valid = true;
            m_progression_toasts[available_toast_index].name = name;
            m_progression_toast_activation[available_toast_index].post_time = game_time_get();
            m_progression_toast_activation[available_toast_index].duration_ticks = game_seconds_to_ticks_round(duration_seconds);
        }
    }
}

void c_chud_messaging_manager::post_commendation_callout(long name, float duration_seconds, e_commendation_progression_level new_level)
{
    if (name != -1)
    {
        long callout_index = NONE;
        for (long index = 0; index < k_commendation_callout_count && callout_index == NONE; index++)
        {
            if (!m_commendation_callouts[index].valid)
            {
                callout_index = index;
            }
        }
        if (callout_index >= 0 && callout_index < k_commendation_callout_count)
        {
            m_commendation_callouts[callout_index].valid = true;
            m_commendation_callouts[callout_index].name = name;
            m_commendation_callouts[callout_index].duration_ticks = game_seconds_to_ticks_round(duration_seconds);
            m_commendation_callouts[callout_index].new_level = new_level;
            if (callout_index == 0)
            {
                m_commendation_callouts[callout_index].post_time = game_time_get();
            }
        }
    }
}

void c_chud_messaging_manager::set_state_text_from_buffer(wchar_t const * buffer, long active_ticks, long new_state_sound_index, e_chud_state_text_placement text_placement_index)
{
    (void)new_state_sound_index;
#line 758
    assert_tag_debug_untracked_jul_11_2011(758, VALID_INDEX(text_placement_index, NUMBEROF(m_state_messages)));

    s_state_message * state_message = &m_state_messages[text_placement_index];
    c_static_wchar_string<96> * state_message_text = &m_state_message_text[text_placement_index];
    if (!state_message->valid || !chud_strings_equal(state_message_text->get_string(), buffer))
    {
        state_message_text->set(buffer);
        state_message->precached = false;
        state_message->active_ticks = active_ticks;
        state_message->valid = (*static_cast<wchar_t const *>(*state_message_text) != L'\0');
    }
    else if (state_message->valid)
    {
        state_message_text->set(buffer);
        state_message->valid = (*static_cast<wchar_t const *>(*state_message_text) != L'\0');
    }
}

bool chud_strings_equal(wchar_t const * string_a, wchar_t const * string_b)
{
    bool equal = false;
    if (string_a != NULL && string_b != NULL)
    {
        long char_index = 0;
        equal = true;
        while (true)
        {
            wchar_t char_a = string_a[char_index];
            wchar_t char_b = string_b[char_index];
            if (chud_chars_equal(char_a, char_b))
            {
                char_index++;
            }
            else
            {
                equal = false;
                break;
            }
            if (char_a == L'\0' || char_b == L'\0')
            {
                break;
            }
        }
    }
    return equal;
}

bool chud_chars_equal(wchar_t char_a, wchar_t char_b)
{
    switch (char_a)
    {
    case 0xE134:
    case 0xE135:
        char_a = 0xE133;
        break;
    case 0xE137:
    case 0xE138:
        char_a = 0xE136;
        break;
    default:
        break;
    }

    switch (char_b)
    {
    case 0xE134:
    case 0xE135:
        char_b = 0xE133;
        break;
    case 0xE137:
    case 0xE138:
        char_b = 0xE136;
        break;
    default:
        break;
    }

    return char_a == char_b;
}

void c_chud_messaging_manager::clear_messages(void)
{
    memset(m_message_valid, 0, sizeof(m_message_valid));
    set_state_text_from_buffer(L"", NONE, NONE, _chud_state_text_left);
    set_state_text_from_buffer(L"", NONE, NONE, _chud_state_text_right);
    set_state_text_from_buffer(L"", NONE, NONE, _chud_state_text_bottom_state);
    set_state_text_from_buffer(L"", NONE, NONE, _chud_state_text_bottom_primary);
}

void c_chud_messaging_manager::clear_medals(void)
{
    for (long medal_index = 0; medal_index < k_medal_count; medal_index++)
    {
        s_medal * medal = &m_medals[medal_index];
        medal->valid = false;
    }
}

void c_chud_messaging_manager::clear_progression_toasts(void)
{
    for (long toast_index = 0; toast_index < k_progression_toast_count; toast_index++)
    {
        m_progression_toast_activation[toast_index].valid = false;
    }
}

void c_chud_messaging_manager::clear_commendation_callouts(void)
{
    for (long callout_index = 0; callout_index < k_commendation_callout_count; callout_index++)
    {
        m_commendation_callouts[callout_index].valid = false;
    }
}

void c_chud_messaging_manager::enable(bool enable_messages)
{
    chud_scripting_show_messages(enable_messages);
}

bool c_chud_messaging_manager::is_enabled(long player_index)
{
#line 837
    assert_tag_debug_untracked_jul_11_2011(837, DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index)==m_absolute_player_index);
    return chud_scripting_class_get_alpha(player_index, _chud_scripting_class_messages) > k_real_epsilon;
}

e_font_id c_chud_messaging_manager::get_messaging_font_id(void)
{
    return _full_screen_hud_message_font;
}

bool c_chud_messaging_manager::medal_is_valid(long medal_index)
{
    return m_medals[medal_index].valid;
}

long c_chud_messaging_manager::get_medal_count(void)
{
    return k_medal_count;
}

s_game_medal_definition const * c_chud_messaging_manager::get_medal_definition(long medal_index)
{
    return chud_globals->get_medal_definition(m_medals[medal_index].name);
}

long c_chud_messaging_manager::get_medal_animation_index(long skin_index)
{
    s_chud_skin_info * skin = TAG_BLOCK_GET_ELEMENT(&chud_globals->skins, skin_index, s_chud_skin_info);
    return skin->medal_animation_index;
}

bool c_chud_messaging_manager::get_progression_toast_active(long progression_toast_index)
{
#line 877
    assert_tag_debug_untracked_jul_11_2011(877, VALID_INDEX(progression_toast_index, NUMBEROF(m_progression_toasts)));
    return m_progression_toast_activation[progression_toast_index].valid;
}

long c_chud_messaging_manager::get_progression_toast_name(long progression_toast_index)
{
#line 885
    assert_tag_debug_untracked_jul_11_2011(885, VALID_INDEX(progression_toast_index, NUMBEROF(m_progression_toasts)));
    return m_progression_toasts[progression_toast_index].name;
}

long c_chud_messaging_manager::get_progression_toast_current(long progression_toast_index)
{
    return player_rewards_commendation_get_progress(player_mapping_get_input_controller(player_try_and_get_player_index_from_absolute_player_index(m_absolute_player_index)), m_progression_toasts[progression_toast_index].name);
}

long c_chud_messaging_manager::get_progression_toast_goal(long progression_toast_index)
{
    return player_rewards_commendation_get_next_level_goal(player_mapping_get_input_controller(player_try_and_get_player_index_from_absolute_player_index(m_absolute_player_index)), m_progression_toasts[progression_toast_index].name);
}

long c_chud_messaging_manager::get_progression_toast_sequence_offset(long progression_toast_index)
{
    long result = 0;
    s_commendation_globals_definition const * globals = commendation_globals_try_and_get();
    if (globals != NULL)
    {
        s_commendation_definition const * commendation_definition = commendation_globals_get_commendation_definition_by_name(globals, m_progression_toasts[progression_toast_index].name);
#line 921
        assert_tag_debug_untracked_jul_11_2011(921, commendation_definition);
        result = commendation_definition->sequence_index;
    }
    return result;
}

bool c_chud_messaging_manager::get_commendation_callout_active(long commendation_callout_index)
{
#line 932
    assert_tag_debug_untracked_jul_11_2011(932, VALID_INDEX(commendation_callout_index, NUMBEROF(m_commendation_callouts)));
    return m_commendation_callouts[commendation_callout_index].valid
        && game_time_get() >= m_commendation_callouts[commendation_callout_index].post_time
        && game_time_get() <= m_commendation_callouts[commendation_callout_index].post_time + m_commendation_callouts[commendation_callout_index].duration_ticks;
}

long c_chud_messaging_manager::get_commendation_callout_name(long commendation_callout_index)
{
#line 941
    assert_tag_debug_untracked_jul_11_2011(941, VALID_INDEX(commendation_callout_index, NUMBEROF(m_commendation_callouts)));
    return m_commendation_callouts[commendation_callout_index].name;
}

e_commendation_progression_level c_chud_messaging_manager::get_commendation_callout_new_level(long commendation_callout_index)
{
#line 949
    assert_tag_debug_untracked_jul_11_2011(949, VALID_INDEX(commendation_callout_index, NUMBEROF(m_commendation_callouts)));
    return static_cast<e_commendation_progression_level>(m_commendation_callouts[commendation_callout_index].new_level - 1);
}

long c_chud_messaging_manager::get_commendation_callout_sequence_offset(long commendation_callout_index)
{
    long result = NONE;
    s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
    long name = get_commendation_callout_name(commendation_callout_index);
    if (commendation_globals != NULL && name != 0 && name != -1)
    {
        s_commendation_definition const * commendation_definition = commendation_globals_get_commendation_definition_by_name(commendation_globals, name);
        result = commendation_definition->sequence_index;
    }
    return result;
}

bool chud_get_string(e_output_user_index output_user_index, long string_id, c_static_wchar_string<256> * buffer)
{
    bool result = false;
    buffer->clear();
    if (string_id != 0 && VALID_INDEX(output_user_index, k_number_of_output_users) && chud_globals != NULL)
    {
#line 987
        assert_tag_debug_untracked_jul_11_2011(987, VALID_INDEX(output_user_index, k_number_of_output_users));
        s_chud_skin_info * skin = TAG_BLOCK_GET_ELEMENT(&chud_globals->skins, chud_get_active_skin_index(output_user_index), s_chud_skin_info);
        if (skin->chud_text.index != NONE && string_list_get_normal_string(skin->chud_text.index, string_id, buffer))
        {
            result = user_interface_parse_string(controller_index_from_output_user_index(output_user_index), buffer->get_buffer(), 256);
        }
    }
    return result;
}

bool chud_get_string_for_player(long player_index, long string_id, c_static_wchar_string<256> * buffer)
{
    bool result = false;
    buffer->clear();
    if (string_id != 0 && chud_globals != NULL)
    {
        s_chud_skin_info * skin = TAG_BLOCK_GET_ELEMENT(&chud_globals->skins, chud_find_active_skin_index(player_index), s_chud_skin_info);
        if (skin->chud_text.index != NONE)
        {
#line 1020
            assert_tag_debug_untracked_jul_11_2011(1020, skin->chud_text.index!=NONE);
            if (string_list_get_normal_string(skin->chud_text.index, string_id, buffer))
            {
                result = user_interface_parse_string(player_mapping_get_input_controller(player_index), buffer->get_buffer(), 256);
            }
        }
    }
    return result;
}

/* ---------- private code */

void chud_post_action_response(long player_index)
{
    if (player_index != NONE)
    {
        player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
        e_output_user_index output_user_index = player_mapping_get_first_output_user(player_index);
        c_enum_no_init<e_player_respawn_failure, unsigned char, 0, k_player_respawn_failure_count> respawn_failure = player->respawn_safety_status;
        if (output_user_index != k_output_user_none)
        {
            s_player_action_context const * user_context = player_control_get_action_context(output_user_index);
            s_player_interaction const * current_interaction = &user_context->interaction;
            bool left_message_posted = false;
            bool right_message_posted = false;

            if (current_interaction->type == _player_interaction_none && player->unit_index != NONE)
            {
                long primary_weapon_index = unit_inventory_get_weapon(player->unit_index, unit_get_const(player->unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
                long secondary_weapon_index = unit_inventory_get_weapon(player->unit_index, unit_get_const(player->unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_secondary]);
                unit_datum * unit = static_cast<unit_datum *>(object_get_and_verify_type(player->unit_index, _object_type_mask_unit));
                bool is_passenger = true;
                long boarding_melee_string = 0;
                long boarding_grenade_string = 0;
                long in_seat_string = 0;

                if (unit->parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
                {
                    object_datum * parent_unit = static_cast<object_datum *>(object_get_and_verify_type(unit->parent_object_index, _object_type_mask_unit));
                    unit_seat * seat = TAG_BLOCK_GET_ELEMENT(&TAG_GET(UNIT_DEFINITION_TAG, unit_definition, parent_unit->object.definition_index)->unit.seats, unit->unit.parent_seat_index, unit_seat);
                    is_passenger = !seat->flags.test(_unit_seat_is_gunner_bit) && !seat->flags.test(_unit_seat_is_driver_bit);
                    if (seat->flags.test(_unit_seat_boarding_bit))
                    {
                        if (unit_get_grenade_count(player->unit_index, unit_get_current_grenade_type(player->unit_index)) > 0)
                        {
                            object_marker marker;
                            if (seat->boarding_grenade_marker != 0
                                && object_get_markers_by_string_id(unit->parent_object_index, seat->boarding_grenade_marker, &marker, 1) == 1)
                            {
                                boarding_grenade_string = seat->boarding_grenade_string_id;
                            }
                        }
                        boarding_melee_string = seat->boarding_melee_string_id;
                    }
                    in_seat_string = seat->in_seat_string_id;
                }

                if (boarding_grenade_string != 0)
                {
                    chud_set_state_text(player_index, boarding_grenade_string, NONE, c_chud_messaging_manager::_chud_state_text_right);
                    right_message_posted = true;
                }
                else if (boarding_melee_string != 0)
                {
                    chud_set_state_text(player_index, boarding_melee_string, NONE, c_chud_messaging_manager::_chud_state_text_right);
                    right_message_posted = true;
                }
                else if (in_seat_string != 0)
                {
                    chud_set_state_text(player_index, in_seat_string, NONE, c_chud_messaging_manager::_chud_state_text_right);
                    right_message_posted = true;
                }
                else if (primary_weapon_index != NONE && is_passenger)
                {
                    bool current_weapons_depleted;
                    bool dual_wield_flag;
                    {
                        weapon_interface_state secondary_weapon_state;
                        weapon_interface_state weapon_state;
                        weapon_build_weapon_interface_state(primary_weapon_index, &weapon_state);
                        current_weapons_depleted = chud_weapon_state_is_depleted(&weapon_state);
                        dual_wield_flag = weapon_state.has_second_flag;
                        if (secondary_weapon_index != NONE)
                        {
                            weapon_build_weapon_interface_state(secondary_weapon_index, &secondary_weapon_state);
                            current_weapons_depleted = current_weapons_depleted && chud_weapon_state_is_depleted(&secondary_weapon_state);
                            dual_wield_flag = dual_wield_flag && secondary_weapon_state.has_second_flag;
                        }
                    }

                    if (current_weapons_depleted)
                    {
                        long backpack_weapon_index = chud_compute_unit_backpack_weapon_index(player->unit_index);
                        if (backpack_weapon_index != NONE)
                        {
                            weapon_interface_state backpack_state;
                            weapon_build_weapon_interface_state(backpack_weapon_index, &backpack_state);
                            if (chud_weapon_state_is_depleted(&backpack_state))
                            {
                                backpack_weapon_index = NONE;
                            }
                        }

                        if (backpack_weapon_index != NONE)
                        {
                            object_datum * weapon = static_cast<object_datum *>(object_get_and_verify_type(backpack_weapon_index, _object_type_mask_weapon));
                            weapon_definition * definition = TAG_GET(WEAPON_DEFINITION_TAG, weapon_definition, weapon->object.definition_index);
                            chud_set_state_text(player_index, definition->item.switch_to_message, NONE, c_chud_messaging_manager::_chud_state_text_right);
                            right_message_posted = true;
                        }
                        else
                        {
                            object_datum * primary_weapon = static_cast<object_datum *>(object_get_and_verify_type(primary_weapon_index, _object_type_mask_weapon));
                            weapon_definition * primary_definition = TAG_GET(WEAPON_DEFINITION_TAG, weapon_definition, primary_weapon->object.definition_index);
                            chud_set_state_text(player_index, primary_definition->item.notify_empty_message, NONE, c_chud_messaging_manager::_chud_state_text_right);
                            right_message_posted = true;
                        }
                    }
                    else if (dual_wield_flag)
                    {
                        object_datum * primary_weapon = static_cast<object_datum *>(object_get_and_verify_type(primary_weapon_index, _object_type_mask_weapon));
                        weapon_definition * primary_definition = TAG_GET(WEAPON_DEFINITION_TAG, weapon_definition, primary_weapon->object.definition_index);
                        chud_set_state_text(player_index, primary_definition->item.notify_dual_wield_empty_message, NONE, c_chud_messaging_manager::_chud_state_text_right);
                        right_message_posted = true;
                    }
                }
            }
            else
            {
                switch (current_interaction->type)
                {
                case _player_interaction_pick_up_equipment:
                case _player_interaction_pick_up_equipment_secondary:
                {
                    if (player_interaction_exists(player_index, _object_type_mask_item, current_interaction))
                    {
                        object_datum * item = static_cast<object_datum *>(object_get_and_verify_type(current_interaction->object_index, _object_type_mask_item));
                        item_definition * definition = TAG_GET(ITEM_DEFINITION_TAG, item_definition, item->object.definition_index);
                        long message_string = 0;
                        long sound_index = NONE;
                        message_string = definition->item.swap_primary_message;
                        if (message_string != 0)
                        {
                            if (current_interaction->type == _player_interaction_pick_up_equipment)
                            {
                                chud_set_state_text(player_index, message_string, sound_index, c_chud_messaging_manager::_chud_state_text_left);
                                left_message_posted = true;
                            }
                            else
                            {
                                chud_set_state_text(player_index, message_string, sound_index, c_chud_messaging_manager::_chud_state_text_right);
                                right_message_posted = true;
                            }
                        }
                    }
                }
                break;

                case _player_interaction_pick_up_weapon:
                case _player_interaction_pick_up_multiplayer_weapon:
                {
                    if (player_interaction_exists(player_index, _object_type_mask_weapon, current_interaction))
                    {
                        object_datum * item = static_cast<object_datum *>(object_get_and_verify_type(current_interaction->object_index, _object_type_mask_item));
                        item_definition * definition = TAG_GET(ITEM_DEFINITION_TAG, item_definition, item->object.definition_index);
                        long left_message_string = 0;
                        long right_message_string = 0;
                        long sound_index = NONE;
                        {
                            long pickup_flags = current_interaction->data.pick_up_flags;
                            if (TEST_BIT(pickup_flags, _player_pick_up_weapon_primary_add_bit))
                            {
                                right_message_string = definition->item.pickup_primary_message;
                            }
                            else if (TEST_BIT(pickup_flags, _player_pick_up_weapon_primary_swap_bit))
                            {
                                right_message_string = definition->item.swap_primary_message;
                            }

                            if (TEST_BIT(pickup_flags, _player_pick_up_weapon_secondary_add_bit))
                            {
                                left_message_string = definition->item.pickup_secondary_message;
                            }
                            else if (TEST_BIT(pickup_flags, _player_pick_up_weapon_secondary_swap_bit))
                            {
                                left_message_string = definition->item.swap_secondary_message;
                            }
                        }

                        if (left_message_string != 0)
                        {
                            chud_set_state_text(player_index, left_message_string, sound_index, c_chud_messaging_manager::_chud_state_text_left);
                            left_message_posted = true;
                        }
                        if (right_message_string != 0)
                        {
                            chud_set_state_text(player_index, right_message_string, sound_index, c_chud_messaging_manager::_chud_state_text_right);
                            right_message_posted = true;
                        }
                    }
                }
                break;

                case _player_interaction_touch_device:
                {
                    if (player_interaction_exists(player_index, FLAG(_object_type_control) | FLAG(_object_type_terminal), current_interaction))
                    {
                        long action_string = device_get_action_string(current_interaction->object_index);
                        if (action_string != 0)
                        {
                            chud_set_state_text(player_index, action_string, NONE, c_chud_messaging_manager::_chud_state_text_right);
                            right_message_posted = true;
                        }
                    }
                }
                break;

                case _player_interaction_evict_from_vehicle:
                case _player_interaction_enter_vehicle:
                case _player_interaction_board_vehicle:
                {
                    if (player_interaction_exists(player_index, _object_type_mask_unit, current_interaction))
                    {
                        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(current_interaction->object_index, _object_type_mask_unit));
                        unit_definition * definition = TAG_GET(UNIT_DEFINITION_TAG, unit_definition, unit->object.definition_index);
                        long seat_index = current_interaction->data.seat_index;
                        long seat_string_id = 0;
                        if (VALID_INDEX(seat_index, definition->unit.seats.count))
                        {
                            unit_seat * seat_definition = TAG_BLOCK_GET_ELEMENT(&definition->unit.seats, seat_index, unit_seat);
                            seat_string_id = seat_definition->enter_seat_string_id;
                        }
                        chud_set_state_text(player_index, seat_string_id, NONE, c_chud_messaging_manager::_chud_state_text_right);
                        right_message_posted = true;
                    }
                }
                break;

                case _player_interaction_flip_vehicle:
                {
                    if (player_interaction_exists(player_index, _object_type_mask_vehicle, current_interaction))
                    {
                        object_datum * vehicle = static_cast<object_datum *>(object_get_and_verify_type(current_interaction->object_index, _object_type_mask_vehicle));
                        vehicle_definition * vehicle_def = TAG_GET(VEHICLE_DEFINITION_TAG, vehicle_definition, vehicle->object.definition_index);
                        chud_set_state_text(player_index, vehicle_def->flip_message, NONE, c_chud_messaging_manager::_chud_state_text_right);
                        right_message_posted = true;
                    }
                }
                break;

                case _player_interaction_trade_weapon:
                {
                    unit_datum * unit = object_try_and_dynamic_cast_to_unit(current_interaction->object_index);
                    if (unit != NULL)
                    {
                        long swapto_weapon_index = unit_inventory_get_weapon(current_interaction->object_index, unit_get_const(current_interaction->object_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
                        if (swapto_weapon_index != NONE)
                        {
                            object_datum * swapto_weapon = static_cast<object_datum *>(object_get_and_verify_type(swapto_weapon_index, _object_type_mask_weapon));
                            weapon_definition * swapto_definition = TAG_GET(WEAPON_DEFINITION_TAG, weapon_definition, swapto_weapon->object.definition_index);
                            if (swapto_definition->item.switch_to_from_ai_message != 0 && swapto_definition->item.switch_to_from_ai_message != -1)
                            {
                                chud_set_state_text(player_index, swapto_definition->item.switch_to_from_ai_message, NONE, c_chud_messaging_manager::_chud_state_text_right);
                            }
                            else
                            {
                                chud_set_state_text_from_buffer(player_index, L"NEED TO EDIT NEW HUD STRINGS", NONE, c_chud_messaging_manager::_chud_state_text_right);
                            }
                            right_message_posted = true;
                        }
                    }
                }
                break;

                default:
                    break;
                }
            }

            if (!right_message_posted && loadout_player_loadout_menu_is_available(player_index) && !c_player_loadout_menu::is_showing_loadout_menu(controller_index_from_output_user_index(output_user_index)))
            {
                chud_set_state_text(player_index, 732, NONE, c_chud_messaging_manager::_chud_state_text_right);
                right_message_posted = true;
            }

            if (!left_message_posted && game_currency_buy_menu_available(player_index))
            {
                chud_set_state_text(player_index, 731, NONE, c_chud_messaging_manager::_chud_state_text_left);
                left_message_posted = true;
            }

            if (!left_message_posted && respawn_failure != _player_respawn_failure_none)
            {
                long failure_string = 0;
                if (player->unit_index == NONE)
                {
                    if (game_is_campaign())
                    {
                        if (respawn_failure != _player_respawn_failure_waiting_on_respawn_timer)
                        {
                            failure_string = 719;
                        }
                    }
                    else
                    {
                        switch (respawn_failure)
                        {
                        case _player_respawn_failure_unsafe_area:
                            failure_string = 715;
                            break;
                        case _player_respawn_failure_recently_damaged:
                            failure_string = 716;
                            break;
                        case _player_respawn_failure_nearby_enemies:
                            failure_string = 717;
                            break;
                        case _player_respawn_failure_near_projectiles:
                            failure_string = 718;
                            break;
                        case 9:
                            failure_string = 720;
                            break;
                        case 10:
                            failure_string = 721;
                            break;
                        case 12:
                            failure_string = 719;
                            break;
                        case 8:
                            failure_string = 719;
                            break;
                        case 13:
                            failure_string = 719;
                            break;
                        case 14:
                            failure_string = 722;
                            break;
                        default:
                            break;
                        }
                    }
                }
                else
                {
                    switch (respawn_failure)
                    {
                    case _player_respawn_failure_unsafe_area:
                        failure_string = 723;
                        break;
                    case _player_respawn_failure_recently_damaged:
                        failure_string = 724;
                        break;
                    case _player_respawn_failure_nearby_enemies:
                        failure_string = 725;
                        break;
                    case _player_respawn_failure_near_projectiles:
                        failure_string = 726;
                        break;
                    case 9:
                        failure_string = 728;
                        break;
                    case 10:
                        failure_string = 729;
                        break;
                    case 12:
                        failure_string = 727;
                        break;
                    case 8:
                        failure_string = 727;
                        break;
                    case 13:
                        failure_string = 727;
                        break;
                    case 14:
                        failure_string = 730;
                        break;
                    default:
                        break;
                    }
                }

                if (failure_string != 0)
                {
                    chud_set_state_text(player_index, failure_string, NONE, c_chud_messaging_manager::_chud_state_text_left);
                    left_message_posted = true;
                }
            }

            if (!chud_debug_messages)
            {
                if (!left_message_posted || !c_chud_messaging_manager::get(player_index)->is_enabled(player_index))
                {
                    chud_set_state_text_from_buffer(player_index, L"", NONE, c_chud_messaging_manager::_chud_state_text_left);
                }
                if (!right_message_posted || !c_chud_messaging_manager::get(player_index)->is_enabled(player_index))
                {
                    chud_set_state_text_from_buffer(player_index, L"", NONE, c_chud_messaging_manager::_chud_state_text_right);
                }
            }

            {
                long const k_state_message_buffer_size = 256;
                wchar_t state_message_buffer[k_state_message_buffer_size];
                if (game_engine_hud_get_state_message(player_index, state_message_buffer, k_state_message_buffer_size, true))
                {
                    c_chud_messaging_manager::get(player_index)->set_state_text_from_buffer(state_message_buffer, NONE, NONE, c_chud_messaging_manager::_chud_state_text_bottom_state);
                }
                else
                {
                    c_chud_messaging_manager::get(player_index)->set_state_text_from_buffer(L"", NONE, NONE, c_chud_messaging_manager::_chud_state_text_bottom_state);
                }
            }

            if (chud_debug_messages)
            {
                if (game_time_get() % 21 == 0)
                {
                    chud_debug_message_counter++;
                    switch (chud_debug_message_counter % 3)
                    {
                    case 0:
                        chud_messaging_post(player_index, L"This is a Test", _chud_message_context_self);
                        if (game_medal_definition_get_count() > 3)
                        {
                            chud_messaging_post_medal(player_index, game_medal_definition_get(3)->name);
                        }
                        break;
                    case 1:
                        chud_messaging_post(player_index, L"Faith is not a Fact", _chud_message_context_enemy);
                        if (game_medal_definition_get_count() > 5)
                        {
                            chud_messaging_post_medal(player_index, game_medal_definition_get(5)->name);
                        }
                        break;
                    case 2:
                        chud_messaging_post(player_index, L"Kaw-ka-KAW", _chud_message_context_neutral);
                        if (game_medal_definition_get_count() > 7)
                        {
                            chud_messaging_post_medal(player_index, game_medal_definition_get(7)->name);
                        }
                        break;
                    default:
                        break;
                    }
                }

                if (!right_message_posted)
                {
                    c_chud_messaging_manager::get(player_index)->set_state_text_from_buffer(L"State Message Right", NONE, NONE, c_chud_messaging_manager::_chud_state_text_right);
                }
                if (!left_message_posted)
                {
                    c_chud_messaging_manager::get(player_index)->set_state_text_from_buffer(L"State Message Left", NONE, NONE, c_chud_messaging_manager::_chud_state_text_left);
                }
                c_chud_messaging_manager::get(player_index)->set_state_text_from_buffer(L"Bottom Message (State)", NONE, NONE, c_chud_messaging_manager::_chud_state_text_bottom_state);
                c_chud_messaging_manager::get(player_index)->set_state_text_from_buffer(L"Bottom Message (Primary)", NONE, NONE, c_chud_messaging_manager::_chud_state_text_bottom_primary);
            }
        }
    }
}

void chud_set_state_text_from_buffer(long player_index, wchar_t const * buffer, long new_state_sound_index, c_chud_messaging_manager::e_chud_state_text_placement placement)
{
    c_chud_messaging_manager::get(player_index)->set_state_text_from_buffer(buffer, NONE, new_state_sound_index, placement);
}

void chud_set_state_text(long player_index, long string_id, long new_state_sound_index, c_chud_messaging_manager::e_chud_state_text_placement placement)
{
    c_static_wchar_string<256> buffer;
    chud_get_string_for_player(player_index, string_id, &buffer);
    chud_set_state_text_from_buffer(player_index, buffer.get_string(), new_state_sound_index, placement);
}

void chud_post_directive_response(long player_index)
{
    if (player_index != NONE && player_mapping_get_first_output_user(player_index) != NONE)
    {
        s_player_action_context const * context = player_control_get_action_context(player_mapping_get_first_output_user(player_index));
        s_player_interaction const * directive_interaction = &context->directive_interaction;
        long target_object = NONE;
        bool valid_directive = true;
        long fire_team_index = ai_player_get_fire_team_index(player_index);
        chud_set_state_text(player_index, 0, NONE, c_chud_messaging_manager::_chud_state_text_directive);
        if (fire_team_index == NONE || !fire_team_contains_alive_actors(fire_team_index) || !g_player_can_issue_fireteam_directives)
        {
            valid_directive = false;
        }
        if (valid_directive)
        {
            target_object = directive_interaction->object_index;
            switch (directive_interaction->type)
            {
            case _player_interaction_none:
                fire_teams_debug_add_status_line("Directive interaction: none");
                break;
            case _player_interaction_enter_vehicle:
                if (player_interaction_exists(player_index, _object_type_mask_unit, directive_interaction))
                {
                    chud_set_state_text(player_index, 0x2064E, NONE, c_chud_messaging_manager::_chud_state_text_directive);
                }
                break;
            case _player_interaction_pick_up_weapon:
            case _player_interaction_pick_up_multiplayer_weapon:
                if (player_interaction_exists(player_index, _object_type_mask_weapon, directive_interaction))
                {
                    chud_set_state_text(player_index, 0x20651, NONE, c_chud_messaging_manager::_chud_state_text_directive);
                }
                break;
            case _player_interaction_touch_device:
                if (player_interaction_exists(player_index, FLAG(_object_type_control), directive_interaction))
                {
                    chud_set_state_text(player_index, 0x20652, NONE, c_chud_messaging_manager::_chud_state_text_directive);
                }
                break;
            default:
                fire_teams_debug_add_status_line("Directive interaction: unknown");
                break;
            }
        }
        if (fire_team_index != NONE)
        {
            fire_team_datum * fire_team = DATUM_GET(fire_team_data, fire_team_datum, fire_team_index);
            fire_team->next_directive_target_object_index = target_object;
        }
    }
}

bool chud_weapon_state_is_depleted(weapon_interface_state const * state)
{
    bool is_depleted = false;
    if (state->magazine_count > 0 && state->rounds_loaded_maximum != 0u && state->rounds_loaded == 0u && state->rounds_inventory == 0u)
    {
        is_depleted = true;
    }
    if (state->battery == 0.0f)
    {
        is_depleted = true;
    }
    return is_depleted;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
