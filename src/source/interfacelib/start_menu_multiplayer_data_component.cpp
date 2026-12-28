/* ---------- headers */

#include "interfacelib\start_menu_multiplayer_data_component.h"

#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_time.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\main\levels.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

enum
{
    k_cui_component_type_start_menu_multiplayer_data = 0x00100147,
    k_cui_component_category_data = 9,
    k_cui_property_flag_read_only = 2,
};

enum
{
    k_start_menu_paused_string_id = 0x00000337,
    k_start_menu_unpaused_string_id = 0x0002013A,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_start_menu_multiplayer_data_properties[] =
{
    {
        { 0x000E044D, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            long,
            &c_start_menu_multiplayer_data_component::get_map_id>,
        NULL,
    },
    {
        { 0x000E044E, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            wchar_t const *,
            &c_start_menu_multiplayer_data_component::get_map_name>,
        NULL,
    },
    {
        { 0x000E044C, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            wchar_t const *,
            &c_start_menu_multiplayer_data_component::get_map_description>,
        NULL,
    },
    {
        { 0x000E027B, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            wchar_t const *,
            &c_start_menu_multiplayer_data_component::get_game_variant_base_name>,
        NULL,
    },
    {
        { 0x000E0284, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            wchar_t const *,
            &c_start_menu_multiplayer_data_component::get_game_variant_name>,
        NULL,
    },
    {
        { 0x000E044A, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            wchar_t const *,
            &c_start_menu_multiplayer_data_component::get_game_variant_description>,
        NULL,
    },
    {
        { 0x000E0281, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            long,
            &c_start_menu_multiplayer_data_component::get_game_variant_icon_index>,
        NULL,
    },
    {
        { 0x000E044B, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            wchar_t const *,
            &c_start_menu_multiplayer_data_component::get_game_variant_display_name>,
        NULL,
    },
    {
        { 0x000E027F, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            wchar_t const *,
            &c_start_menu_multiplayer_data_component::get_game_variant_display_description>,
        NULL,
    },
    {
        { 0x000E0451, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            wchar_t const *,
            &c_start_menu_multiplayer_data_component::get_map_variant_display_name>,
        NULL,
    },
    {
        { 0x000E0450, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            wchar_t const *,
            &c_start_menu_multiplayer_data_component::get_map_variant_display_description>,
        NULL,
    },
    {
        { 0x000E0310, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            bool,
            &c_start_menu_multiplayer_data_component::is_paused>,
        NULL,
    },
    {
        { 0x000E047F, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_multiplayer_data_component,
            c_cui_string_id,
            &c_start_menu_multiplayer_data_component::get_pause_state>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_start_menu_multiplayer_data_component>::g_instance(
    g_start_menu_multiplayer_data_properties,
    sizeof(g_start_menu_multiplayer_data_properties) / sizeof(g_start_menu_multiplayer_data_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_start_menu_multiplayer_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_start_menu_multiplayer_data,
    k_cui_component_category_data,
    &cui_component_create<c_start_menu_multiplayer_data_component>,
    &cui_component_clone<c_start_menu_multiplayer_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_start_menu_multiplayer_data_component::c_start_menu_multiplayer_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_start_menu_multiplayer_data_component>::get(),
        c_cui_class_property_table<c_start_menu_multiplayer_data_component>::get_instance()),
    m_map_id(_map_id_none),
    m_map_name(),
    m_map_description(),
    m_game_variant_base_name(),
    m_game_variant_name(),
    m_game_variant_description(),
    m_game_variant_icon_index(NONE),
    m_game_variant_display_name(),
    m_game_variant_display_description(),
    m_map_variant_display_name(),
    m_map_variant_display_description()
{
}

c_start_menu_multiplayer_data_component::c_start_menu_multiplayer_data_component(
    c_start_menu_multiplayer_data_component const & other) :
    c_cui_object_component(other),
    m_map_id(other.m_map_id),
    m_map_name(other.m_map_name),
    m_map_description(other.m_map_description),
    m_game_variant_base_name(other.m_game_variant_base_name),
    m_game_variant_name(other.m_game_variant_name),
    m_game_variant_description(other.m_game_variant_description),
    m_game_variant_icon_index(other.m_game_variant_icon_index),
    m_game_variant_display_name(other.m_game_variant_display_name),
    m_game_variant_display_description(other.m_game_variant_display_description),
    m_map_variant_display_name(other.m_map_variant_display_name),
    m_map_variant_display_description(other.m_map_variant_display_description)
{
}

long c_start_menu_multiplayer_data_component::get_map_id(void) const
{
    return m_map_id;
}

wchar_t const * c_start_menu_multiplayer_data_component::get_map_name(void) const
{
    return m_map_name;
}

wchar_t const * c_start_menu_multiplayer_data_component::get_map_description(void) const
{
    return m_map_description;
}

wchar_t const * c_start_menu_multiplayer_data_component::get_game_variant_base_name(void) const
{
    return m_game_variant_base_name.get_string();
}

wchar_t const * c_start_menu_multiplayer_data_component::get_game_variant_name(void) const
{
    return m_game_variant_name.get_string();
}

wchar_t const * c_start_menu_multiplayer_data_component::get_game_variant_description(void) const
{
    return m_game_variant_description.get_string();
}

long c_start_menu_multiplayer_data_component::get_game_variant_icon_index(void) const
{
    return m_game_variant_icon_index;
}

wchar_t const * c_start_menu_multiplayer_data_component::get_game_variant_display_name(void) const
{
    return m_game_variant_display_name.get_string();
}

wchar_t const * c_start_menu_multiplayer_data_component::get_game_variant_display_description(void) const
{
    return m_game_variant_display_description.get_string();
}

wchar_t const * c_start_menu_multiplayer_data_component::get_map_variant_display_name(void) const
{
    return m_map_variant_display_name.get_string();
}

wchar_t const * c_start_menu_multiplayer_data_component::get_map_variant_display_description(void) const
{
    return m_map_variant_display_description.get_string();
}

bool c_start_menu_multiplayer_data_component::is_paused(void) const
{
    return game_time_get_paused();
}

c_cui_string_id c_start_menu_multiplayer_data_component::get_pause_state(void) const
{
    return c_cui_string_id(game_time_get_paused() ? k_start_menu_paused_string_id : k_start_menu_unpaused_string_id);
}

/* ---------- private code */

void c_start_menu_multiplayer_data_component::do_update(c_cui_update_context * update_context)
{
    s_game_options const * options = game_options_valid() ? game_options_get() : NULL;
    if (options != NULL)
    {
        c_game_variant const * game_variant = &options->game_variant;
        c_map_variant const * map_variant = options->map_variant.get_const();
        c_game_engine_base_variant const * active_variant = game_variant->get_active_variant();

        m_game_variant_display_name.set(active_variant->get_name());
        m_game_variant_display_description.set(active_variant->get_description());
        m_game_variant_icon_index = content_item_metadata_get_game_engine_icon_index(active_variant->get_metadata());

        if (game_variant->get_game_engine_index() == _game_engine_type_megalogamengine)
        {
            c_game_engine_custom_variant const * custom_variant = game_variant->get_custom_variant();
            utf8_string_to_wchar_string(custom_variant->get_engine_base_name(), m_game_variant_base_name.get_buffer(), 1024, NULL);
            utf8_string_to_wchar_string(custom_variant->get_engine_name(), m_game_variant_name.get_buffer(), 1024, NULL);
            utf8_string_to_wchar_string(custom_variant->get_engine_description(), m_game_variant_description.get_buffer(), 1024, NULL);
        }
        else
        {
            active_variant->get_game_engine_name(&m_game_variant_base_name);
            active_variant->get_game_engine_description(&m_game_variant_description);
            m_game_variant_name.set(m_game_variant_display_name.get_string());
        }

        m_map_id = map_variant->get_map_id();
        {
            s_level_datum level_data;
            if (levels_try_and_get_multiplayer_map(m_map_id, &level_data))
            {
                m_map_name.set(level_data.name);
                m_map_description.set(level_data.description);
            }
        }

        m_map_variant_display_name.set(map_variant->get_name());
        m_map_variant_display_description.set(map_variant->get_description());
    }
}
