#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_traits.cpp"
#define STRING_TABLE_H_INCLUDE_PATH "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\string_table.h"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_traits.h"

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

static long const k_megalo_name_string_id = 312;
static long const k_megalo_description_string_id = 312;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_game_engine_custom_variant::initialize(void)
{
    c_game_engine_base_variant::initialize();
    get_miscellaneous_options_writeable()->set_round_reset_setting(c_game_engine_miscellaneous_options::_reset_everything);
    m_encoding_version = k_megalo_encoding_version;
    m_player_rating_parameters.initialize_to_default();
    m_map_permissions.initialize();
    m_score_to_win_round = 0;
    m_fire_teams_enabled = false;
    m_symmetric_gametype = true;
    memset(&player_trait_options, 0, sizeof(player_trait_options));
    memset(&user_defined_options, 0, sizeof(user_defined_options));
    m_string_table.initialize();
    m_base_name_string_index = NONE;
    m_engine_name.initialize();
    m_engine_description.initialize();
    m_category_name.initialize();
    m_engine_icon_index = NONE;
    m_category_index = NONE;
    user_defined_option_values.set_all(NONE);
    m_game_engine.initialize();
}

void c_game_engine_custom_variant::validate(void)
{
    c_game_engine_base_variant::validate();
    if (!is_valid())
    {
        generate_event(_event_error, "megalogamengine:variant was not valid, nuking...");
        initialize();
    }
}

bool c_game_engine_custom_variant::is_valid(void) const
{
    bool valid = true;
    valid = valid && m_encoding_version == k_megalo_encoding_version;
    if (valid)
    {
        valid = valid && m_string_table.is_valid();
        valid = valid && (m_base_name_string_index == NONE || VALID_INDEX(m_base_name_string_index, m_string_table.count()));
        valid = valid && m_engine_name.is_valid();
        valid = valid && m_engine_description.is_valid();
        valid = valid && m_category_name.is_valid();
        valid = valid && (m_engine_icon_index == NONE || VALID_INDEX(m_engine_icon_index, k_maximum_megalo_engine_icons));
        valid = valid && (m_category_index == NONE || VALID_INDEX(m_category_index, k_maximum_megalo_engine_categories));
        valid = valid && m_player_rating_parameters.is_valid();
        valid = valid && m_map_permissions.is_valid();
        if (valid)
        {
            valid = VALID_COUNT(player_trait_options.count(), k_maximum_player_trait_options);
            for (long index = 0; valid && index < player_trait_options.count(); index++)
            {
                valid = player_trait_options.get(index)->is_valid();
            }
        }
        if (valid)
        {
            valid = VALID_COUNT(user_defined_options.count(), k_maximum_user_defined_options);
            for (long index = 0; valid && index < user_defined_options.count(); index++)
            {
                valid = user_defined_options.get(index)->is_valid();
            }
        }
        if (valid)
        {
            for (long index = 0; valid && index < user_defined_options.count(); index++)
            {
                valid = user_defined_options[index].value_or_index_is_valid(user_defined_option_values[index]);
            }
        }
        valid = valid && m_game_engine.is_valid();
    }
    return valid;
}

void c_game_engine_custom_variant::copy_label_strings_from(c_game_engine_custom_variant const * other)
{
    for (long index = 0; index < other->m_game_engine.m_object_filters.count(); index++)
    {
        c_object_filter const * object_filter = &other->m_game_engine.m_object_filters[index];
        long label_string_index = object_filter->get_label_string_index();
        if (label_string_index != NONE)
        {
            long new_label_string_index = m_string_table.add(other->get_string(label_string_index));
            m_game_engine.m_object_filters.push_back(*object_filter);
            m_game_engine.m_object_filters.get_top()->set_label_string_index(new_label_string_index);
        }
    }
    m_metadata = other->m_metadata;
    m_game_engine.m_object_types_used = other->m_game_engine.m_object_types_used;
}

bool c_game_engine_custom_variant::allowed_on_default_map(e_map_id map_id) const
{
    return m_map_permissions.is_default_map_allowed(map_id);
}

bool c_game_engine_custom_variant::get_rules_are_symmetric(void) const
{
    return get_custom_game_engine_globals()->symmetric;
}

long c_game_engine_custom_variant::get_user_defined_option_value(long user_defined_option_index) const
{
    long value;
    s_user_defined_option const * user_defined_option = get_user_defined_option(user_defined_option_index);
    if (user_defined_option->is_ranged_option)
    {
        value = user_defined_option_values[user_defined_option_index];
    }
    else
    {
        value = user_defined_option->values[user_defined_option_values[user_defined_option_index]].value;
    }
    return value;
}

s_user_defined_option const * c_game_engine_custom_variant::get_user_defined_option(long user_defined_option_index) const
{
    return user_defined_options.get(user_defined_option_index);
}

void c_game_engine_custom_variant::set_user_defined_option_value_index(long user_defined_option_index, long user_defined_option_value_index)
{
    s_user_defined_option const * user_defined_option = get_user_defined_option(user_defined_option_index);
#line 243
    assert_tag_debug_untracked_jul_11_2011(243, !user_defined_option->is_ranged_option);
    assert_tag_debug_untracked_jul_11_2011(244, VALID_INDEX(user_defined_option_value_index, user_defined_option->values.count()));
    user_defined_option_values[user_defined_option_index] = static_cast<short>(user_defined_option_value_index);
}

s_user_defined_option * c_game_engine_custom_variant::get_user_defined_option(long user_defined_option_index)
{
    return user_defined_options.get(user_defined_option_index);
}

void c_game_engine_custom_variant::set_user_defined_option_value(long user_defined_option_index, long value)
{
    s_user_defined_option const * user_defined_option = get_user_defined_option(user_defined_option_index);
#line 257
    assert_tag_debug_untracked_jul_11_2011(257, user_defined_option->is_ranged_option);
    assert_tag_debug_untracked_jul_11_2011(258, value>=user_defined_option->values[0].value);
    assert_tag_debug_untracked_jul_11_2011(259, value<=user_defined_option->values[1].value);
    user_defined_option_values[user_defined_option_index] = static_cast<short>(value);
}

long c_game_engine_custom_variant::get_game_engine_name_string_id(void) const
{
    return k_megalo_name_string_id;
}

long c_game_engine_custom_variant::get_game_engine_default_description_string_id(void) const
{
    return k_megalo_description_string_id;
}

long c_game_engine_custom_variant::get_string_offset(long string_index) const
{
    return get_string_offset_safe(&m_string_table, string_index);
}

utf8 const * c_game_engine_custom_variant::get_string(long string_index) const
{
    return get_string_safe(&m_string_table, string_index);
}

utf8 const * c_game_engine_custom_variant::get_engine_base_name(void) const
{
    return get_string_safe(&m_string_table, m_base_name_string_index);
}

utf8 const * c_game_engine_custom_variant::get_engine_name(void) const
{
    if (m_engine_name.count() == 1)
    {
        return get_string_safe(&m_engine_name, 0);
    }
    else
    {
        return get_engine_base_name();
    }
}

utf8 const * c_game_engine_custom_variant::get_engine_description(void) const
{
    return get_string_safe(&m_engine_description, 0);
}

utf8 const * c_game_engine_custom_variant::get_category_name(void) const
{
    return get_string_safe(&m_category_name, 0);
}

unsigned long megalo_get_current_encoding_version(void)
{
    return k_megalo_encoding_version;
}

void c_game_engine_custom_variant::encode(c_bitstream * packet) const
{
#line 370
    assert_tag_debug_untracked_jul_11_2011(370, is_valid());
    packet->write_signed_integer("encoding-version", m_encoding_version, 32);
    packet->write_signed_integer("version", version_get_build_number(), 32);
    c_game_engine_base_variant::encode(packet);
    packet->write_integer("player-trait-count", player_trait_options.count(), BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_player_trait_options + 1));
    for (long index = 0; index < player_trait_options.count(); index++)
    {
        player_trait_options[index].encode(packet);
    }
    packet->write_integer("user-defined-option-count", user_defined_options.count(), BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_user_defined_options + 1));
    for (long index = 0; index < user_defined_options.count(); index++)
    {
        user_defined_options[index].encode(packet);
        if (user_defined_options[index].is_ranged_option)
        {
            packet->write_signed_integer("user-defined-option-value", user_defined_option_values[index], k_user_defined_option_value_bits);
        }
        else
        {
            packet->write_integer("user-defined-option-value-index", user_defined_option_values[index], BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_user_defined_option_values));
        }
    }
    m_string_table.encode(packet);
    packet->write_index<k_maximum_megalo_strings>("base-name-string-index", m_base_name_string_index);
    m_engine_name.encode(packet);
    m_engine_description.encode(packet);
    m_category_name.encode(packet);
    packet->write_index<k_maximum_megalo_engine_icons>("engine-icon-index", m_engine_icon_index);
    packet->write_index<k_maximum_megalo_engine_categories>("engine-category", m_category_index);
    m_map_permissions.encode(packet);
    m_player_rating_parameters.encode(packet);
    packet->write_integer("score-to-win-round", m_score_to_win_round, SHORT_BITS);
    packet->write_bool("fire-teams-enabled", m_fire_teams_enabled);
    packet->write_bool("symmetric-gametype", m_symmetric_gametype);
    packet->write_big_flags("base-variant-parameters-locked", &m_base_variant_parameters_locked);
    packet->write_big_flags("base-variant-parameters-hidden", &m_base_variant_parameters_hidden);
    packet->write_big_flags("user-defined-options-locked", &m_user_defined_options_locked);
    packet->write_big_flags("user-defined-options-hidden", &m_user_defined_options_hidden);
    m_game_engine.encode(packet);
}

void c_game_engine_custom_variant::decode(c_bitstream * packet)
{
    m_encoding_version = packet->read_signed_integer("encoding-version", 32);
    if (m_encoding_version != k_megalo_encoding_version)
    {
        generate_event(_event_error, "megalogamengine:file encoding version %i doesn't match game encoding version %i", m_encoding_version, k_megalo_encoding_version);
    }
    else
    {
        long file_version = packet->read_signed_integer("version", 32);
        long program_version = version_get_build_number();
        if (file_version != -1 && program_version != -1 && file_version != program_version)
        {
            generate_event(_event_error, "megalogamengine:file version %i and program version %i don't match", file_version, program_version);
            generate_event(_event_error, "the mglo script may work, or it may behave oddly and/or crash.  You have been warned.");
        }
        {
            c_game_engine_base_variant::decode(packet);
            long player_trait_count = packet->read_integer("player-trait-count", BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_player_trait_options + 1));
            for (long index = 0; index < player_trait_count; index++)
            {
                player_trait_options.push();
                player_trait_options.get_top()->decode(packet);
            }
            long user_defined_option_count = packet->read_integer("user-defined-option-count", BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_user_defined_options + 1));
            for (long index = 0; index < user_defined_option_count; index++)
            {
                user_defined_options.push();
                user_defined_options.get_top()->decode(packet);
                if (user_defined_options.get_top()->is_ranged_option)
                {
                    user_defined_option_values[index] = static_cast<short>(packet->read_signed_integer("user-defined-option-value", k_user_defined_option_value_bits));
                }
                else
                {
                    user_defined_option_values[index] = static_cast<short>(packet->read_integer("user-defined-option-value-index", BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_user_defined_option_values)));
                }
            }
            m_string_table.decode(packet);
            m_base_name_string_index = packet->read_index<k_maximum_megalo_strings>("base-name-string-index");
            m_engine_name.decode(packet);
            m_engine_description.decode(packet);
            m_category_name.decode(packet);
            m_engine_icon_index = packet->read_index<k_maximum_megalo_engine_icons>("engine-icon-index");
            m_category_index = packet->read_index<k_maximum_megalo_engine_categories>("engine-category");
            m_map_permissions.decode(packet);
            m_player_rating_parameters.decode(packet);
            m_score_to_win_round = static_cast<unsigned short>(packet->read_integer("score-to-win-round", SHORT_BITS));
            m_fire_teams_enabled = packet->read_bool("fire-teams-enabled");
            m_symmetric_gametype = packet->read_bool("symmetric-gametype");
            packet->read_big_flags("base-variant-parameters-locked", &m_base_variant_parameters_locked);
            packet->read_big_flags("base-variant-parameters-hidden", &m_base_variant_parameters_hidden);
            packet->read_big_flags("user-defined-options-locked", &m_user_defined_options_locked);
            packet->read_big_flags("user-defined-options-hidden", &m_user_defined_options_hidden);
            m_game_engine.decode(packet);
        }
    }
}

/* ---------- private code */
