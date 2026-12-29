/* ---------- headers */

#include "interfacelib\map_data_component.h"

#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\language.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\main\levels.h"
#include "omaha\main\main.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

static long const k_locked_map_name_string_id = 0x000204A9;
static long const k_locked_map_description_string_id = 0x000204AA;

/* ---------- definitions */

typedef c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> t_campaign_difficulty_level_enum;
typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
typedef c_enum<e_map_type, char, _map_type_none, k_map_type_count> t_map_type_enum;

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_map_type_enum_entries[] =
{
    { _map_type_none, -1 },
    { _map_type_campaign, -1 },
    { _map_type_multiplayer, -1 },
    { _map_type_firefight, -1 }
};

static c_cui_long_property_enum_table g_map_type_enum_table(
    g_map_type_enum_entries,
    NUMBEROF(g_map_type_enum_entries));

static s_cui_object_property_table_entry g_map_data_component_properties[] =
{
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_map_data_component, long, &c_map_data_component::get_item_count>,
        0
    },
    {
        { 0x000E01A8, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_map_data_component, long, &c_map_data_component::get_current_map_index>,
        0
    },
    {
        { 0x000E035F, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_map_data_component, &c_map_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_map_data_component, bool, &c_map_data_component::get_item_count, &c_map_data_component::is_item_locked>,
        0
    },
    {
        { 0x000E033B, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_map_data_component, &c_map_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_map_data_component, bool, &c_map_data_component::get_item_count, &c_map_data_component::is_item_dlc>,
        0
    },
    {
        { 0x000E0362, _cui_property_type_qword, 2, 0 },
        cui_object_component_get_property_element_count<c_map_data_component, &c_map_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_map_data_component, unsigned __int64, &c_map_data_component::get_item_count, &c_map_data_component::get_item_marketplace_offer_id>,
        0
    },
    {
        { 0x000E0325, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        cui_object_component_get_property_element_count<c_map_data_component, &c_map_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_map_data_component, t_campaign_difficulty_level_enum, &c_map_data_component::get_item_count, &c_map_data_component::get_item_best_completion_difficulty_solo>,
        0
    },
    {
        { 0x000E0324, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        cui_object_component_get_property_element_count<c_map_data_component, &c_map_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_map_data_component, t_campaign_difficulty_level_enum, &c_map_data_component::get_item_count, &c_map_data_component::get_item_best_completion_difficulty_coop>,
        0
    },
    {
        { 0x000E0361, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_map_data_component, &c_map_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_map_data_component, long, &c_map_data_component::get_item_count, &c_map_data_component::get_item_map_id>,
        0
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_map_data_component, &c_map_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_map_data_component, wchar_t const *, &c_map_data_component::get_item_count, &c_map_data_component::get_item_name>,
        0
    },
    {
        { 0x000E0336, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_map_data_component, &c_map_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_map_data_component, wchar_t const *, &c_map_data_component::get_item_count, &c_map_data_component::get_item_description>,
        0
    },
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_map_data_component, t_controller_index_enum, &c_map_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_map_data_component, t_controller_index_enum, &c_map_data_component::set_controller_index>
    },
    {
        { 0x000E03CD, _cui_property_type_long, 3, &g_map_type_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_map_data_component, t_map_type_enum, &c_map_data_component::get_map_type>,
        cui_set_scalar_property_by_value<c_map_data_component, t_map_type_enum, &c_map_data_component::set_map_type>
    }
};

s_cui_component_description const c_cui_class_component_description<c_map_data_component>::g_instance =
{
    0,
    0x001000B4,
    9,
    &cui_component_create<c_map_data_component>,
    &cui_component_clone<c_map_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_map_data_component>::g_instance(
    g_map_data_component_properties,
    NUMBEROF(g_map_data_component_properties));

/* ---------- public code */

c_map_data_component::s_item::s_item(e_map_id map_id, wchar_t const * name, wchar_t const * description) :
    map_id(map_id),
    name(name),
    description(description),
    is_locked(false),
    is_dlc(false),
    marketplace_offer_id(0),
    best_completion_difficulty_solo(static_cast<e_campaign_difficulty_level>(-1)),
    best_completion_difficulty_coop(static_cast<e_campaign_difficulty_level>(-1))
{
}

c_map_data_component::s_item::s_item(e_map_id map_id, wchar_t const * name, wchar_t const * description, bool locked) :
    map_id(map_id),
    name(name),
    description(description),
    is_locked(locked),
    is_dlc(false),
    marketplace_offer_id(0),
    best_completion_difficulty_solo(static_cast<e_campaign_difficulty_level>(-1)),
    best_completion_difficulty_coop(static_cast<e_campaign_difficulty_level>(-1))
{
}

c_map_data_component::s_item::s_item(e_map_id map_id, wchar_t const * name, wchar_t const * description, unsigned __int64 marketplace_offer_id) :
    map_id(map_id),
    name(name),
    description(description),
    is_locked(false),
    is_dlc(true),
    marketplace_offer_id(marketplace_offer_id),
    best_completion_difficulty_solo(static_cast<e_campaign_difficulty_level>(-1)),
    best_completion_difficulty_coop(static_cast<e_campaign_difficulty_level>(-1))
{
}

c_map_data_component::c_map_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_map_data_component>::get(),
        c_cui_class_property_table<c_map_data_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_map_type(_map_type_campaign),
    m_items(),
    m_current_map_index(-1)
{
}

long c_map_data_component::get_item_count(void) const
{
    return m_items.size();
}

long c_map_data_component::get_current_map_index(void) const
{
    return m_current_map_index;
}

bool c_map_data_component::is_item_locked(long index) const
{
    return m_items[index].is_locked;
}

bool c_map_data_component::is_item_dlc(long index) const
{
    return m_items[index].is_dlc;
}

unsigned __int64 c_map_data_component::get_item_marketplace_offer_id(long index) const
{
    return m_items[index].marketplace_offer_id;
}

t_campaign_difficulty_level_enum c_map_data_component::get_item_best_completion_difficulty_solo(long index) const
{
    return m_items[index].best_completion_difficulty_solo;
}

t_campaign_difficulty_level_enum c_map_data_component::get_item_best_completion_difficulty_coop(long index) const
{
    return m_items[index].best_completion_difficulty_coop;
}

long c_map_data_component::get_item_map_id(long index) const
{
    return m_items[index].map_id;
}

wchar_t const * c_map_data_component::get_item_name(long index) const
{
    return m_items[index].name;
}

wchar_t const * c_map_data_component::get_item_description(long index) const
{
    return m_items[index].description;
}

t_controller_index_enum c_map_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

void c_map_data_component::set_controller_index(t_controller_index_enum controller_index)
{
    m_controller_index = controller_index;
}

t_map_type_enum c_map_data_component::get_map_type(void) const
{
    return m_map_type;
}

void c_map_data_component::set_map_type(t_map_type_enum map_type)
{
    m_map_type = map_type;
}

void c_map_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    m_items.clear();

    switch (m_map_type)
    {
        case _map_type_campaign:
            if (VALID_CONTROLLER(m_controller_index))
            {
                update_campaign(_campaign_id_default);
            }
            break;

        case _map_type_firefight:
            update_firefight();
            break;

        case _map_type_multiplayer:
            update_multiplayer();
            break;
    }

    m_current_map_index = -1;
    if (!m_items.empty())
    {
        e_campaign_id campaign_id = _campaign_id_default;
        e_map_id map_id = _map_id_none;
        if (user_interface_squad_get_map(&campaign_id, &map_id))
        {
            for (unsigned int index = 0; index < m_items.size(); index++)
            {
                if (m_items[index].map_id == map_id)
                {
                    m_current_map_index = index;
                    break;
                }
            }
        }
    }
}

/* ---------- private code */

void c_map_data_component::update_campaign(e_campaign_id campaign_id)
{
    c_player_profile_interface const * player_profile = controller_get(m_controller_index)->get_player_profile_interface();
    e_map_id map_ids[k_max_item_count];
    long map_count = k_max_item_count;
    bool has_unlocked_map = false;

    levels_get_campaign_map_ids(campaign_id, map_ids, &map_count);

    for (long index = map_count - 1; index >= 0; index--)
    {
        s_level_datum level_data;
        e_map_id map_id = map_ids[index];
        if (levels_try_and_get_campaign_map(map_id, &level_data) && level_data.flags.test(_level_visible_in_ui))
        {
            if (index == 0 ||
                player_profile->player_campaign_progress_test_map(static_cast<short>(index)) ||
                levels_map_id_is_fake(map_id))
            {
                s_item item(map_id, level_data.name, level_data.description);
                for (long difficulty_index = 0; difficulty_index < k_campaign_difficulty_levels_count; difficulty_index++)
                {
                    e_campaign_difficulty_level difficulty = static_cast<e_campaign_difficulty_level>(difficulty_index);
                    if (player_profile->get_map_completed_at_difficulty_level(_campaign_game_mode_solo, index, difficulty))
                    {
                        item.best_completion_difficulty_solo = difficulty;
                    }
                    if (player_profile->get_map_completed_at_difficulty_level(_campaign_game_mode_coop, index, difficulty))
                    {
                        item.best_completion_difficulty_coop = difficulty;
                    }
                }
                m_items.push_back(item);
                has_unlocked_map = true;
            }
            else if (has_unlocked_map)
            {
                c_static_wchar_string<1024> locked_name;
                c_static_wchar_string<1024> locked_description;
                if (user_interface_global_string_get(k_locked_map_name_string_id, &locked_name) &&
                    user_interface_global_string_get(k_locked_map_description_string_id, &locked_description))
                {
                    m_items.push_back(s_item(map_id, locked_name, locked_description, true));
                }
            }
        }
    }

    if (!m_items.empty())
    {
        qsort_elements(m_items.begin(), m_items.size(), sizeof(s_item), compare_campaign_items_sort, 0);
    }
}

void c_map_data_component::update_multiplayer(void)
{
    e_map_id map_ids[50];
    long map_count = NUMBEROF(map_ids);
    levels_get_multiplayer_map_ids(map_ids, &map_count);

    for (long index = 0; index < map_count; index++)
    {
        e_map_id map_id = map_ids[index];
        if (levels_get_multiplayer_map_is_allowed(map_id))
        {
            s_level_datum level_datum;
            if (levels_try_and_get_multiplayer_map(map_id, &level_datum) && level_datum.flags.test(_level_visible_in_ui))
            {
                m_items.push_back(s_item(map_id, level_datum.name, level_datum.description));
            }
        }
    }

    if (network_lsp_dlc_map_manifest_ready())
    {
        long pack_count = network_lsp_dlc_get_manifest_map_pack_count();
        for (long pack_index = 0; pack_index < pack_count; pack_index++)
        {
            s_network_lsp_dlc_map_pack map_pack;
            if (network_lsp_dlc_get_manifest_map_pack_data(pack_index, &map_pack))
            {
                e_language language = get_current_language();
                for (long map_index = 0; map_index < map_pack.map_count; map_index++)
                {
                    e_map_id map_id = map_pack.map_ids[map_index];
                    s_level_datum level;
                    s_network_lsp_dlc_map lsp_dlc_map;
                    if (!levels_try_and_get_multiplayer_map(map_id, &level) &&
                        network_lsp_dlc_get_map_data(map_id, &lsp_dlc_map) &&
                        *reinterpret_cast<long const *>(lsp_dlc_map.m_reserved_000) == _map_type_multiplayer)
                    {
                        m_items.push_back(s_item(
                            map_id,
                            lsp_dlc_map.names[language],
                            lsp_dlc_map.descriptions[language],
                            *reinterpret_cast<unsigned __int64 const *>(lsp_dlc_map.m_reserved_f48)));
                    }
                }
            }
        }
    }

    if (!m_items.empty())
    {
        qsort_elements(m_items.begin(), m_items.size(), sizeof(s_item), compare_items_sort, 0);
    }
}

void c_map_data_component::update_firefight(void)
{
    e_map_id map_ids[k_max_item_count];
    long map_count = NUMBEROF(map_ids);
    levels_get_firefight_map_ids(map_ids, &map_count);

    for (long index = 0; index < map_count; index++)
    {
        e_map_id map_id = map_ids[index];
        s_level_datum level_datum;
        if (levels_try_and_get_firefight_map(map_id, &level_datum) && level_datum.flags.test(_level_visible_in_ui))
        {
            m_items.push_back(s_item(map_id, level_datum.name, level_datum.description));
        }
    }

    if (network_lsp_dlc_map_manifest_ready())
    {
        long pack_count = network_lsp_dlc_get_manifest_map_pack_count();
        for (long pack_index = 0; pack_index < pack_count; pack_index++)
        {
            s_network_lsp_dlc_map_pack map_pack;
            if (network_lsp_dlc_get_manifest_map_pack_data(pack_index, &map_pack))
            {
                e_language language = get_current_language();
                for (long map_index = 0; map_index < map_pack.map_count; map_index++)
                {
                    e_map_id map_id = map_pack.map_ids[map_index];
                    s_level_datum level;
                    s_network_lsp_dlc_map lsp_dlc_map;
                    if (!levels_try_and_get_firefight_map(map_id, &level) &&
                        network_lsp_dlc_get_map_data(map_id, &lsp_dlc_map) &&
                        *reinterpret_cast<long const *>(lsp_dlc_map.m_reserved_000) == _map_type_firefight)
                    {
                        m_items.push_back(s_item(
                            map_id,
                            lsp_dlc_map.names[language],
                            lsp_dlc_map.descriptions[language],
                            *reinterpret_cast<unsigned __int64 const *>(lsp_dlc_map.m_reserved_f48)));
                    }
                }
            }
        }
    }

    if (!m_items.empty())
    {
        qsort_elements(m_items.begin(), m_items.size(), sizeof(s_item), compare_items_sort, 0);
    }
}

bool c_map_data_component::compare_campaign_items_sort(void const * a, void const * b, void const * context)
{
    s_item const * left_item = static_cast<s_item const *>(a);
    s_item const * right_item = static_cast<s_item const *>(b);
    long comparison = left_item->map_id - right_item->map_id;
    if (comparison == 0)
    {
        comparison = ustrcmp(left_item->name.get_string(), right_item->name.get_string());
    }
    return comparison > 0;
}

bool c_map_data_component::compare_items_sort(void const * a, void const * b, void const * context)
{
    s_item const * left_item = static_cast<s_item const *>(a);
    s_item const * right_item = static_cast<s_item const *>(b);
    return ustrcmp(left_item->name.get_string(), right_item->name.get_string()) > 0;
}
