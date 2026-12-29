/* ---------- headers */

#include "interfacelib\player_configuration_component_base.h"

#include <string.h>
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_player_model_customization_spartan_helmet = 0,
    k_player_model_customization_spartan_left_shoulder = 1,
    k_player_model_customization_spartan_right_shoulder = 2,
    k_player_model_customization_spartan_chest = 3,
    k_player_model_customization_spartan_wrist = 4,
    k_player_model_customization_spartan_utility = 5,
    k_player_model_customization_spartan_paint_scheme = 6,
    k_player_model_customization_elite = 7,

    k_player_non_model_customization_spartan_armor_effect = 0,
    k_player_non_model_customization_elite_armor_effect = 1,
    k_player_non_model_customization_spartan_firefight_voice = 2,

    k_player_model_choice_spartan_string_id = 0x000000F8,
    k_player_model_choice_elite_string_id = 0x000000F9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_player_configuration_component_base::c_player_configuration_component_base(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table)
{
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

s_player_configuration const * c_player_configuration_component_base::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_player_configuration_component_base::set_player_configuration(s_player_configuration const * configuration)
{
    if (configuration != NULL)
    {
        memcpy(&m_player_configuration, configuration, sizeof(m_player_configuration));
    }
}

s_emblem_info c_player_configuration_component_base::get_emblem_info(void) const
{
    return m_player_configuration.client.appearance.emblem_info;
}

void c_player_configuration_component_base::set_emblem_info(s_emblem_info const & emblem_info)
{
    memcpy(&m_player_configuration.client.appearance.emblem_info, &emblem_info, sizeof(emblem_info));
}

unsigned __int64 c_player_configuration_component_base::get_player_xuid(void) const
{
    return m_player_configuration.client.player_xuid;
}

void c_player_configuration_component_base::set_player_xuid(unsigned __int64 xuid)
{
    m_player_configuration.client.player_xuid = xuid;
}

c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> c_player_configuration_component_base::get_player_team(void) const
{
    return m_player_configuration.host.team_index;
}

void c_player_configuration_component_base::set_player_team(c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> team)
{
    m_player_configuration.host.team_index = team;
}

c_enum<e_player_grade, char, k_player_grade_none, 21> c_player_configuration_component_base::get_player_grade(void) const
{
    return m_player_configuration.client.player_grade;
}

void c_player_configuration_component_base::set_player_grade(c_enum<e_player_grade, char, k_player_grade_none, 21> grade)
{
    m_player_configuration.client.player_grade = grade;
}

c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count> c_player_configuration_component_base::get_player_sub_grade(void) const
{
    return m_player_configuration.client.player_sub_grade;
}

void c_player_configuration_component_base::set_player_sub_grade(c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count> sub_grade)
{
    m_player_configuration.client.player_sub_grade = sub_grade;
}

long c_player_configuration_component_base::get_player_experience(void) const
{
    return 0;
}

void c_player_configuration_component_base::set_player_experience(long experience)
{
    (void)experience;
}

long c_player_configuration_component_base::get_player_skill(void) const
{
    unsigned char const * stats = m_player_configuration.host.m_data + 2;
    long skill = -1;
    if (*stats != 0)
    {
        skill = *reinterpret_cast<long const *>(stats + 4);
    }
    return skill;
}

void c_player_configuration_component_base::set_player_skill(long skill)
{
    m_player_configuration.host.skill_level = skill;
}

long c_player_configuration_component_base::get_player_skill_to_display(void) const
{
    return get_player_skill();
}

void c_player_configuration_component_base::set_player_skill_to_display(long skill_to_display)
{
    (void)skill_to_display;
}

long c_player_configuration_component_base::get_player_skill_update_weight(void) const
{
    unsigned char const * stats = m_player_configuration.host.m_data + 2;
    long result = -1;
    if (*stats != 0)
    {
        result = *reinterpret_cast<long const *>(stats + 8);
    }
    return result;
}

void c_player_configuration_component_base::set_player_skill_update_weight(long skill_update_weight)
{
    *reinterpret_cast<long *>(m_player_configuration.host.m_pad_2C) = skill_update_weight;
}

bool c_player_configuration_component_base::is_player_registered_bungienet_user(void) const
{
    return m_player_configuration.client.bungienet_user_flags.test(_bungienet_user_registered_bit);
}

void c_player_configuration_component_base::set_player_registered_bungienet_user(bool registered)
{
    m_player_configuration.client.bungienet_user_flags.set(_bungienet_user_registered_bit, registered);
}

bool c_player_configuration_component_base::is_player_bungie_pro_member(void) const
{
    return m_player_configuration.client.bungienet_user_flags.test(_bungienet_user_pro_member_bit);
}

void c_player_configuration_component_base::set_player_bungie_pro_member(bool member)
{
    m_player_configuration.client.bungienet_user_flags.set(_bungienet_user_pro_member_bit, member);
}

bool c_player_configuration_component_base::is_player_bungie_staff(void) const
{
    return m_player_configuration.client.bungienet_user_flags.test(_bungienet_user_staff_bit);
}

void c_player_configuration_component_base::set_player_bungie_staff(bool staff)
{
    m_player_configuration.client.bungienet_user_flags.set(_bungienet_user_staff_bit, staff);
}

long c_player_configuration_component_base::get_player_background_bitmap_frame(void) const
{
    return get_bungienet_user_background_bitmap_frame(
        static_cast<c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> const &>(
            m_player_configuration.client.bungienet_user_flags));
}

bool c_player_configuration_component_base::get_player_bungienet_user_community0(void) const
{
    return m_player_configuration.client.bungienet_user_flags.test(_bungienet_user_community0_bit);
}

void c_player_configuration_component_base::set_player_bungienet_user_community0(bool value)
{
    m_player_configuration.client.bungienet_user_flags.set(_bungienet_user_community0_bit, value);
}

bool c_player_configuration_component_base::get_player_bungienet_user_community1(void) const
{
    return m_player_configuration.client.bungienet_user_flags.test(_bungienet_user_community1_bit);
}

void c_player_configuration_component_base::set_player_bungienet_user_community1(bool value)
{
    m_player_configuration.client.bungienet_user_flags.set(_bungienet_user_community1_bit, value);
}

bool c_player_configuration_component_base::get_player_bungienet_user_community2(void) const
{
    return m_player_configuration.client.bungienet_user_flags.test(_bungienet_user_community2_bit);
}

void c_player_configuration_component_base::set_player_bungienet_user_community2(bool value)
{
    m_player_configuration.client.bungienet_user_flags.set(_bungienet_user_community2_bit, value);
}

bool c_player_configuration_component_base::is_live_account(void) const
{
    return m_player_configuration.client.flags.test(_is_silver_or_gold_live_bit);
}

bool c_player_configuration_component_base::is_live_enabled(void) const
{
    return m_player_configuration.client.flags.test(_is_online_enabled_bit);
}

bool c_player_configuration_component_base::is_guest_profile(void) const
{
    return is_live_account() && online_xuid_is_guest_account(m_player_configuration.client.player_xuid);
}

bool c_player_configuration_component_base::can_have_file_shares(void) const
{
    return is_live_account() && is_live_enabled() && !is_guest_profile();
}

bool c_player_configuration_component_base::get_player_model_flag_female(void) const
{
    return m_player_configuration.client.appearance.flags.test(_player_appearance_female_voice_bit);
}

void c_player_configuration_component_base::set_player_model_flag_female(bool female)
{
    m_player_configuration.client.appearance.flags.set(_player_appearance_female_voice_bit, female);
}

c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> c_player_configuration_component_base::get_player_model_choice(void) const
{
    return m_player_configuration.client.appearance.player_model_choice;
}

void c_player_configuration_component_base::set_player_model_choice(c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> choice)
{
    m_player_configuration.client.appearance.player_model_choice = choice;
}

c_cui_string_id c_player_configuration_component_base::get_player_model_choice_string(void) const
{
    long result = 0;
    switch (m_player_configuration.client.appearance.player_model_choice)
    {
    case _player_model_choice_spartan:
        result = k_player_model_choice_spartan_string_id;
        break;
    case _player_model_choice_elite:
        result = k_player_model_choice_elite_string_id;
        break;
    }
    return c_cui_string_id(result);
}

long c_player_configuration_component_base::get_player_model_spartan_helmet(void) const
{
    return m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_helmet];
}

void c_player_configuration_component_base::set_player_model_spartan_helmet(long value)
{
    m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_helmet] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_spartan_left_shoulder(void) const
{
    return m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_left_shoulder];
}

void c_player_configuration_component_base::set_player_model_spartan_left_shoulder(long value)
{
    m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_left_shoulder] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_spartan_right_shoulder(void) const
{
    return m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_right_shoulder];
}

void c_player_configuration_component_base::set_player_model_spartan_right_shoulder(long value)
{
    m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_right_shoulder] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_spartan_chest(void) const
{
    return m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_chest];
}

void c_player_configuration_component_base::set_player_model_spartan_chest(long value)
{
    m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_chest] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_spartan_wrist(void) const
{
    return m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_wrist];
}

void c_player_configuration_component_base::set_player_model_spartan_wrist(long value)
{
    m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_wrist] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_spartan_utility(void) const
{
    return m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_utility];
}

void c_player_configuration_component_base::set_player_model_spartan_utility(long value)
{
    m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_utility] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_elite(void) const
{
    return m_player_configuration.client.appearance.model_customization[k_player_model_customization_elite];
}

void c_player_configuration_component_base::set_player_model_elite(long value)
{
    m_player_configuration.client.appearance.model_customization[k_player_model_customization_elite] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_spartan_paint_scheme(void) const
{
    return m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_paint_scheme];
}

void c_player_configuration_component_base::set_player_model_spartan_paint_scheme(long value)
{
    m_player_configuration.client.appearance.model_customization[k_player_model_customization_spartan_paint_scheme] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_spartan_armor_effect(void) const
{
    return m_player_configuration.client.appearance.non_model_customization[k_player_non_model_customization_spartan_armor_effect];
}

void c_player_configuration_component_base::set_player_model_spartan_armor_effect(long value)
{
    m_player_configuration.client.appearance.non_model_customization[k_player_non_model_customization_spartan_armor_effect] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_elite_armor_effect(void) const
{
    return m_player_configuration.client.appearance.non_model_customization[k_player_non_model_customization_elite_armor_effect];
}

void c_player_configuration_component_base::set_player_model_elite_armor_effect(long value)
{
    m_player_configuration.client.appearance.non_model_customization[k_player_non_model_customization_elite_armor_effect] = static_cast<char>(value);
}

long c_player_configuration_component_base::get_player_model_spartan_firefight_voice(void) const
{
    return m_player_configuration.client.appearance.non_model_customization[k_player_non_model_customization_spartan_firefight_voice];
}

void c_player_configuration_component_base::set_player_model_spartan_firefight_voice(long value)
{
    m_player_configuration.client.appearance.non_model_customization[k_player_non_model_customization_spartan_firefight_voice] = static_cast<char>(value);
}

c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> c_player_configuration_component_base::get_player_model_primary_color_index(void) const
{
    return m_player_configuration.client.appearance.change_color_index[0];
}

void c_player_configuration_component_base::set_player_model_primary_color_index(c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> color_index)
{
    m_player_configuration.client.appearance.change_color_index[0] = color_index;
}

c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> c_player_configuration_component_base::get_player_model_secondary_color_index(void) const
{
    return m_player_configuration.client.appearance.change_color_index[1];
}

void c_player_configuration_component_base::set_player_model_secondary_color_index(c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> color_index)
{
    m_player_configuration.client.appearance.change_color_index[1] = color_index;
}

c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> c_player_configuration_component_base::get_player_model_tertiary_color_index(void) const
{
    return m_player_configuration.client.appearance.change_color_index[2];
}

void c_player_configuration_component_base::set_player_model_tertiary_color_index(c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> color_index)
{
    m_player_configuration.client.appearance.change_color_index[2] = color_index;
}

wchar_t const * c_player_configuration_component_base::get_player_name(void) const
{
    return m_player_configuration.host.name;
}

void c_player_configuration_component_base::set_player_name(wchar_t const * name)
{
    ustrnzcpy(m_player_configuration.host.name, name, NUMBEROF(m_player_configuration.host.name));
}

wchar_t const * c_player_configuration_component_base::get_player_service_tag(void) const
{
    return m_player_configuration.client.appearance.service_tag;
}

void c_player_configuration_component_base::set_player_service_tag(wchar_t const * service_tag)
{
    ustrnzcpy(m_player_configuration.client.appearance.service_tag, service_tag, NUMBEROF(m_player_configuration.client.appearance.service_tag));
}

long c_player_configuration_component_base::get_mu(void) const
{
    unsigned char const * stats = m_player_configuration.client.m_data_64 + 8;
    long value = -1;
    if (*stats != 0)
    {
        value = static_cast<long>(*reinterpret_cast<float const *>(stats + 4));
    }
    return value;
}

void c_player_configuration_component_base::set_mu(long mu)
{
    *reinterpret_cast<float *>(m_player_configuration.client.m_data_64 + 12) = static_cast<float>(mu);
}

long c_player_configuration_component_base::get_sigma(void) const
{
    unsigned char const * trueskill = m_player_configuration.client.m_data_64 + 8;
    long result = -1;
    if (*trueskill != 0)
    {
        result = static_cast<long>(*reinterpret_cast<float const *>(trueskill + 8));
    }
    return result;
}

void c_player_configuration_component_base::set_sigma(long sigma)
{
    *reinterpret_cast<float *>(m_player_configuration.client.m_data_64 + 16) = static_cast<float>(sigma);
}

/* ---------- private code */
