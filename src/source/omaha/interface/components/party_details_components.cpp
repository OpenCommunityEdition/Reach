/* ---------- headers */

#include "omaha\interface\components\party_details_components.h"

#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\language.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\user_interface_network_search.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\levels.h"
#include "omaha\math\color_math.h"
#include "omaha\networking\logic\network_active_roster.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

enum
{
    k_party_details_pipe_component_type_name = 0x001000E0,
    k_party_details_pipe_writer_component_type_name = 0x001000E1,
    k_party_details_data_component_type_name = 0x001000DF,
    k_party_details_component_category = 9
};

/* ---------- definitions */

/* ---------- prototypes */

bool compare_players_sort(void const * player_a_pointer, void const * player_b_pointer, void const * context);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_party_details_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    k_party_details_pipe_component_type_name,
    k_party_details_component_category,
    cui_component_create<c_party_details_pipe_component>,
    cui_component_clone<c_party_details_pipe_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_party_details_pipe_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_component>::get_instance(),
    NULL,
    0);

static s_cui_object_property_table_entry g_party_details_data_component_properties[] =
{
    {
        { 0x000E0675, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_party_details_data_component,
            bool,
            &c_party_details_data_component::is_valid>,
        NULL
    },
    {
        { 0x000E04A2, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            long,
            &c_party_details_data_component::try_get_by_out_pointer<long, &c_party_details_data_component::get_player_count> >,
        NULL
    },
    {
        { 0x000E04CF, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_party_details_data_component,
            &c_party_details_data_component::get_player_count>,
        cui_get_array_property_element_by_return_value<
            c_party_details_data_component,
            wchar_t const *,
            &c_party_details_data_component::get_player_count,
            &c_party_details_data_component::get_player_name>,
        NULL
    },
    {
        { 0x000E04A8, _cui_property_type_emblem_info, 2, NULL },
        cui_object_component_get_property_element_count<
            c_party_details_data_component,
            &c_party_details_data_component::get_player_count>,
        cui_get_array_property_element_by_return_value<
            c_party_details_data_component,
            s_emblem_info const &,
            &c_party_details_data_component::get_player_count,
            &c_party_details_data_component::get_player_emblem_info>,
        NULL
    },
    {
        { 0x000E0495, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<
            c_party_details_data_component,
            &c_party_details_data_component::get_player_count>,
        cui_get_array_property_element_by_return_value<
            c_party_details_data_component,
            argb_color,
            &c_party_details_data_component::get_player_count,
            &c_party_details_data_component::get_player_bitmap_tint_color>,
        NULL
    },
    {
        { 0x000E04FA, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<
            c_party_details_data_component,
            &c_party_details_data_component::get_player_count>,
        cui_get_array_property_element_by_return_value<
            c_party_details_data_component,
            argb_color,
            &c_party_details_data_component::get_player_count,
            &c_party_details_data_component::get_player_text_tint_color>,
        NULL
    },
    {
        { 0x000E02A1, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_party_details_data_component,
            wchar_t const *,
            &c_party_details_data_component::get_game_variant_name>,
        NULL
    },
    {
        { 0x000E02A8, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_party_details_data_component,
            wchar_t const *,
            &c_party_details_data_component::get_map_variant_name>,
        NULL
    },
    {
        { 0x000E02B5, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_party_details_data_component,
            wchar_t const *,
            &c_party_details_data_component::get_film_name>,
        NULL
    },
    {
        { 0x000E02B1, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_party_details_data_component,
            wchar_t const *,
            &c_party_details_data_component::get_playlist_name>,
        NULL
    },
    {
        { 0x000E02A7, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_party_details_data_component,
            wchar_t const *,
            &c_party_details_data_component::get_map_name>,
        NULL
    },
    {
        { 0x000E02AB, _cui_property_type_long, 2, &g_network_game_privacy_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            c_enum<e_network_game_privacy, unsigned char, 0, k_network_game_privacy_count>,
            &c_party_details_data_component::try_get_by_out_pointer<
                c_enum<e_network_game_privacy, unsigned char, 0, k_network_game_privacy_count>,
                &c_party_details_data_component::get_network_game_privacy> >,
        NULL
    },
    {
        { 0x000E02A2, _cui_property_type_long, 2, &g_gui_game_mode_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count>,
            &c_party_details_data_component::try_get_by_out_pointer<
                c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count>,
                &c_party_details_data_component::get_activity> >,
        NULL
    },
    {
        { 0x000E02B6, _cui_property_type_long, 2, &g_session_game_mode_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            c_enum<e_session_game_mode, unsigned char, 0, 5>,
            &c_party_details_data_component::try_get_by_out_pointer<
                c_enum<e_session_game_mode, unsigned char, 0, 5>,
                &c_party_details_data_component::get_session_game_mode> >,
        NULL
    },
    {
        { 0x000E02AC, _cui_property_type_long, 2, &g_network_game_type_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            c_enum<e_network_game_type, unsigned char, 0, k_network_game_type_count>,
            &c_party_details_data_component::try_get_by_out_pointer<
                c_enum<e_network_game_type, unsigned char, 0, k_network_game_type_count>,
                &c_party_details_data_component::get_network_game_type> >,
        NULL
    },
    {
        { 0x000E02A0, _cui_property_type_long, 2, &g_game_engine_type_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            c_enum<e_game_engine_type, unsigned char, 0, k_game_engine_type_count, s_game_engine_type_string_resolver>,
            &c_party_details_data_component::try_get_by_out_pointer<
                c_enum<e_game_engine_type, unsigned char, 0, k_game_engine_type_count, s_game_engine_type_string_resolver>,
                &c_party_details_data_component::get_game_engine_type> >,
        NULL
    },
    {
        { 0x000E007A, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            long,
            &c_party_details_data_component::try_get_by_out_pointer<long, &c_party_details_data_component::get_campaign_id> >,
        NULL
    },
    {
        { 0x000E0071, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count>,
            &c_party_details_data_component::try_get_by_out_pointer<
                c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count>,
                &c_party_details_data_component::get_campaign_difficulty_level> >,
        NULL
    },
    {
        { 0x000E03CC, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            long,
            &c_party_details_data_component::try_get_by_out_pointer<long, &c_party_details_data_component::get_map_id> >,
        NULL
    },
    {
        { 0x000E02A3, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            bool,
            &c_party_details_data_component::try_get_by_out_pointer<bool, &c_party_details_data_component::get_has_teams> >,
        NULL
    },
    {
        { 0x000E02BB, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            short,
            &c_party_details_data_component::try_get_by_out_pointer<short, &c_party_details_data_component::get_target_score> >,
        NULL
    },
    {
        { 0x000E029F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            short,
            &c_party_details_data_component::try_get_by_out_pointer<short, &c_party_details_data_component::get_current_score> >,
        NULL
    },
    {
        { 0x000E02C1, _cui_property_type_long, 2, &g_game_engine_timer_type_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            long,
            &c_party_details_data_component::try_get_by_out_pointer<long, &c_party_details_data_component::get_game_engine_timer_type> >,
        NULL
    },
    {
        { 0x000E02BF, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_party_details_data_component,
            long,
            &c_party_details_data_component::try_get_by_out_pointer<long, &c_party_details_data_component::get_game_engine_timer_seconds> >,
        NULL
    }
};

static s_cui_object_property_table_entry g_party_details_pipe_writer_component_properties[] =
{
    {
        { 0x000E06BC, _cui_property_type_qword, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_party_details_pipe_writer_component,
            unsigned __int64,
            &c_party_details_pipe_writer_component::get_xuid>,
        cui_set_scalar_property_by_value<
            c_party_details_pipe_writer_component,
            unsigned __int64,
            &c_party_details_pipe_writer_component::set_xuid>
    },
    {
        { 0x000E04B4, _cui_property_type_player_identifier, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_party_details_pipe_writer_component,
            s_player_identifier const &,
            &c_party_details_pipe_writer_component::get_player_identifier>,
        cui_set_scalar_property_by_const_reference<
            c_party_details_pipe_writer_component,
            s_player_identifier,
            &c_party_details_pipe_writer_component::set_player_identifier>
    }
};

s_cui_component_description const c_cui_class_component_description<c_party_details_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_party_details_pipe_writer_component_type_name,
    k_party_details_component_category,
    cui_component_create<c_party_details_pipe_writer_component>,
    cui_component_clone<c_party_details_pipe_writer_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_party_details_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_party_details_pipe_writer_component_properties,
    NUMBEROF(g_party_details_pipe_writer_component_properties));

s_cui_component_description const c_cui_class_component_description<c_party_details_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_party_details_data_component_type_name,
    k_party_details_component_category,
    cui_component_create<c_party_details_data_component>,
    cui_component_clone<c_party_details_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_party_details_data_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_party_details_data_component_properties,
    NUMBEROF(g_party_details_data_component_properties));

/* ---------- public code */

c_party_details_pipe_component::c_party_details_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_party_details_pipe_component>::get(),
        c_cui_class_property_table<c_party_details_pipe_component>::get_instance())
{
}

c_cui_party_details_pipe::c_cui_party_details_pipe(void) :
    c_cui_screen_pipe(),
    m_parameters()
{
}

c_party_details_pipe_writer_component::c_party_details_pipe_writer_component(void) :
    c_party_details_pipe_client_component(
        c_cui_class_component_description<c_party_details_pipe_writer_component>::get(),
        c_cui_class_property_table<c_party_details_pipe_writer_component>::get_instance()),
    m_xuid(0)
{
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
}

c_party_details_data_component::c_party_details_data_component(void) :
    c_party_details_pipe_client_component(
        c_cui_class_component_description<c_party_details_data_component>::get(),
        c_cui_class_property_table<c_party_details_data_component>::get_instance()),
    m_parameters(),
    m_map_name(),
    m_playlist_name(),
    m_game_variant_name(),
    m_map_variant_name(),
    m_film_name()
{
}

argb_color c_party_details_data_component::get_player_bitmap_tint_color(long player_index) const
{
    s_network_session_status_data_player const & player = get_player(player_index);
    argb_color color = *global_real_argb_white;
    if (get_has_teams() &&
        (*reinterpret_cast<s_player_configuration const *>(player.m_pad_09 + (0x10 - 0x09))).host.team_index != _multiplayer_team_none)
    {
        cui_color_preset_get_team_bitmap_tint(
            NULL,
            (*reinterpret_cast<s_player_configuration const *>(player.m_pad_09 + (0x10 - 0x09))).host.team_index,
            &color);
    }
    else
    {
        cui_color_preset_get_player_bitmap_tint(
            (*reinterpret_cast<s_player_configuration const *>(player.m_pad_09 + (0x10 - 0x09))).client.appearance.change_color_index[0],
            &color);
    }
    return color;
}

argb_color c_party_details_data_component::get_player_text_tint_color(long player_index) const
{
    s_network_session_status_data_player const & player = get_player(player_index);
    argb_color tint_color = *global_real_argb_white;
    if (get_has_teams() &&
        (*reinterpret_cast<s_player_configuration const *>(player.m_pad_09 + (0x10 - 0x09))).host.team_index != _multiplayer_team_none)
    {
        cui_color_preset_get_team_text_tint(
            NULL,
            (*reinterpret_cast<s_player_configuration const *>(player.m_pad_09 + (0x10 - 0x09))).host.team_index,
            &tint_color);
    }
    else
    {
        cui_color_preset_get_player_text_tint(
            (*reinterpret_cast<s_player_configuration const *>(player.m_pad_09 + (0x10 - 0x09))).client.appearance.change_color_index[0],
            &tint_color);
    }
    return tint_color;
}

/* ---------- private code */

c_cui_screen_pipe * c_party_details_pipe_component::do_create_pipe(void)
{
#line 463 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\party_details_components.cpp"
    return new(__FILE__, 463, _ui_allocation_marker) c_cui_party_details_pipe();
}

c_party_details_pipe_client_component::c_party_details_pipe_client_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_screen_pipe_client_component(description, property_table)
{
}

void c_party_details_pipe_writer_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    c_cui_party_details_pipe * pipe = get_pipe();
    if (get_mode() == _cui_component_mode_running && pipe != NULL)
    {
        pipe->get_parameters().set_xuid(m_xuid);
        pipe->get_parameters().set_player_identifier(m_player_identifier);
    }
}

void c_party_details_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    c_cui_party_details_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        e_network_session_class session_class = user_interface_squad_get_session_class();

        m_map_name.clear();
        m_playlist_name.clear();
        m_game_variant_name.clear();
        m_map_variant_name.clear();
        m_film_name.clear();

        if (!m_parameters.is_valid())
        {
            m_parameters = pipe->get_parameters();
        }

        if (session_class == _network_session_class_2)
        {
            unsigned __int64 xuid = m_parameters.get_xuid();
            long squad_index = user_interface_available_squads_find_by_player(&xuid, &m_parameters.get_player_identifier());
            if (squad_index != NONE)
            {
                s_network_session_status_data const * status_data = user_interface_available_squad_get_status(squad_index);
                if (status_data != NULL)
                {
                    m_parameters.set_network_session_status_data(*status_data);
                }
            }
        }
        else if (session_class == _network_session_class_xbox_live)
        {
            s_network_session_status_data const * status_data =
                network_active_roster_get_player_squad_status_by_xuid(m_parameters.get_xuid());
            if (status_data != NULL)
            {
                m_parameters.set_network_session_status_data(*status_data);
            }
        }

        if (m_parameters.is_valid())
        {
            e_map_id map_id = get_game_data().map_id;

            m_playlist_name.set_char(get_game_data().playlist_name.get_string());
            if (get_game_data().m_pad_14[0])
            {
                m_playlist_name.append(L"...");
            }

            m_game_variant_name.set(get_game_data().game_variant_name.get_string());
            if (get_game_data().m_pad_36[0])
            {
                m_game_variant_name.append(L"...");
            }

            m_map_variant_name.set(get_game_data().map_variant_name.get_string());
            if (get_game_data().m_pad_58)
            {
                m_map_variant_name.append(L"...");
            }

            if (map_id != _map_id_none)
            {
                s_level_datum level_datum;
                s_network_lsp_dlc_map dlc_map;
                if (levels_try_and_get_campaign_map(map_id, &level_datum) ||
                    levels_try_and_get_multiplayer_map(map_id, &level_datum) ||
                    levels_try_and_get_firefight_map(map_id, &level_datum))
                {
                    m_map_name.set(level_datum.name);
                }
                else if (network_lsp_dlc_get_map_data(map_id, &dlc_map))
                {
                    m_map_name.set(dlc_map.names[get_current_language()]);
                }
                else
                {
                    update_context->evaluate_string(this, 0x00000138, m_map_name.get_buffer(), 32);
                }
            }

            s_network_session_status_data_optional_game_details & optional_game_details = get_optional_game_details();
            m_film_name.set(optional_game_details.film_name.get_string());
            if (optional_game_details.film_name_truncated)
            {
                m_film_name.append(L"...");
            }

            if (optional_game_details.player_count != 0)
            {
                qsort_elements(
                    optional_game_details.players.get_elements(),
                    optional_game_details.player_count,
                    sizeof(s_network_session_status_data_player),
                    compare_players_sort,
                    &get_game_data());
            }
        }
    }
}

bool compare_players_sort(void const * player_a_pointer, void const * player_b_pointer, void const * context)
{
    s_network_session_status_data_player const * player_one =
        static_cast<s_network_session_status_data_player const *>(player_a_pointer);
    s_network_session_status_data_player const * player_two =
        static_cast<s_network_session_status_data_player const *>(player_b_pointer);
    s_network_session_status_game_data const * game_data =
        static_cast<s_network_session_status_game_data const *>(context);

    long result = 0;
    if (game_data->has_teams)
    {
        result =
            (*reinterpret_cast<s_player_configuration const *>(player_one->m_pad_09 + (0x10 - 0x09))).host.team_index -
            (*reinterpret_cast<s_player_configuration const *>(player_two->m_pad_09 + (0x10 - 0x09))).host.team_index;
    }

    if (result == 0)
    {
        result = ustrncmp(
            (*reinterpret_cast<s_player_configuration const *>(player_one->m_pad_09 + (0x10 - 0x09))).host.name,
            (*reinterpret_cast<s_player_configuration const *>(player_two->m_pad_09 + (0x10 - 0x09))).host.name,
            16);
    }

    return result > 0;
}
