#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
/* ---------- headers */

#include "omaha\interface\components\multiplayer_map_variant_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\language.h"
#include "omaha\game\variant_definitions.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\text\unicode.h"

#include <xtl.h>

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\multiplayer_map_variant_data_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_multiplayer_map_variant_data_component_properties[] =
{
    {
        { 0x000E0224, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_multiplayer_map_variant_data_component,
            long,
            &c_multiplayer_map_variant_data_component::get_filter_map_id>,
        cui_set_scalar_property_by_value<
            c_multiplayer_map_variant_data_component,
            long,
            &c_multiplayer_map_variant_data_component::set_filter_map_id>,
    },
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_multiplayer_map_variant_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_multiplayer_map_variant_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_multiplayer_map_variant_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_multiplayer_map_variant_data_component::set_controller_index>,
    },
    {
        { 0x000E0160, _cui_property_type_long, 2, &g_content_controller_state_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_multiplayer_map_variant_data_component,
            c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>,
            &c_multiplayer_map_variant_data_component::get_controller_content_state>,
        NULL,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_multiplayer_map_variant_data_component,
            bool,
            &c_multiplayer_map_variant_data_component::is_busy>,
        NULL,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_multiplayer_map_variant_data_component,
            long,
            &c_multiplayer_map_variant_data_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E0327, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_data_component,
            &c_multiplayer_map_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_data_component,
            bool,
            &c_multiplayer_map_variant_data_component::get_item_count,
            &c_multiplayer_map_variant_data_component::is_item_built_in>,
        NULL,
    },
    {
        { 0x000E033B, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_data_component,
            &c_multiplayer_map_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_data_component,
            bool,
            &c_multiplayer_map_variant_data_component::get_item_count,
            &c_multiplayer_map_variant_data_component::is_item_dlc>,
        NULL,
    },
    {
        { 0x000E0361, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_data_component,
            &c_multiplayer_map_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_data_component,
            long,
            &c_multiplayer_map_variant_data_component::get_item_count,
            &c_multiplayer_map_variant_data_component::get_item_map_id>,
        NULL,
    },
    {
        { 0x000E0366, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_data_component,
            &c_multiplayer_map_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_data_component,
            char const *,
            &c_multiplayer_map_variant_data_component::get_item_count,
            &c_multiplayer_map_variant_data_component::get_item_modification_author_gamertag>,
        NULL,
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_data_component,
            &c_multiplayer_map_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_data_component,
            wchar_t const *,
            &c_multiplayer_map_variant_data_component::get_item_count,
            &c_multiplayer_map_variant_data_component::get_item_name>,
        NULL,
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_multiplayer_map_variant_data_component,
            &c_multiplayer_map_variant_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_multiplayer_map_variant_data_component,
            wchar_t const *,
            &c_multiplayer_map_variant_data_component::get_item_count,
            &c_multiplayer_map_variant_data_component::get_item_description>,
        NULL,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_multiplayer_map_variant_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_content_item_data_component_base>::get()),
    0x001000C5,
    9,
    cui_component_create<c_multiplayer_map_variant_data_component>,
    NULL,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_multiplayer_map_variant_data_component>::g_instance(
    g_multiplayer_map_variant_data_component_properties,
    NUMBEROF(g_multiplayer_map_variant_data_component_properties));

/* ---------- public code */

e_async_pending_bool c_multiplayer_map_variant_data_component::c_enumerate_mvar_file_async::update(
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel)
{
    assert_tag_debug_untracked_jul_11_2011(218, file_reference);
    e_async_pending_bool result = m_load_task.update(file_reference, cancel);
    if (result == _async_pending_bool_true && !m_data->m_items.full())
    {
        c_map_variant const & map_variant = m_load_task.get_map_variant();
        e_map_id map_id = map_variant.get_map_id();
        if (m_data->m_filter_map_id == -1 || map_id == m_data->m_filter_map_id)
        {
            s_static_string<256> filename;
            file_reference_get_name(file_reference, 4, filename.get_buffer(), 256);
            m_data->m_items.push_back(c_item(
                filename.get_string(),
                map_variant.get_map_id(),
                map_variant.get_name(),
                map_variant.get_description()));
        }
    }
    return result;
}

bool c_multiplayer_map_variant_data_component::s_on_enumerate_content::operator()(
    s_content_enumeration_result const * enumeration_result)
{
    assert_tag_debug_untracked_jul_11_2011(251, enumeration_result);
    return data->on_enumerate_content(*enumeration_result);
}

void c_multiplayer_map_variant_data_component::c_content_change_listener::handle_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != NULL)
    {
        m_data->handle_content_addition(controller_index, enumeration_result);
    }
}

void c_multiplayer_map_variant_data_component::c_content_change_listener::handle_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_data != NULL)
    {
        m_data->handle_content_deletion(controller_index, enumeration_result);
    }
}

c_multiplayer_map_variant_data_component::c_item::c_item(
    e_map_id map_id,
    wchar_t const * name,
    wchar_t const * description) :
    m_type(_type_default)
{
    assert_tag_debug_untracked_jul_11_2011(276, name);
    assert_tag_debug_untracked_jul_11_2011(277, description);
    m_default.map_id = map_id;
    m_default.name.set(name);
    m_default.description.set(description);
}

c_multiplayer_map_variant_data_component::c_item::c_item(
    long definition_index,
    e_map_id map_id,
    wchar_t const * name,
    wchar_t const * description) :
    m_type(_type_tag_mvar)
{
    assert_tag_debug_untracked_jul_11_2011(291, definition_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(292, name);
    assert_tag_debug_untracked_jul_11_2011(293, description);
    m_tag_mvar.definition_index = definition_index;
    m_tag_mvar.map_id = map_id;
    m_tag_mvar.name.set(name);
    m_tag_mvar.description.set(description);
}

c_multiplayer_map_variant_data_component::c_item::c_item(
    char const * filename,
    e_map_id map_id,
    wchar_t const * name,
    wchar_t const * description) :
    m_type(_type_mvar_file)
{
    assert_tag_debug_untracked_jul_11_2011(310, filename);
    assert_tag_debug_untracked_jul_11_2011(311, name);
    assert_tag_debug_untracked_jul_11_2011(312, description);
    m_mvar_file.filename.set(filename);
    m_mvar_file.map_id = map_id;
    m_mvar_file.name.set(name);
    m_mvar_file.description.set(description);
}

c_multiplayer_map_variant_data_component::c_item::c_item(
    unsigned __int64 marketplace_offer_id,
    e_map_id map_id,
    wchar_t const * name,
    wchar_t const * description) :
    m_type(_type_dlc)
{
    assert_tag_debug_untracked_jul_11_2011(329, name);
    assert_tag_debug_untracked_jul_11_2011(330, description);
    m_dlc.marketplace_offer_id = marketplace_offer_id;
    m_dlc.map_id = map_id;
    m_dlc.name.set(name);
    m_dlc.description.set(description);
}

c_multiplayer_map_variant_data_component::c_item::c_item(
    s_content_enumeration_result const & enumeration_result) :
    m_type(_type_content_item)
{
    *m_enumeration_result.get() = enumeration_result;
}

e_map_id c_multiplayer_map_variant_data_component::c_item::get_map_id(void) const
{
    e_map_id result = static_cast<e_map_id>(NONE);
    switch (m_type)
    {
    case _type_default:
        result = m_default.map_id;
        break;
    case _type_tag_mvar:
        result = m_tag_mvar.map_id;
        break;
    case _type_mvar_file:
        result = m_mvar_file.map_id;
        break;
    case _type_dlc:
        result = m_dlc.map_id;
        break;
    case _type_content_item:
        result = static_cast<e_map_id>(m_enumeration_result.get_const()->mini_metadata.map_id);
        break;
    }
    return result;
}

wchar_t const * c_multiplayer_map_variant_data_component::c_item::get_name(void) const
{
    wchar_t const * result = NULL;
    switch (m_type)
    {
    case _type_default:
        result = m_default.name.get_string();
        break;
    case _type_tag_mvar:
        result = m_tag_mvar.name.get_string();
        break;
    case _type_mvar_file:
        result = m_mvar_file.name.get_string();
        break;
    case _type_dlc:
        result = m_dlc.name.get_string();
        break;
    case _type_content_item:
        result = m_enumeration_result.get_const()->platform_handle.content_data.get_const()->szDisplayName;
        break;
    }
    return result;
}

wchar_t const * c_multiplayer_map_variant_data_component::c_item::get_description(void) const
{
    wchar_t const * result = NULL;
    switch (m_type)
    {
    case _type_default:
        result = m_default.description.get_string();
        break;
    case _type_tag_mvar:
        result = m_tag_mvar.description.get_string();
        break;
    case _type_mvar_file:
        result = m_mvar_file.description.get_string();
        break;
    case _type_dlc:
        result = m_dlc.description.get_string();
        break;
    }
    return result;
}

void c_multiplayer_map_variant_data_component::c_item::get_file_reference(
    s_file_reference * out_file_reference) const
{
    assert_tag_debug_untracked_jul_11_2011(433, is_mvar_file());
    s_static_string<256> path;
    path.print("%s\\%s.%s", k_shipping_map_variants_directory, m_mvar_file.filename.get_string(), k_shipping_map_variants_extension);
    file_reference_create_from_path(out_file_reference, path.get_string(), false);
}

c_multiplayer_map_variant_data_component::c_multiplayer_map_variant_data_component(void) :
    c_content_item_data_component_base(
        c_cui_class_component_description<c_multiplayer_map_variant_data_component>::get(),
        c_cui_class_property_table<c_multiplayer_map_variant_data_component>::get_instance()),
    m_filter_map_id(NONE),
    m_controller_index(k_no_controller),
    m_state(_state_enumerate_defaults),
    m_enumerating_controller_index(k_no_controller),
    m_controller_content_state(_content_controller_state_none),
    m_items(),
    m_built_in_item_count(0),
    m_mvar_file_enumeration(),
    m_enumerator(),
    m_content_change_listener()
{
    m_content_change_listener.set_data(this);
}

c_multiplayer_map_variant_data_component::~c_multiplayer_map_variant_data_component(void)
{
    if (m_mvar_file_enumeration.task.is_busy())
    {
        m_mvar_file_enumeration.cancel.set(1);
        m_mvar_file_enumeration.task.yield_until_done();
    }
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> c_multiplayer_map_variant_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

bool c_multiplayer_map_variant_data_component::is_busy(void) const
{
    return (m_state >= _state_enumerate_defaults && m_state <= _state_enumerate_mvar_files)
        || (m_state == _state_enumerate_content_items && m_enumerator.is_busy());
}

long c_multiplayer_map_variant_data_component::get_item_count(void) const
{
    return (m_state == _state_enumerate_content_items && m_enumerator.is_complete())
        ? m_items.size()
        : m_built_in_item_count;
}

bool c_multiplayer_map_variant_data_component::get_default_map_variant(
    long item_index,
    c_map_variant * out_map_variant) const
{
    assert_tag_debug_untracked_jul_11_2011(501, out_map_variant);
    bool result = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        c_item const & item = m_items[item_index];
        if (item.is_default())
        {
            out_map_variant->create_default(item.get_map_id());
            result = true;
        }
        else if (item.is_tag_mvar())
        {
            s_variant_globals_definition const * variant_globals = variant_globals_try_and_get();
            if (variant_globals == NULL)
            {
                generate_event(_event_error, "cui:multiplayer_map_variant_data_component: variant globals inaccessible");
            }
            else if (item.get_definition_index() < 0 || item.get_definition_index() >= variant_globals->map_variants.count)
            {
                generate_event(_event_error, "cui:multiplayer_map_variant_data_component: invalid definition index %d", item.get_definition_index());
            }
            else
            {
                s_single_variant_definition const * variant =
                    static_cast<s_single_variant_definition const *>(tag_block_get_element_with_size(
                        &variant_globals->map_variants,
                        item.get_definition_index(),
                        sizeof(s_single_variant_definition)));
                result = true;
                if (!variant_definition_decode_map_variant(variant, out_map_variant))
                {
                    result = false;
                    generate_event(_event_error, "cui:multiplayer_map_variant_data_component: failed to decode variant %d", item.get_definition_index());
                }
            }
        }
    }
    return result;
}

bool c_multiplayer_map_variant_data_component::get_content_enumeration_result(
    long item_index,
    s_content_enumeration_result * out_enumeration_result) const
{
    assert_tag_debug_untracked_jul_11_2011(554, out_enumeration_result);
    bool result = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        c_item const & item = m_items[item_index];
        if (item.is_content_item())
        {
            *out_enumeration_result = item.get_content_enumeration_result();
            result = true;
        }
    }
    return result;
}

bool c_multiplayer_map_variant_data_component::get_mvar_file_reference(
    long item_index,
    s_file_reference * out_file_reference) const
{
    assert_tag_debug_untracked_jul_11_2011(578, out_file_reference);
    bool result = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        c_item const & item = m_items[item_index];
        if (item.is_mvar_file())
        {
            item.get_file_reference(out_file_reference);
            result = true;
        }
    }
    return result;
}

bool c_multiplayer_map_variant_data_component::get_marketplace_offer_id(
    long item_index,
    unsigned __int64 * out_marketplace_offer_id) const
{
    assert_tag_debug_untracked_jul_11_2011(602, out_marketplace_offer_id);
    bool result = false;
    if (item_index >= 0 && static_cast<unsigned int>(item_index) < m_items.size())
    {
        c_item const & item = m_items[item_index];
        if (item.is_dlc())
        {
            *out_marketplace_offer_id = item.get_marketplace_offer_id();
            result = true;
        }
    }
    return result;
}

long c_multiplayer_map_variant_data_component::get_filter_map_id(void) const
{
    return m_filter_map_id;
}

void c_multiplayer_map_variant_data_component::set_filter_map_id(long filter_map_id)
{
    m_filter_map_id = filter_map_id;
}

void c_multiplayer_map_variant_data_component::set_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index)
{
    m_controller_index = controller_index;
}

c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver> c_multiplayer_map_variant_data_component::get_controller_content_state(void) const
{
    return m_controller_content_state;
}

bool c_multiplayer_map_variant_data_component::is_item_built_in(long item_index) const
{
    return m_items[item_index].is_built_in();
}

bool c_multiplayer_map_variant_data_component::is_item_dlc(long item_index) const
{
    return m_items[item_index].is_dlc();
}

long c_multiplayer_map_variant_data_component::get_item_map_id(long item_index) const
{
    return m_items[item_index].get_map_id();
}

char const * c_multiplayer_map_variant_data_component::get_item_modification_author_gamertag(long item_index) const
{
    c_item const & item = m_items[item_index];
    return (item.is_content_item()
        ? *reinterpret_cast<c_static_string<16> const *>(
            reinterpret_cast<unsigned char const *>(&item.get_content_enumeration_result().mini_metadata) - (-0x0C))
        : c_static_string<16>(""));
}

wchar_t const * c_multiplayer_map_variant_data_component::get_item_name(long item_index) const
{
    return m_items[item_index].get_name();
}

wchar_t const * c_multiplayer_map_variant_data_component::get_item_description(long item_index) const
{
    return m_items[item_index].get_description();
}

/* ---------- private code */

void c_multiplayer_map_variant_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (m_state == _state_enumerate_defaults)
    {
        update_enumerate_defaults();
    }
    else if (m_state == _state_enumerate_tag_mvars)
    {
        update_enumerate_tag_mvars();
    }
    else if (m_state == _state_enumerate_mvar_files)
    {
        update_enumerate_mvar_files();
    }
    else if (m_state == _state_enumerate_content_items)
    {
        update_enumerate_content_items();
    }
}

long c_multiplayer_map_variant_data_component::compare_items(c_item const & left, c_item const & right)
{
    long result = left.get_type() - right.get_type();
    if (result == 0)
    {
        if (left.is_built_in())
        {
            result = ustrcmp(left.get_name(), right.get_name());
        }
        else
        {
            result = content_enumeration_result_compare(
                &left.get_content_enumeration_result(),
                &right.get_content_enumeration_result());
        }
    }
    return result;
}

bool c_multiplayer_map_variant_data_component::compare_items_sort(
    void const * left,
    void const * right,
    void const * data)
{
    c_item const * left_item = static_cast<c_item const *>(left);
    c_item const * right_item = static_cast<c_item const *>(right);
    return compare_items(*left_item, *right_item) > 0;
}

void c_multiplayer_map_variant_data_component::sort_items(c_item * begin, c_item * end)
{
    assert_tag_debug_untracked_jul_11_2011(690, end >= begin);
    unsigned int count = end - begin;
    if (count != 0)
    {
        qsort_elements(begin, count, sizeof(c_item), &compare_items_sort, NULL);
    }
}

void c_multiplayer_map_variant_data_component::add_default_items(void)
{
    e_map_id map_ids[k_max_built_in_count];
    long map_count = k_max_built_in_count;
    e_language language = get_current_language();
    levels_get_multiplayer_map_ids(map_ids, &map_count);
    for (long map_index = 0; map_index < map_count; ++map_index)
    {
        s_level_datum level_datum;
        e_map_id map_id = map_ids[map_index];
        if ((m_filter_map_id == -1 || map_id == m_filter_map_id) &&
            levels_try_and_get_multiplayer_map(map_id, &level_datum))
        {
            bool skip = user_interface_squad_get_ui_game_mode() == _gui_game_mode_forge && map_id == 3006;
            if (!skip)
            {
                m_items.push_back(c_item(map_id, level_datum.name, level_datum.description));
            }
        }
    }

    if (network_lsp_dlc_map_manifest_ready())
    {
        long map_pack_count = network_lsp_dlc_get_manifest_map_pack_count();
        for (long map_pack_index = 0; map_pack_index < map_pack_count; ++map_pack_index)
        {
            s_network_lsp_dlc_map_pack map_pack;
            long map_index;
            if (network_lsp_dlc_get_manifest_map_pack_data(map_pack_index, &map_pack))
            {
                s_level_datum level_datum;
                for (map_index = 0; map_index < map_pack.map_count; ++map_index)
                {
                    e_map_id map_id = map_pack.map_ids[map_index];
                    s_network_lsp_dlc_map dlc_map;
                    if ((m_filter_map_id == -1 || map_id == m_filter_map_id) &&
                        !levels_try_and_get_multiplayer_map(map_id, &level_datum) &&
                        network_lsp_dlc_get_map_data(map_id, &dlc_map) &&
                        *reinterpret_cast<long const *>(dlc_map.m_reserved_000) == 2)
                    {
                        m_items.push_back(c_item(
                            *reinterpret_cast<unsigned __int64 const *>(dlc_map.m_reserved_f48),
                            map_id,
                            dlc_map.names[language],
                            dlc_map.descriptions[language]));
                    }
                }
            }
        }
    }
}

void c_multiplayer_map_variant_data_component::update_enumerate_defaults(void)
{
    add_default_items();
    m_state = g_mvar_files_enabled ? _state_enumerate_mvar_files : _state_enumerate_tag_mvars;
}

void c_multiplayer_map_variant_data_component::update_enumerate_tag_mvars(void)
{
    s_variant_globals_definition const * variant_globals = variant_globals_try_and_get();
    if (variant_globals != NULL)
    {
        for (long index = 0; index < variant_globals->map_variants.count; ++index)
        {
            s_single_variant_definition const * variant =
                static_cast<s_single_variant_definition const *>(tag_block_get_element_with_size(
                    &variant_globals->map_variants,
                    index,
                    sizeof(s_single_variant_definition)));
            c_content_item_metadata metadata;
            if (variant->get_metadata(&metadata))
            {
                if (m_filter_map_id == -1 || metadata.general.map_id == m_filter_map_id)
                {
                    m_items.push_back(c_item(
                        index,
                        static_cast<e_map_id>(metadata.general.map_id),
                        (metadata.*(&s_content_item_metadata::display)).name,
                        metadata.display.description));
                }
            }
        }
    }
    sort_items(m_items.begin(), m_items.end());
    m_built_in_item_count = m_items.size();
    m_state = _state_enumerate_content_items;
}

void c_multiplayer_map_variant_data_component::update_enumerate_mvar_files(void)
{
    if (!m_mvar_file_enumeration.task.is_valid())
    {
        c_enumerate_mvar_file_async enumerate_task(this);
        m_mvar_file_enumeration.task_data.construct(&enumerate_task);
        file_reference_create_from_path(&m_mvar_file_enumeration.directory, k_shipping_map_variants_directory, true);
        if (!c_find_files_async<c_enumerate_mvar_file_async>::submit(
            m_mvar_file_enumeration.task_data.get(),
            0,
            &m_mvar_file_enumeration.directory,
            k_shipping_map_variants_search_spec,
            &m_mvar_file_enumeration.cancel,
            &m_mvar_file_enumeration.task))
        {
            m_mvar_file_enumeration.task_data.destruct();
            generate_event(_event_error, "cui:multiplayer_map_variant_data_component: failed to submit .mvar file enumeration task");
        }
    }
    else if (m_mvar_file_enumeration.task.is_complete())
    {
        m_mvar_file_enumeration.task.reset();
        m_mvar_file_enumeration.task_data.destruct();
        sort_items(m_items.begin(), m_items.end());
        m_built_in_item_count = m_items.size();
        m_state = _state_enumerate_content_items;
    }
}

void c_multiplayer_map_variant_data_component::update_enumerate_content_items(void)
{
    e_content_controller_state controller_content_state =
        VALID_CONTROLLER(m_controller_index) ?
            content_get_controller_state(m_controller_index) :
            _content_controller_state_none;

    if (m_controller_index != m_enumerating_controller_index ||
        controller_content_state != m_controller_content_state)
    {
        m_enumerating_controller_index = m_controller_index;
        m_controller_content_state = controller_content_state;
        restart_content_item_enumeration();
    }

    if (!m_enumerator.is_busy() &&
        !m_enumerator.is_complete() &&
        VALID_CONTROLLER(m_controller_index) &&
        controller_content_state == _content_controller_state_ready)
    {
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
        types.set(_content_item_type_map_variant, true);
        m_enumerator.start(m_controller_index, types);
    }

    if (m_enumerator.update(s_on_enumerate_content(this)))
    {
        sort_items(m_items.begin(), m_items.end());
    }
}

void c_multiplayer_map_variant_data_component::restart_content_item_enumeration(void)
{
    if (m_items.size() > m_built_in_item_count)
    {
        m_items.erase(m_items.begin() + m_built_in_item_count, m_items.end());
    }
    m_enumerator.reset();
}

bool c_multiplayer_map_variant_data_component::on_enumerate_content(
    s_content_enumeration_result const & enumeration_result)
{
    long map_id = enumeration_result.mini_metadata.map_id;
    bool result = true;
    if (map_id != -1 && (m_filter_map_id == -1 || map_id == m_filter_map_id))
    {
        result = cui_static_vector_push_back(m_items, c_item(enumeration_result));
    }
    return result;
}

void c_multiplayer_map_variant_data_component::handle_content_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    long map_id = enumeration_result.mini_metadata.map_id;
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        enumeration_result.mini_metadata.type == _content_item_type_map_variant &&
        map_id != -1 &&
        (m_filter_map_id == -1 || map_id == m_filter_map_id))
    {
        if (m_enumerator.is_busy())
        {
            restart_content_item_enumeration();
        }
        else
        {
            bool found = false;
            for (c_item * iterator = m_items.begin(); iterator != m_items.end(); ++iterator)
            {
                if (iterator->is_content_item() &&
                    iterator->get_content_enumeration_result().platform_handle == enumeration_result.platform_handle)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                on_enumerate_content(enumeration_result);
            }
        }
    }
}

void c_multiplayer_map_variant_data_component::handle_content_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    long map_id = enumeration_result.mini_metadata.map_id;
    if (m_state == _state_enumerate_content_items &&
        controller_index == m_controller_index &&
        enumeration_result.mini_metadata.type == _content_item_type_map_variant &&
        map_id != -1 &&
        (m_filter_map_id == -1 || map_id == m_filter_map_id))
    {
        if (m_enumerator.is_busy())
        {
            restart_content_item_enumeration();
        }
        else
        {
            for (c_item * iterator = m_items.begin(); iterator != m_items.end(); ++iterator)
            {
                if (iterator->is_content_item() &&
                    iterator->get_content_enumeration_result().platform_handle == enumeration_result.platform_handle)
                {
                    m_items.erase(iterator);
                    break;
                }
            }
        }
    }
}

