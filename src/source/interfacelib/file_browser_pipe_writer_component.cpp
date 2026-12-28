/* ---------- headers */

#include "interfacelib\file_browser_pipe_writer_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_file_browser_pipe_writer_component_type_name = 0x00100055,
    k_file_browser_pipe_writer_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

template<>
bool cui_try_get_scalar_property_by_out_pointer<
    c_file_browser_pipe_writer_component,
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
    &c_file_browser_pipe_writer_component::get_filter_content_item_category>(
        void const * object,
        long element_index,
        s_cui_property_value * out_value);

template<>
bool cui_try_get_scalar_property_by_out_pointer<
    c_file_browser_pipe_writer_component,
    c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>,
    &c_file_browser_pipe_writer_component::get_filter_game_engine_type>(
        void const * object,
        long element_index,
        s_cui_property_value * out_value);

/* ---------- globals */

static s_cui_object_property_table_entry g_file_browser_pipe_writer_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_browser_pipe_writer_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_file_browser_pipe_writer_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_file_browser_pipe_writer_component::set_driving_controller_index>,
    },
    {
        { 0x000E01B2, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_browser_pipe_writer_component,
            long,
            &c_file_browser_pipe_writer_component::get_saved_search_index>,
        cui_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            long,
            &c_file_browser_pipe_writer_component::set_saved_search_index>,
    },
    {
        { 0x000E01AD, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_browser_pipe_writer_component,
            long,
            &c_file_browser_pipe_writer_component::get_predefined_search_index>,
        cui_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            long,
            &c_file_browser_pipe_writer_component::set_predefined_search_index>,
    },
    {
        { 0x000E00B0, _cui_property_type_long, 3, &g_content_item_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_browser_pipe_writer_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_file_browser_pipe_writer_component::get_category_category>,
        cui_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_file_browser_pipe_writer_component::set_category_category>,
    },
    {
        { 0x000E03C6, _cui_property_type_long, 3, &g_content_item_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_browser_pipe_writer_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_file_browser_pipe_writer_component::get_lock_item_category>,
        cui_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_file_browser_pipe_writer_component::set_lock_item_category>,
    },
    {
        { 0x000E05AB, _cui_property_type_qword, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_browser_pipe_writer_component,
            unsigned __int64,
            &c_file_browser_pipe_writer_component::get_share_id>,
        cui_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            unsigned __int64,
            &c_file_browser_pipe_writer_component::set_share_id>,
    },
    {
        { 0x000E0221, _cui_property_type_long, 1, &g_content_item_category_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_browser_pipe_writer_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_file_browser_pipe_writer_component::get_filter_content_item_category>,
        cui_try_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_file_browser_pipe_writer_component::set_filter_content_item_category>,
    },
    {
        { 0x000E0224, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_browser_pipe_writer_component,
            long,
            &c_file_browser_pipe_writer_component::get_filter_map_id>,
        cui_try_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            long,
            &c_file_browser_pipe_writer_component::set_filter_map_id>,
    },
    {
        { 0x000E0222, _cui_property_type_long, 1, &g_game_engine_type_enum_table },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_browser_pipe_writer_component,
            c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>,
            &c_file_browser_pipe_writer_component::get_filter_game_engine_type>,
        cui_try_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>,
            &c_file_browser_pipe_writer_component::set_filter_game_engine_type>,
    },
    {
        { 0x000E0225, _cui_property_type_long, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_file_browser_pipe_writer_component,
            char,
            &c_file_browser_pipe_writer_component::get_filter_megalo_category_index>,
        cui_try_set_scalar_property_by_value<
            c_file_browser_pipe_writer_component,
            char,
            &c_file_browser_pipe_writer_component::set_filter_megalo_category_index>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_file_browser_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_file_browser_pipe_writer_component_type_name,
    k_file_browser_pipe_writer_component_category,
    &cui_component_create<c_file_browser_pipe_writer_component>,
    &cui_component_clone<c_file_browser_pipe_writer_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_file_browser_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_file_browser_pipe_writer_component_properties,
    sizeof(g_file_browser_pipe_writer_component_properties) / sizeof(g_file_browser_pipe_writer_component_properties[0]));

/* ---------- public code */

c_file_browser_pipe_writer_component::c_file_browser_pipe_writer_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_file_browser_pipe_writer_component>::get(),
        c_cui_class_property_table<c_file_browser_pipe_writer_component>::get_instance()),
    m_category_category(k_content_item_category_none),
    m_lock_item_category(k_content_item_category_none)
{
}

c_file_browser_pipe_writer_component::c_file_browser_pipe_writer_component(c_file_browser_pipe_writer_component const & other) :
    c_screen_pipe_client_component(other),
    m_category_category(other.m_category_category),
    m_lock_item_category(other.m_lock_item_category)
{
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_file_browser_pipe_writer_component::get_driving_controller_index(void) const
{
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index(k_no_controller);
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        driving_controller_index = pipe->get_driving_controller_index();
    }
    return driving_controller_index;
}

void c_file_browser_pipe_writer_component::set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index)
{
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        pipe->set_driving_controller_index(driving_controller_index);
    }
}

/* ---------- private code */

c_file_browser_pipe * c_file_browser_pipe_writer_component::get_pipe(void) const
{
    c_file_browser_pipe_component * pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(get_pipe_component());
    return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
}

// Retail cui_object_component.h declares t_value typed_value before bool result = false;
// keeping live cui_object_component.h strictly additive (+N -0) by specializing here.
template<>
bool cui_try_get_scalar_property_by_out_pointer<
    c_file_browser_pipe_writer_component,
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
    &c_file_browser_pipe_writer_component::get_filter_content_item_category>(
        void const * object,
        long element_index,
        s_cui_property_value * out_value)
{
    c_file_browser_pipe_writer_component const * typed_object = static_cast<c_file_browser_pipe_writer_component const *>(object);
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> typed_value;
    bool result = false;
    if (typed_object->get_filter_content_item_category(&typed_value))
    {
        cui_property_value_set(out_value, typed_value);
        result = true;
    }
    return result;
}

template<>
bool cui_try_get_scalar_property_by_out_pointer<
    c_file_browser_pipe_writer_component,
    c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>,
    &c_file_browser_pipe_writer_component::get_filter_game_engine_type>(
        void const * object,
        long element_index,
        s_cui_property_value * out_value)
{
    c_file_browser_pipe_writer_component const * typed_object = static_cast<c_file_browser_pipe_writer_component const *>(object);
    c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> typed_value;
    bool result = false;
    if (typed_object->get_filter_game_engine_type(&typed_value))
    {
        cui_property_value_set(out_value, typed_value);
        result = true;
    }
    return result;
}
