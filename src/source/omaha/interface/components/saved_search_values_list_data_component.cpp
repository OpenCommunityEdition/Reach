/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha\interface\components\saved_search_values_list_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_browser_remote_search_data.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\main\levels.h"
#include "omaha\networking\online\files\online_file_megalo_categories.h"
#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\text\unicode.h"

#include <stdlib.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\saved_search_values_list_data_component.cpp"

/* ---------- constants */

enum
{
    k_saved_search_values_list_data_component_type_name = 0x00100128,
    k_saved_search_values_list_data_component_category = 9,

    k_max_campaign_map_count = 64,
    k_max_multiplayer_map_count = 50,
    k_max_firefight_map_count = 64,
};

extern bool levels_get_multiplayer_map_is_allowed(e_map_id map_id);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_saved_search_values_list_data_component>::g_instance =
{
    0,
    k_saved_search_values_list_data_component_type_name,
    k_saved_search_values_list_data_component_category,
    cui_component_create<c_saved_search_values_list_data_component>,
    cui_component_clone<c_saved_search_values_list_data_component>,
    cui_component_destroy,
};

static c_cui_long_property_enum_table::s_entry const g_search_field_type_enum_entries[] =
{
    { c_saved_search_options_list_data_component::_field_file_type, NONE },
    { c_saved_search_options_list_data_component::_field_game_engine_type, NONE },
    { c_saved_search_options_list_data_component::_field_age, NONE },
    { c_saved_search_options_list_data_component::_field_sort_criteria, NONE },
    { c_saved_search_options_list_data_component::_field_map, NONE },
    { c_saved_search_options_list_data_component::_field_author, NONE },
    { c_saved_search_options_list_data_component::_field_tag, NONE },
    { c_saved_search_options_list_data_component::_field_bookmark_author, NONE },
    { c_saved_search_options_list_data_component::_field_megalo_category, NONE },
};

static c_cui_long_property_enum_table g_search_field_type_enum_table(
    g_search_field_type_enum_entries,
    NUMBEROF(g_search_field_type_enum_entries));

static s_cui_object_property_table_entry g_saved_search_values_list_data_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 1, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_values_list_data_component,
            c_saved_search_values_list_data_component::t_controller_index_enum,
            &c_saved_search_values_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_values_list_data_component,
            c_saved_search_values_list_data_component::t_controller_index_enum,
            &c_saved_search_values_list_data_component::set_driving_controller_index>
    },
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_values_list_data_component,
            c_screen_pipe_component *,
            &c_saved_search_values_list_data_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_saved_search_values_list_data_component,
            c_screen_pipe_component *,
            &c_saved_search_values_list_data_component::set_pipe_component>
    },
    {
        { 0x000E0572, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_values_list_data_component,
            long,
            &c_saved_search_values_list_data_component::get_search_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_values_list_data_component,
            long,
            &c_saved_search_values_list_data_component::set_search_index>
    },
    {
        { 0x000E01B3, _cui_property_type_long, 3, &g_search_field_type_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_values_list_data_component,
            c_saved_search_values_list_data_component::t_search_field_enum,
            &c_saved_search_values_list_data_component::get_search_field>,
        cui_set_scalar_property_by_value<
            c_saved_search_values_list_data_component,
            c_saved_search_values_list_data_component::t_search_field_enum,
            &c_saved_search_values_list_data_component::set_search_field>
    },
    {
        { 0x000E0684, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_values_list_data_component,
            bool,
            &c_saved_search_values_list_data_component::get_visible>,
        0
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_values_list_data_component,
            long,
            &c_saved_search_values_list_data_component::get_item_count>,
        0
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_saved_search_values_list_data_component,
            &c_saved_search_values_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_saved_search_values_list_data_component,
            wchar_t const *,
            &c_saved_search_values_list_data_component::get_item_count,
            &c_saved_search_values_list_data_component::get_item_name>,
        0
    },
    {
        { 0x000E03A3, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<
            c_saved_search_values_list_data_component,
            &c_saved_search_values_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_saved_search_values_list_data_component,
            c_cui_string_id,
            &c_saved_search_values_list_data_component::get_item_count,
            &c_saved_search_values_list_data_component::get_item_value>,
        0
    },
    {
        { 0x000E02E7, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_values_list_data_component,
            long,
            &c_saved_search_values_list_data_component::get_initial_item_index>,
        0
    },
    {
        { 0x000E02E9, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_values_list_data_component,
            wchar_t const *,
            &c_saved_search_values_list_data_component::get_initial_item_text>,
        0
    },
    {
        { 0x000E047A, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_reference<
            c_saved_search_values_list_data_component,
            long,
            &c_saved_search_values_list_data_component::get_overridden_item_index>,
        0
    },
    {
        { 0x000E01EB, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_values_list_data_component,
            wchar_t const *,
            &c_saved_search_values_list_data_component::get_display_item_text>,
        0
    },
};

c_cui_object_property_table c_cui_class_property_table<c_saved_search_values_list_data_component>::g_instance(
    g_saved_search_values_list_data_component_properties,
    NUMBEROF(g_saved_search_values_list_data_component_properties));

/* ---------- public code */

c_saved_search_values_list_data_component::c_saved_search_values_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_saved_search_values_list_data_component>::get(),
        c_cui_class_property_table<c_saved_search_values_list_data_component>::get_instance()),
    m_driving_controller_index(NONE),
    m_search_index(NONE),
    m_items(),
    m_initial_item_index(NONE),
    m_overridden_item_index(NONE),
    m_initial_item_text(),
    m_display_item_text(),
    m_last_game_engine_type(0),
    m_pipe_component(0),
    m_search_field(c_saved_search_options_list_data_component::k_field_count),
    m_last_search_field(c_saved_search_options_list_data_component::k_field_count)
{
}

c_saved_search_values_list_data_component::c_saved_search_values_list_data_component(c_saved_search_values_list_data_component const & other) :
    c_cui_object_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_search_index(other.m_search_index),
    m_items(),
    m_initial_item_index(other.m_initial_item_index),
    m_initial_item_text(),
    m_display_item_text(),
    m_pipe_component(other.m_pipe_component),
    m_search_field(other.m_search_field),
    m_last_search_field(other.m_last_search_field)
{
    m_items = other.m_items;
}

c_saved_search_values_list_data_component::t_controller_index_enum c_saved_search_values_list_data_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(static_cast<e_controller_index>(m_driving_controller_index));
}

void c_saved_search_values_list_data_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

c_screen_pipe_component * c_saved_search_values_list_data_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_saved_search_values_list_data_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

long c_saved_search_values_list_data_component::get_search_index(void) const
{
    return m_search_index;
}

void c_saved_search_values_list_data_component::set_search_index(long search_index)
{
    m_search_index = search_index;
}

c_saved_search_values_list_data_component::t_search_field_enum c_saved_search_values_list_data_component::get_search_field(void) const
{
    return t_search_field_enum(static_cast<c_saved_search_options_list_data_component::e_field>(m_search_field));
}

void c_saved_search_values_list_data_component::set_search_field(t_search_field_enum search_field)
{
    m_search_field = search_field;
}

bool c_saved_search_values_list_data_component::get_visible(void) const
{
    return m_items.count() > 0;
}

long c_saved_search_values_list_data_component::get_item_count(void) const
{
    return m_items.count();
}

wchar_t const * c_saved_search_values_list_data_component::get_item_name(long item_index) const
{
    return m_items[item_index].name.get_string();
}

c_cui_string_id c_saved_search_values_list_data_component::get_item_value(long item_index) const
{
    return c_cui_string_id(m_items[item_index].value);
}

long c_saved_search_values_list_data_component::get_initial_item_index(void) const
{
    return m_initial_item_index;
}

wchar_t const * c_saved_search_values_list_data_component::get_initial_item_text(void) const
{
    return m_initial_item_text.get_string();
}

bool c_saved_search_values_list_data_component::get_overridden_item_index(long & out_index) const
{
    bool result = false;
    if (m_overridden_item_index != NONE)
    {
        out_index = m_overridden_item_index;
        result = true;
    }
    return result;
}

wchar_t const * c_saved_search_values_list_data_component::get_display_item_text(void) const
{
    return m_display_item_text.get_string();
}

/* ---------- private code */

void c_saved_search_values_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

void c_saved_search_values_list_data_component::update_items(c_cui_update_context * update_context)
{
    s_online_file_search_query const * search_query = 0;
    c_file_browser_pipe * browser_pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;

    if (m_search_index == NONE)
    {
        search_query = browser_pipe != 0 ? browser_pipe->get_custom_search_entry() : 0;
    }
    else if (m_driving_controller_index >= 0 && m_driving_controller_index < 4)
    {
        c_player_profile_interface const * player_profile_interface;
        c_controller_interface * controller = controller_get(static_cast<e_controller_index>(m_driving_controller_index));
        if (controller->in_use())
        {
            player_profile_interface = controller->get_player_profile_interface();
            if (player_profile_interface != 0)
            {
                long saved_count = player_profile_interface->get_saved_search_count();
                if (m_search_index >= 0 && m_search_index < saved_count)
                {
                    search_query = player_profile_interface->get_saved_search_query(m_search_index);
                }
            }
        }
    }
    else
    {
        generate_event(_event_warning, "c_saved_search_values_list_data_component: saved search was specified but invalid controller was supplied");
    }

    clear_items();
    m_initial_item_index = NONE;
    m_overridden_item_index = NONE;
    m_initial_item_text.clear();
    m_display_item_text.clear();

    if (search_query != 0)
    {
        long target_value = NONE;
        bool search_field_changed = false;
        if (m_last_search_field != m_search_field)
        {
            m_last_search_field = m_search_field;
            search_field_changed = true;
        }

        switch (m_search_field)
        {
        case c_saved_search_options_list_data_component::_field_file_type:
            add_item(-1, 255, update_context);
            add_item(2, 131522, update_context);
            add_item(3, 131511, update_context);
            add_item(5, 458, update_context);
            add_item(6, 457, update_context);
            target_value = search_query->file_type;
            break;
        case c_saved_search_options_list_data_component::_field_game_engine_type:
            add_item(0, 255, update_context);
            add_item(2, 809, update_context);
            if (search_query->file_type != 6)
            {
                add_item(3, 131203, update_context);
            }
            add_item(4, 131204, update_context);
            target_value = search_query->game_engine_type;
            break;
        case c_saved_search_options_list_data_component::_field_megalo_category:
            add_item(-1, 255, update_context);
            if (browser_pipe != 0)
            {
                c_file_browser_remote_search_data * remote_search_data = browser_pipe != 0 ? browser_pipe->get_remote_search_data() : 0;
                if (remote_search_data != 0)
                {
                    long count;
                    e_file_browser_result result;
                    s_online_file_megalo_category const * entry;
                    long item_index;
                    result = remote_search_data->get_megalo_categories_count(&count);
                    switch (result)
                    {
                    case 2:
                    case 3:
                        for (item_index = 0; item_index < count; ++item_index)
                        {
                            result = remote_search_data->get_megalo_category_entry(item_index, &entry);
                            switch (result)
                            {
                            case 2:
                            case 3:
                                add_item(entry->category_id, reinterpret_cast<wchar_t const *>(entry->name));
                                break;
                            }
                        }
                        break;
                    case 0:
                        if (remote_search_data != 0)
                        {
                            remote_search_data->request_megalo_categories();
                        }
                        break;
                    }
                }
            }
            target_value = search_query->megalo_category_index;
            break;
        case c_saved_search_options_list_data_component::_field_age:
            add_item(3, 255, update_context);
            add_item(0, 131601, update_context);
            add_item(1, 131602, update_context);
            add_item(2, 131603, update_context);
            target_value = search_query->age;
            break;
        case c_saved_search_options_list_data_component::_field_sort_criteria:
            add_item(4, 131608, update_context);
            add_item(0, 131604, update_context);
            add_item(1, 131605, update_context);
            add_item(2, 131606, update_context);
            add_item(3, 131607, update_context);
            target_value = search_query->sort_criteria;
            break;
        case c_saved_search_options_list_data_component::_field_map:
            add_item(-1, 131600, update_context);
            switch (search_query->game_engine_type)
            {
            case 0:
                populate_items_from_multiplayer_maps();
                populate_items_from_campaign_maps(static_cast<e_campaign_id>(1));
                populate_items_from_firefight_maps();
                break;
            case 2:
                populate_items_from_multiplayer_maps();
                break;
            case 3:
                populate_items_from_campaign_maps(static_cast<e_campaign_id>(1));
                break;
            case 4:
                populate_items_from_firefight_maps();
                break;
            }
            if (m_last_game_engine_type != search_query->game_engine_type)
            {
                m_overridden_item_index = 0;
            }
            target_value = search_query->map_id;
            break;
        case c_saved_search_options_list_data_component::_field_author:
        case c_saved_search_options_list_data_component::_field_bookmark_author:
            m_initial_item_text.set_char(search_query->gamertag);
            if (!m_initial_item_text.is_empty() && search_query->filter_by_author == (m_search_field == c_saved_search_options_list_data_component::_field_author))
            {
                m_display_item_text = m_initial_item_text;
            }
            else
            {
                update_context->evaluate_string(this, 131610, m_display_item_text.get_buffer(), 256);
            }
            break;
        case c_saved_search_options_list_data_component::_field_tag:
            m_initial_item_text.set_char(reinterpret_cast<char const *>(&search_query->tag_set));
            if (!m_initial_item_text.is_empty())
            {
                m_display_item_text = m_initial_item_text;
            }
            else
            {
                update_context->evaluate_string(this, 131612, m_display_item_text.get_buffer(), 256);
            }
            break;
        }

        for (long i = 0; i < m_items.count(); ++i)
        {
            if (target_value == m_items[i].value)
            {
                m_initial_item_index = i;
                m_initial_item_text.set(m_items[m_initial_item_index].name.get_string());
                m_display_item_text = m_initial_item_text;
                break;
            }
        }

        m_last_game_engine_type = search_query->game_engine_type;
        if (search_field_changed && m_overridden_item_index == NONE)
        {
            m_overridden_item_index = m_initial_item_index;
        }
    }
}

void c_saved_search_values_list_data_component::clear_items(void)
{
    m_items.clear();
}

void c_saved_search_values_list_data_component::add_item(long value, long string_id, c_cui_update_context * update_context)
{
    c_static_wchar_string<256> name;
    if (update_context->evaluate_string(this, string_id, name.get_buffer(), 256))
    {
        add_item(value, name.get_string());
    }
}

void c_saved_search_values_list_data_component::add_item(long value, wchar_t const * name)
{
    if (!m_items.full())
    {
        s_item * item = &m_items.add_element();
        if (item != NULL)
        {
            item->value = value;
            item->name.set(name);
        }
    }
}

void c_saved_search_values_list_data_component::populate_items_from_campaign_maps(e_campaign_id campaign_id)
{
    e_map_id secondary[k_max_campaign_map_count];
    long map_count = k_max_campaign_map_count;
    long right = m_items.count();

    levels_get_campaign_map_ids(campaign_id, secondary, &map_count);
    for (long i = map_count - 1; i >= 0; --i)
    {
        s_level_datum level;
        if (levels_try_and_get_campaign_map(secondary[i], &level) && level.flags.test(_level_visible_in_ui))
        {
            add_item(level.map_id, level.name);
        }
    }

    long state = m_items.count() - right;
    if (state != 0)
    {
        qsort(&m_items[right], state, sizeof(s_item), campaign_map_item_sort_proc);
    }
}

void c_saved_search_values_list_data_component::populate_items_from_multiplayer_maps(void)
{
    e_map_id map_ids[k_max_multiplayer_map_count];
    long root = k_max_multiplayer_map_count;
    long step = m_items.count();

    levels_get_multiplayer_map_ids(map_ids, &root);
    for (long i = 0; i < root; ++i)
    {
        s_level_datum level;
        if (levels_get_multiplayer_map_is_allowed(map_ids[i])
            && levels_try_and_get_multiplayer_map(map_ids[i], &level)
            && level.flags.test(_level_visible_in_ui))
        {
            add_item(level.map_id, level.name);
        }
    }

    long added_count = m_items.count() - step;
    if (added_count != 0)
    {
        qsort(&m_items[step], added_count, sizeof(s_item), multiplayer_map_item_sort_proc);
    }
}

void c_saved_search_values_list_data_component::populate_items_from_firefight_maps(void)
{
    e_map_id map_ids[k_max_firefight_map_count];
    long map_count = k_max_firefight_map_count;
    long start_count = m_items.count();

    levels_get_firefight_map_ids(map_ids, &map_count);
    for (long i = 0; i < map_count; ++i)
    {
        s_level_datum level;
        if (levels_try_and_get_firefight_map(map_ids[i], &level) && level.flags.test(_level_visible_in_ui))
        {
            add_item(level.map_id, level.name);
        }
    }

    long node = m_items.count() - start_count;
    if (node != 0)
    {
        qsort(&m_items[start_count], node, sizeof(s_item), multiplayer_map_item_sort_proc);
    }
}

int c_saved_search_values_list_data_component::campaign_map_item_sort_proc(void const * lhs, void const * rhs)
{
    int result = 0;
    s_item const * item_a = static_cast<s_item const *>(lhs);
    s_item const * item_b = static_cast<s_item const *>(rhs);
    assert_tag_debug_untracked_jul_11_2011(663, item_a != NULL && item_b != NULL);
    if (item_a->value < item_b->value)
    {
        result = -1;
    }
    else if (item_a->value > item_b->value)
    {
        result = 1;
    }
    else
    {
        result = ustrcmp(item_a->name, item_b->name);
    }
    return result;
}

int c_saved_search_values_list_data_component::multiplayer_map_item_sort_proc(void const * lhs, void const * rhs)
{
    int result = 0;
    s_item const * item_a = static_cast<s_item const *>(lhs);
    s_item const * item_b = static_cast<s_item const *>(rhs);
    assert_tag_debug_untracked_jul_11_2011(690, item_a != NULL && item_b != NULL);
    if (item_a->value == -1)
    {
        result = -1;
    }
    else if (item_b->value == -1)
    {
        result = 1;
    }
    else
    {
        result = ustrcmp(item_a->name, item_b->name);
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
