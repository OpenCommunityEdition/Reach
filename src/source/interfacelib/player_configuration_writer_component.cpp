/* ---------- headers */

#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\player_configuration_writer_component.h"
#include "omaha\game\player_control.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_player_configuration_writer_component_type_name = 0x001000F1,
    k_player_configuration_writer_component_category = 9,

    k_player_configuration_property_configuration = 0x000E049D,
    k_player_configuration_property_emblem_info = 0x000E01FC,
    k_player_configuration_property_player_xuid = 0x000E0504,
    k_player_configuration_property_player_team = 0x000E04F5,
    k_player_configuration_property_player_grade = 0x000E04B1,
    k_player_configuration_property_player_sub_grade = 0x000E04F2,
    k_player_configuration_property_player_experience = 0x000E04AA,
    k_player_configuration_property_player_skill = 0x000E04E7,
    k_player_configuration_property_player_skill_to_display = 0x000E04E8,
    k_player_configuration_property_player_skill_update_weight = 0x000E04E9,
    k_player_configuration_property_player_registered_bungienet_user = 0x000E04DD,
    k_player_configuration_property_player_bungie_pro_member = 0x000E0496,
    k_player_configuration_property_player_bungie_staff = 0x000E0497,
    k_player_configuration_property_player_bungienet_user_community0 = 0x000E0498,
    k_player_configuration_property_player_bungienet_user_community1 = 0x000E0499,
    k_player_configuration_property_player_bungienet_user_community2 = 0x000E049A,
    k_player_configuration_property_player_model_flag_female = 0x000E04C1,
    k_player_configuration_property_player_model_choice = 0x000E04BE,
    k_player_configuration_property_player_model_spartan_helmet = 0x000E04C6,
    k_player_configuration_property_player_model_spartan_left_shoulder = 0x000E04C7,
    k_player_configuration_property_player_model_spartan_right_shoulder = 0x000E04C9,
    k_player_configuration_property_player_model_spartan_chest = 0x000E04C5,
    k_player_configuration_property_player_model_spartan_wrist = 0x000E04CB,
    k_player_configuration_property_player_model_spartan_utility = 0x000E04CA,
    k_player_configuration_property_player_model_elite = 0x000E04C0,
    k_player_configuration_property_player_model_spartan_paint_scheme = 0x000E04C8,
    k_player_configuration_property_player_model_spartan_armor_effect = 0x000E04C4,
    k_player_configuration_property_player_model_elite_armor_effect = 0x000E033D,
    k_player_configuration_property_player_model_spartan_firefight_voice = 0x000E068E,
    k_player_configuration_property_player_model_primary_color_index = 0x000E04C2,
    k_player_configuration_property_player_model_secondary_color_index = 0x000E04C3,
    k_player_configuration_property_player_model_tertiary_color_index = 0x000E04CC,
    k_player_configuration_property_player_name = 0x000E04CF,
    k_player_configuration_property_player_service_tag = 0x000E04E4,
    k_player_configuration_property_mu = 0x000E04EC,
    k_player_configuration_property_sigma = 0x000E04ED
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_configuration_writer_component_properties[] =
{
    {
        { k_player_configuration_property_configuration, _cui_property_type_player_configuration_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, s_player_configuration const *, &c_player_configuration_component_base::get_player_configuration>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, s_player_configuration const *, &c_player_configuration_component_base::set_player_configuration>
    },
    {
        { k_player_configuration_property_emblem_info, _cui_property_type_emblem_info, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, s_emblem_info, &c_player_configuration_component_base::get_emblem_info>,
        cui_set_scalar_property_by_const_reference<c_player_configuration_component_base, s_emblem_info, &c_player_configuration_component_base::set_emblem_info>
    },
    {
        { k_player_configuration_property_player_xuid, _cui_property_type_qword, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, unsigned __int64, &c_player_configuration_component_base::get_player_xuid>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, unsigned __int64, &c_player_configuration_component_base::set_player_xuid>
    },
    {
        { k_player_configuration_property_player_team, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum>, &c_player_configuration_component_base::get_player_team>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum>, &c_player_configuration_component_base::set_player_team>
    },
    {
        { k_player_configuration_property_player_grade, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum<e_player_grade, char, k_player_grade_none, 21>, &c_player_configuration_component_base::get_player_grade>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, c_enum<e_player_grade, char, k_player_grade_none, 21>, &c_player_configuration_component_base::set_player_grade>
    },
    {
        { k_player_configuration_property_player_sub_grade, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count>, &c_player_configuration_component_base::get_player_sub_grade>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count>, &c_player_configuration_component_base::set_player_sub_grade>
    },
    {
        { k_player_configuration_property_player_experience, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_experience>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_experience>
    },
    {
        { k_player_configuration_property_player_skill, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_skill>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_skill>
    },
    {
        { k_player_configuration_property_player_skill_to_display, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_skill_to_display>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_skill_to_display>
    },
    {
        { k_player_configuration_property_player_skill_update_weight, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_skill_update_weight>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_skill_update_weight>
    },
    {
        { k_player_configuration_property_player_registered_bungienet_user, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::is_player_registered_bungienet_user>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::set_player_registered_bungienet_user>
    },
    {
        { k_player_configuration_property_player_bungie_pro_member, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::is_player_bungie_pro_member>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::set_player_bungie_pro_member>
    },
    {
        { k_player_configuration_property_player_bungie_staff, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::is_player_bungie_staff>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::set_player_bungie_staff>
    },
    {
        { k_player_configuration_property_player_bungienet_user_community0, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_player_bungienet_user_community0>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::set_player_bungienet_user_community0>
    },
    {
        { k_player_configuration_property_player_bungienet_user_community1, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_player_bungienet_user_community1>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::set_player_bungienet_user_community1>
    },
    {
        { k_player_configuration_property_player_bungienet_user_community2, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_player_bungienet_user_community2>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::set_player_bungienet_user_community2>
    },
    {
        { k_player_configuration_property_player_model_flag_female, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::get_player_model_flag_female>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, bool, &c_player_configuration_component_base::set_player_model_flag_female>
    },
    {
        { k_player_configuration_property_player_model_choice, _cui_property_type_long, 1, &g_player_model_choice_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count>, &c_player_configuration_component_base::get_player_model_choice>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count>, &c_player_configuration_component_base::set_player_model_choice>
    },
    {
        { k_player_configuration_property_player_model_spartan_helmet, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_helmet>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_spartan_helmet>
    },
    {
        { k_player_configuration_property_player_model_spartan_left_shoulder, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_left_shoulder>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_spartan_left_shoulder>
    },
    {
        { k_player_configuration_property_player_model_spartan_right_shoulder, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_right_shoulder>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_spartan_right_shoulder>
    },
    {
        { k_player_configuration_property_player_model_spartan_chest, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_chest>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_spartan_chest>
    },
    {
        { k_player_configuration_property_player_model_spartan_wrist, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_wrist>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_spartan_wrist>
    },
    {
        { k_player_configuration_property_player_model_spartan_utility, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_utility>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_spartan_utility>
    },
    {
        { k_player_configuration_property_player_model_elite, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_elite>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_elite>
    },
    {
        { k_player_configuration_property_player_model_spartan_paint_scheme, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_paint_scheme>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_spartan_paint_scheme>
    },
    {
        { k_player_configuration_property_player_model_spartan_armor_effect, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_armor_effect>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_spartan_armor_effect>
    },
    {
        { k_player_configuration_property_player_model_elite_armor_effect, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_elite_armor_effect>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_elite_armor_effect>
    },
    {
        { k_player_configuration_property_player_model_spartan_firefight_voice, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_player_model_spartan_firefight_voice>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_player_model_spartan_firefight_voice>
    },
    {
        { k_player_configuration_property_player_model_primary_color_index, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count>, &c_player_configuration_component_base::get_player_model_primary_color_index>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count>, &c_player_configuration_component_base::set_player_model_primary_color_index>
    },
    {
        { k_player_configuration_property_player_model_secondary_color_index, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count>, &c_player_configuration_component_base::get_player_model_secondary_color_index>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count>, &c_player_configuration_component_base::set_player_model_secondary_color_index>
    },
    {
        { k_player_configuration_property_player_model_tertiary_color_index, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count>, &c_player_configuration_component_base::get_player_model_tertiary_color_index>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count>, &c_player_configuration_component_base::set_player_model_tertiary_color_index>
    },
    {
        { k_player_configuration_property_player_name, _cui_property_type_const_wchar_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, wchar_t const *, &c_player_configuration_component_base::get_player_name>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, wchar_t const *, &c_player_configuration_component_base::set_player_name>
    },
    {
        { k_player_configuration_property_player_service_tag, _cui_property_type_const_wchar_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, wchar_t const *, &c_player_configuration_component_base::get_player_service_tag>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, wchar_t const *, &c_player_configuration_component_base::set_player_service_tag>
    },
    {
        { k_player_configuration_property_mu, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_mu>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_mu>
    },
    {
        { k_player_configuration_property_sigma, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::get_sigma>,
        cui_set_scalar_property_by_value<c_player_configuration_component_base, long, &c_player_configuration_component_base::set_sigma>
    }
};

s_cui_component_description const c_cui_class_component_description<c_player_configuration_writer_component>::g_instance =
{
    NULL,
    k_player_configuration_writer_component_type_name,
    k_player_configuration_writer_component_category,
    cui_component_create<c_player_configuration_writer_component>,
    cui_component_clone<c_player_configuration_writer_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_configuration_writer_component>::g_instance(
    g_player_configuration_writer_component_properties,
    sizeof(g_player_configuration_writer_component_properties) / sizeof(g_player_configuration_writer_component_properties[0]));

/* ---------- public code */

c_player_configuration_writer_component::c_player_configuration_writer_component(void) :
    c_player_configuration_component_base(
        c_cui_class_component_description<c_player_configuration_writer_component>::get(),
        c_cui_class_property_table<c_player_configuration_writer_component>::get_instance())
{
}

/* ---------- private code */
