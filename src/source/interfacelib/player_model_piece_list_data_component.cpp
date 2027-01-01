/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\player_model_piece_list_data_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\game\survival_mode.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_player_model_piece_list_data_component_type_name = 0x001000FA,
    k_player_model_piece_list_data_component_category = 9,

    k_property_driving_controller_index = 0x000E01F0,
    k_property_current_purchase_category = 0x000E01B1,
    k_property_current_base = 0x000E019A,
    k_property_item_count = 0x000E032F,
    k_property_item_family_item_index = 0x000E0374,
    k_property_item_family_display_item_index = 0x000E0373,
    k_property_item_name = 0x000E036B,
    k_property_item_description = 0x000E0336,
    k_property_item_bitmap_reference = 0x000E004C,
    k_property_item_bitmap_frame = 0x000E004B,
    k_property_item_cost = 0x000E032E,
    k_property_item_locked = 0x000E035F,
    k_property_item_purchased = 0x000E037E,
    k_property_item_new = 0x000E036E,
    k_property_item_worn = 0x000E035C,
    k_property_item_sound_reference = 0x000E0387,
    k_property_initial_item_index = 0x000E02E7,

    k_property_flag_read_only = 2,
    k_property_flag_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_model_piece_list_data_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, k_property_flag_read_write, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_piece_list_data_component, c_player_model_piece_list_data_component::t_controller_index_enum, &c_player_model_piece_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_player_model_piece_list_data_component, c_player_model_piece_list_data_component::t_controller_index_enum, &c_player_model_piece_list_data_component::set_driving_controller_index>
    },
    {
        { k_property_current_purchase_category, _cui_property_type_long, k_property_flag_read_write, &g_purchase_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_piece_list_data_component, c_player_model_piece_list_data_component::t_purchase_category_enum, &c_player_model_piece_list_data_component::get_current_purchase_category>,
        cui_set_scalar_property_by_value<c_player_model_piece_list_data_component, c_player_model_piece_list_data_component::t_purchase_category_enum, &c_player_model_piece_list_data_component::set_current_purchase_category>
    },
    {
        { k_property_current_base, _cui_property_type_long, k_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_piece_list_data_component, long, &c_player_model_piece_list_data_component::get_current_base>,
        cui_set_scalar_property_by_value<c_player_model_piece_list_data_component, long, &c_player_model_piece_list_data_component::set_current_base>
    },
    {
        { k_property_item_count, _cui_property_type_long, k_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_piece_list_data_component, long, &c_player_model_piece_list_data_component::get_item_count>,
        NULL
    },
    {
        { k_property_item_family_item_index, _cui_property_type_long, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, long, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_family_item_index>,
        NULL
    },
    {
        { k_property_item_family_display_item_index, _cui_property_type_long, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, long, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_family_display_item_index>,
        NULL
    },
    {
        { k_property_item_name, _cui_property_type_string_id, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, c_cui_string_id, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_name>,
        NULL
    },
    {
        { k_property_item_description, _cui_property_type_string_id, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, c_cui_string_id, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_description>,
        NULL
    },
    {
        { k_property_item_bitmap_reference, _cui_property_type_tag_reference, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_player_model_piece_list_data_component, s_tag_reference, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_bitmap_reference>,
        NULL
    },
    {
        { k_property_item_bitmap_frame, _cui_property_type_long, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, long, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_bitmap_frame>,
        NULL
    },
    {
        { k_property_item_cost, _cui_property_type_long, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, long, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_cost>,
        NULL
    },
    {
        { k_property_item_locked, _cui_property_type_bool, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, bool, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_locked>,
        NULL
    },
    {
        { k_property_item_purchased, _cui_property_type_bool, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, bool, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_purchased>,
        NULL
    },
    {
        { k_property_item_new, _cui_property_type_bool, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, bool, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_new>,
        NULL
    },
    {
        { k_property_item_worn, _cui_property_type_bool, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, bool, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_worn>,
        NULL
    },
    {
        { k_property_item_sound_reference, _cui_property_type_tag_reference, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_piece_list_data_component, &c_player_model_piece_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_piece_list_data_component, s_tag_reference, &c_player_model_piece_list_data_component::get_item_count, &c_player_model_piece_list_data_component::get_item_sound_reference>,
        NULL
    },
    {
        { k_property_initial_item_index, _cui_property_type_long, k_property_flag_read_only, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_reference<c_player_model_piece_list_data_component, long, &c_player_model_piece_list_data_component::get_initial_item_index>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_player_model_piece_list_data_component>::g_instance =
{
    NULL,
    k_player_model_piece_list_data_component_type_name,
    k_player_model_piece_list_data_component_category,
    cui_component_create<c_player_model_piece_list_data_component>,
    cui_component_clone<c_player_model_piece_list_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_model_piece_list_data_component>::g_instance(
    g_player_model_piece_list_data_component_properties,
    NUMBEROF(g_player_model_piece_list_data_component_properties));

/* ---------- public code */

c_player_model_piece_list_data_component::c_player_model_piece_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_player_model_piece_list_data_component>::get(),
        c_cui_class_property_table<c_player_model_piece_list_data_component>::get_instance()),
    m_item_count(NONE),
    m_driving_controller_index(k_any_controller),
    m_current_purchase_category(_purchase_category_none),
    m_current_base(NONE),
    m_initial_item_index(NONE)
{
    memset(m_items, 0, sizeof(m_items));
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

c_player_model_piece_list_data_component::c_player_model_piece_list_data_component(
    c_player_model_piece_list_data_component const & other) :
    c_cui_object_component(other),
    m_item_count(other.m_item_count),
    m_driving_controller_index(other.m_driving_controller_index),
    m_current_purchase_category(other.m_current_purchase_category),
    m_current_base(other.m_current_base),
    m_initial_item_index(other.m_initial_item_index)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
    memcpy(&m_player_configuration, &other.m_player_configuration, sizeof(m_player_configuration));
}

c_player_model_piece_list_data_component::~c_player_model_piece_list_data_component(void)
{
}

c_player_model_piece_list_data_component::t_controller_index_enum c_player_model_piece_list_data_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_player_model_piece_list_data_component::set_driving_controller_index(t_controller_index_enum driving_controller_index)
{
    m_driving_controller_index = driving_controller_index;
}

c_player_model_piece_list_data_component::t_purchase_category_enum c_player_model_piece_list_data_component::get_current_purchase_category(void) const
{
    return t_purchase_category_enum(m_current_purchase_category);
}

void c_player_model_piece_list_data_component::set_current_purchase_category(t_purchase_category_enum current_purchase_category)
{
    m_current_purchase_category = current_purchase_category;
}

long c_player_model_piece_list_data_component::get_current_base(void) const
{
    return m_current_base;
}

void c_player_model_piece_list_data_component::set_current_base(long current_base)
{
    m_current_base = current_base;
}

long c_player_model_piece_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

long c_player_model_piece_list_data_component::get_item_family_item_index(long index) const
{
    return m_items[index].family_item_index;
}

long c_player_model_piece_list_data_component::get_item_family_display_item_index(long index) const
{
    return m_items[index].family_item_index + 1;
}

c_cui_string_id c_player_model_piece_list_data_component::get_item_name(long index) const
{
    return c_cui_string_id(m_items[index].name);
}

c_cui_string_id c_player_model_piece_list_data_component::get_item_description(long index) const
{
    return c_cui_string_id(m_items[index].description);
}

long c_player_model_piece_list_data_component::get_item_bitmap_frame(long index) const
{
    return m_items[index].bitmap_frame;
}

long c_player_model_piece_list_data_component::get_item_cost(long index) const
{
    return m_items[index].cost;
}

bool c_player_model_piece_list_data_component::get_item_locked(long index) const
{
    return m_items[index].locked;
}

bool c_player_model_piece_list_data_component::get_item_purchased(long index) const
{
    return m_items[index].purchased;
}

bool c_player_model_piece_list_data_component::get_item_new(long index) const
{
    return m_items[index].is_new;
}

bool c_player_model_piece_list_data_component::get_item_worn(long index) const
{
    return m_items[index].worn;
}

s_tag_reference c_player_model_piece_list_data_component::get_item_sound_reference(long index) const
{
    return m_items[index].sound_reference;
}

bool c_player_model_piece_list_data_component::get_initial_item_index(long & out_index) const
{
    out_index = m_initial_item_index;
    return true;
}

/* ---------- private code */

void c_player_model_piece_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items();
    }
}

void c_player_model_piece_list_data_component::update_items(void)
{
    if (!VALID_CONTROLLER(m_driving_controller_index))
    {
        static long warning_count = 0;
        if (warning_count++ < 1)
        {
            generate_event(_event_warning, "UI:c_player_model_piece_list_data_component: no driving controller bound, your options will be borked");
        }
    }

    c_player_profile_interface const * player_profile = NULL;
    s_player_configuration player_configuration;
    long default_item_index = 0;
    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        c_controller_interface * controller = controller_get(m_driving_controller_index);
        if (controller->in_use())
        {
            player_profile = controller->get_player_profile_interface();
        }
    }

    if (player_profile != NULL)
    {
        m_initial_item_index = NONE;
        player_profile->get_player_appearance(&player_configuration.client.appearance);
    }
    else
    {
        memset(&player_configuration, 0, sizeof(player_configuration));
    }

    clear_items();

    s_purchasable_family_handle family_handle;
    long family_item_count;
    if (m_current_base == NONE)
    {
        family_item_count = cookie_purchase_get_top_level_item_count_in_category(m_current_purchase_category);
    }
    else
    {
        family_handle = cookie_purchase_get_family_handle(m_current_purchase_category, m_current_base);
        family_item_count = cookie_purchase_get_family_item_count(family_handle);
    }

    for (long item_index = 0; item_index < family_item_count; item_index++)
    {
        s_purchasable_item_handle item_handle;
        if (m_current_base == NONE)
        {
            item_handle = cookie_purchase_get_top_level_item_handle(m_current_purchase_category, item_index);
        }
        else
        {
            item_handle = cookie_purchase_get_family_item_handle(family_handle, item_index);
        }

        s_cookie_purchase_definition const * item_definition = cookie_purchase_item_get_definition(item_handle);
        if (item_definition != NULL && cookie_purchase_item_is_visible(m_driving_controller_index, item_handle))
        {
            bool locked;
            bool worn = false;
            bool is_new;
            bool purchased;
            s_tag_reference sound_reference;
            tag_reference_initialize(&sound_reference);

            if (item_definition->purchase_player_appearance.voices.count != 0)
            {
                long voice_index = cookie_purchase_item_get_voice_selection(item_definition);
                if (voice_index != NONE)
                {
                    s_game_globals * game_globals = scenario_get_game_globals();
                    if (game_globals->survival_mode_globals.index != NONE)
                    {
                        s_survival_mode_globals_definition * survival_globals = static_cast<s_survival_mode_globals_definition *>(
                            tag_get(SURVIVAL_MODE_GLOBALS_DEFINITION_TAG, game_globals->survival_mode_globals.index));
                        if (voice_index >= 0 && voice_index < survival_globals->spartan_voices.count)
                        {
                            s_survival_spartan_voice * voice = static_cast<s_survival_spartan_voice *>(
                                tag_block_get_element_with_size(&survival_globals->spartan_voices, voice_index, sizeof(s_survival_spartan_voice)));
                            if (!player_configuration.client.appearance.flags.test(_player_appearance_female_voice_bit))
                            {
                                sound_reference = voice->male_preview_sound;
                            }
                            else
                            {
                                sound_reference = voice->female_preview_sound;
                            }
                        }
                    }
                }
            }

            locked = !cookie_purchase_item_is_purchasable_prerequisites(m_driving_controller_index, item_handle);
            purchased = cookie_purchase_item_is_owned(m_driving_controller_index, item_handle);

            if (player_profile != NULL)
            {
                long absolute_index = cookie_purchase_item_get_absolute_index(item_handle);
                is_new = (absolute_index == NONE) ? false : !player_profile->get_viewed_purchase_flags().test(absolute_index);
            }

            if (m_initial_item_index == NONE)
            {
                if (cookie_purchase_item_is_worn(item_handle, &player_configuration))
                {
                    worn = true;
                    m_initial_item_index = m_item_count;
                }
                if (item_definition->flags.test(_cookie_purchase_flag_default))
                {
                    default_item_index = m_item_count;
                }
            }

            add_item(
                item_index,
                item_definition->display_name,
                item_definition->display_description,
                &item_definition->display_bitmap,
                item_definition->sprite_index,
                item_definition->cookie_cost,
                locked,
                purchased,
                is_new,
                worn,
                &sound_reference);
        }
    }

    if (m_initial_item_index == NONE)
    {
        m_initial_item_index = default_item_index;
    }
}

void c_player_model_piece_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_player_model_piece_list_data_component::add_item(
    long family_item_index,
    long name,
    long description,
    s_tag_reference const * bitmap_reference,
    long bitmap_frame,
    long cost,
    bool locked,
    bool purchased,
    bool is_new,
    bool worn,
    s_tag_reference const * sound_reference)
{
    if (static_cast<unsigned long>(m_item_count) < k_maximum_item_count)
    {
        m_items[m_item_count].family_item_index = family_item_index;
        m_items[m_item_count].name = name;
        m_items[m_item_count].description = description;
        m_items[m_item_count].bitmap_reference = *bitmap_reference;
        m_items[m_item_count].bitmap_frame = bitmap_frame;
        m_items[m_item_count].cost = cost;
        m_items[m_item_count].purchased = purchased;
        m_items[m_item_count].locked = locked;
        m_items[m_item_count].is_new = is_new;
        m_items[m_item_count].worn = worn;
        m_items[m_item_count].sound_reference = *sound_reference;
        m_item_count++;
    }
}
