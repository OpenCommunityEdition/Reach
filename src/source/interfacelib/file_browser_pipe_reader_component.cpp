/* ---------- headers */

#include "omaha\interface\components\file_browser_pipe_reader_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_file_browser_pipe_reader_component_type_name = 0x00100054,
    k_file_browser_pipe_reader_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_driving_controller_index;
typedef c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> t_content_item_category;
typedef c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> t_game_engine_type;

static s_cui_object_property_table_entry g_file_browser_pipe_reader_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 2, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_browser_pipe_reader_component, t_driving_controller_index, &c_file_browser_pipe_reader_component::get_driving_controller_index>,
        NULL,
    },
    {
        { 0x000E01B2, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_browser_pipe_reader_component, long, &c_file_browser_pipe_reader_component::get_saved_search_index>,
        NULL,
    },
    {
        { 0x000E01AD, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_browser_pipe_reader_component, long, &c_file_browser_pipe_reader_component::get_predefined_search_index>,
        NULL,
    },
    {
        { 0x000E00B0, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_browser_pipe_reader_component, t_content_item_category, &c_file_browser_pipe_reader_component::get_category_category>,
        NULL,
    },
    {
        { 0x000E03C6, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_browser_pipe_reader_component, t_content_item_category, &c_file_browser_pipe_reader_component::get_lock_item_category>,
        NULL,
    },
    {
        { 0x000E030A, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_browser_pipe_reader_component, bool, &c_file_browser_pipe_reader_component::get_is_item_category_locked>,
        NULL,
    },
    {
        { 0x000E01B4, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_browser_pipe_reader_component, wchar_t const *, &c_file_browser_pipe_reader_component::get_current_gamertag_string>,
        NULL,
    },
    {
        { 0x000E01B5, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_browser_pipe_reader_component, wchar_t const *, &c_file_browser_pipe_reader_component::get_current_tag_string>,
        NULL,
    },
    {
        { 0x000E05AB, _cui_property_type_qword, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_browser_pipe_reader_component, unsigned __int64, &c_file_browser_pipe_reader_component::get_share_id>,
        NULL,
    },
    {
        { 0x000E0221, _cui_property_type_long, 2, &g_content_item_category_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_file_browser_pipe_reader_component, t_content_item_category, &c_file_browser_pipe_reader_component::get_filter_content_item_category>,
        NULL,
    },
    {
        { 0x000E0224, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_file_browser_pipe_reader_component, long, &c_file_browser_pipe_reader_component::get_filter_map_id>,
        NULL,
    },
    {
        { 0x000E0222, _cui_property_type_long, 2, &g_game_engine_type_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_file_browser_pipe_reader_component, t_game_engine_type, &c_file_browser_pipe_reader_component::get_filter_game_engine_type>,
        NULL,
    },
    {
        { 0x000E0225, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_file_browser_pipe_reader_component, char, &c_file_browser_pipe_reader_component::get_filter_megalo_category_index>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_file_browser_pipe_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_file_browser_pipe_reader_component_type_name,
    k_file_browser_pipe_reader_component_category,
    cui_component_create<c_file_browser_pipe_reader_component>,
    cui_component_clone<c_file_browser_pipe_reader_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_file_browser_pipe_reader_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_file_browser_pipe_reader_component_properties,
    sizeof(g_file_browser_pipe_reader_component_properties) / sizeof(g_file_browser_pipe_reader_component_properties[0]));

/* ---------- public code */

c_file_browser_pipe_reader_component::c_file_browser_pipe_reader_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_file_browser_pipe_reader_component>::get(),
        c_cui_class_property_table<c_file_browser_pipe_reader_component>::get_instance())
{
}

c_file_browser_pipe_reader_component::c_file_browser_pipe_reader_component(c_file_browser_pipe_reader_component const & other) :
    c_screen_pipe_client_component(other)
{
}

/* ---------- private code */

void c_file_browser_pipe_reader_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    s_online_file_search_query const * query;
    {
        c_file_browser_pipe * pipe = get_pipe();
        query = pipe != NULL ? pipe->get_custom_search_entry() : NULL;
    }
    if (query != NULL)
    {
        m_current_gamertag_string.set_char(query->gamertag);
        m_current_tag_string.set_char(query->tag_set.tags[0].value);
    }
}
