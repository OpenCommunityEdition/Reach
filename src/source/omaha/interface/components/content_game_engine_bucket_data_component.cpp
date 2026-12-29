/* ---------- headers */

#include "omaha\interface\components\content_game_engine_bucket_data_component.h"

#include "interfacelib\cui_bool_property.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry k_content_game_engine_bucket_data_component_properties[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 0x3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_game_engine_bucket_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_content_game_engine_bucket_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_content_game_engine_bucket_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_content_game_engine_bucket_data_component::set_controller_index>,
    },
    {
        { 0x000E05B0, _cui_property_type_bool, 0x3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_game_engine_bucket_data_component,
            bool,
            &c_content_game_engine_bucket_data_component::get_show_megalo>,
        cui_set_scalar_property_by_value<
            c_content_game_engine_bucket_data_component,
            bool,
            &c_content_game_engine_bucket_data_component::set_show_megalo>,
    },
    {
        { 0x000E05AF, _cui_property_type_bool, 0x3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_game_engine_bucket_data_component,
            bool,
            &c_content_game_engine_bucket_data_component::get_show_forge>,
        cui_set_scalar_property_by_value<
            c_content_game_engine_bucket_data_component,
            bool,
            &c_content_game_engine_bucket_data_component::set_show_forge>,
    },
    {
        { 0x000E05AE, _cui_property_type_bool, 0x3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_game_engine_bucket_data_component,
            bool,
            &c_content_game_engine_bucket_data_component::get_show_firefight>,
        cui_set_scalar_property_by_value<
            c_content_game_engine_bucket_data_component,
            bool,
            &c_content_game_engine_bucket_data_component::set_show_firefight>,
    },
    {
        { 0x000E05AD, _cui_property_type_bool, 0x3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_game_engine_bucket_data_component,
            bool,
            &c_content_game_engine_bucket_data_component::get_show_campaign>,
        cui_set_scalar_property_by_value<
            c_content_game_engine_bucket_data_component,
            bool,
            &c_content_game_engine_bucket_data_component::set_show_campaign>,
    },
    {
        { 0x000E0160, _cui_property_type_long, 0x2, &g_content_controller_state_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_game_engine_bucket_data_component,
            c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>,
            &c_content_game_engine_bucket_data_component::get_controller_content_state>,
        0,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 0x2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_game_engine_bucket_data_component,
            bool,
            &c_content_game_engine_bucket_data_component::is_busy>,
        0,
    },
    {
        { 0x000E0059, _cui_property_type_long, 0x2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_content_game_engine_bucket_data_component,
            long,
            &c_content_game_engine_bucket_data_component::get_bucket_count>,
        0,
    },
    {
        { 0x000E005C, _cui_property_type_long, 0x2, &g_game_engine_type_enum_table },
        cui_object_component_get_property_element_count<
            c_content_game_engine_bucket_data_component,
            &c_content_game_engine_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_content_game_engine_bucket_data_component,
            c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>,
            &c_content_game_engine_bucket_data_component::get_bucket_count,
            &c_content_game_engine_bucket_data_component::get_bucket_game_engine_type>,
        0,
    },
    {
        { 0x000E005F, _cui_property_type_long, 0x2, 0 },
        cui_object_component_get_property_element_count<
            c_content_game_engine_bucket_data_component,
            &c_content_game_engine_bucket_data_component::get_bucket_count>,
        cui_get_array_property_element_by_return_value<
            c_content_game_engine_bucket_data_component,
            unsigned long,
            &c_content_game_engine_bucket_data_component::get_bucket_count,
            &c_content_game_engine_bucket_data_component::get_bucket_item_count>,
        0,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_content_game_engine_bucket_data_component>::g_instance(
    c_cui_class_property_table<c_content_item_filter_component>::get_instance(),
    k_content_game_engine_bucket_data_component_properties,
    NUMBEROF(k_content_game_engine_bucket_data_component_properties));

/* ---------- public code */

bool c_content_game_engine_bucket_data_component::s_on_enumerate_content::operator()(
    s_content_enumeration_result const * enumeration_result)
{
    assert_decomp(
        enumeration_result,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\content_game_engine_bucket_data_component.cpp",
        191);
    m_data->on_enumerate_content(*enumeration_result);
    return true;
}

c_content_game_engine_bucket_data_component::c_content_change_listener::c_content_change_listener(void) :
    m_bucket_data(0)
{
}

void c_content_game_engine_bucket_data_component::c_content_change_listener::set_bucket_data(
    c_content_game_engine_bucket_data_component * bucket_data)
{
    m_bucket_data = bucket_data;
}

void c_content_game_engine_bucket_data_component::c_content_change_listener::handle_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_bucket_data != 0)
    {
        m_bucket_data->handle_content_addition(controller_index, enumeration_result);
    }
}

void c_content_game_engine_bucket_data_component::c_content_change_listener::handle_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (m_bucket_data != 0)
    {
        m_bucket_data->handle_content_deletion(controller_index, enumeration_result);
    }
}

c_content_game_engine_bucket_data_component::s_bucket::s_bucket(e_game_engine_type game_engine_type) :
    m_game_engine_type(game_engine_type),
    m_item_count(0)
{
}

c_content_game_engine_bucket_data_component::c_content_game_engine_bucket_data_component(void) :
    c_content_item_filter_component(
        c_cui_class_component_description<c_content_game_engine_bucket_data_component>::get(),
        c_cui_class_property_table<c_content_game_engine_bucket_data_component>::get_instance()),
    m_show_megalo(true),
    m_show_forge(true),
    m_show_firefight(true),
    m_show_campaign(true),
    m_controller_index(k_no_controller),
    m_previous_controller_index(k_no_controller),
    m_controller_content_state(_content_controller_state_none),
    m_buckets(),
    m_enumerator(),
    m_content_change_listener()
{
    m_content_change_listener.set_bucket_data(this);
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>
c_content_game_engine_bucket_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

void c_content_game_engine_bucket_data_component::set_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index)
{
    m_controller_index = controller_index;
}

bool c_content_game_engine_bucket_data_component::is_busy(void) const
{
    return m_enumerator.is_busy();
}

bool c_content_game_engine_bucket_data_component::get_show_megalo(void) const
{
    return m_show_megalo;
}

void c_content_game_engine_bucket_data_component::set_show_megalo(bool show_megalo)
{
    m_show_megalo = show_megalo;
}

bool c_content_game_engine_bucket_data_component::get_show_forge(void) const
{
    return m_show_forge;
}

void c_content_game_engine_bucket_data_component::set_show_forge(bool show_forge)
{
    m_show_forge = show_forge;
}

bool c_content_game_engine_bucket_data_component::get_show_firefight(void) const
{
    return m_show_firefight;
}

void c_content_game_engine_bucket_data_component::set_show_firefight(bool show_firefight)
{
    m_show_firefight = show_firefight;
}

bool c_content_game_engine_bucket_data_component::get_show_campaign(void) const
{
    return m_show_campaign;
}

void c_content_game_engine_bucket_data_component::set_show_campaign(bool show_campaign)
{
    m_show_campaign = show_campaign;
}

c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver>
c_content_game_engine_bucket_data_component::get_controller_content_state(void) const
{
    return m_controller_content_state;
}

long c_content_game_engine_bucket_data_component::get_bucket_count(void) const
{
    return m_buckets.size();
}

c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver>
c_content_game_engine_bucket_data_component::get_bucket_game_engine_type(long bucket_index) const
{
    return m_buckets[bucket_index].m_game_engine_type;
}

unsigned long c_content_game_engine_bucket_data_component::get_bucket_item_count(long bucket_index) const
{
    return m_buckets[bucket_index].m_item_count;
}

void c_content_game_engine_bucket_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    e_content_controller_state controller_state = VALID_CONTROLLER(m_controller_index)
        ? content_get_controller_state(m_controller_index)
        : _content_controller_state_none;

    if (m_controller_index != m_previous_controller_index || controller_state != m_controller_content_state)
    {
        m_previous_controller_index = m_controller_index;
        m_controller_content_state = controller_state;
        m_buckets.clear();
        m_enumerator.reset();
    }

    if (!m_enumerator.is_busy()
        && !m_enumerator.is_complete()
        && VALID_CONTROLLER(m_controller_index)
        && controller_state == _content_controller_state_ready)
    {
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> content_types;
        initialize_buckets();
        content_types.set(_content_item_type_screenshot, true);
        content_types.set(_content_item_type_film, true);
        content_types.set(_content_item_type_film_clip, true);
        content_types.set(_content_item_type_map_variant, true);
        content_types.set(_content_item_type_game_variant, true);
        m_enumerator.start(m_controller_index, content_types);
    }

    m_enumerator.update(s_on_enumerate_content(this));
}

/* ---------- private code */

void c_content_game_engine_bucket_data_component::initialize_buckets(void)
{
    if (m_show_megalo)
    {
        m_buckets.push_back(s_bucket(_game_engine_type_megalogamengine));
    }
    if (m_show_forge)
    {
        m_buckets.push_back(s_bucket(_game_engine_type_sandbox));
    }
    if (m_show_firefight)
    {
        m_buckets.push_back(s_bucket(_game_engine_type_survival));
    }
    if (m_show_campaign)
    {
        m_buckets.push_back(s_bucket(_game_engine_type_campaign));
    }
}

c_content_game_engine_bucket_data_component::s_bucket *
c_content_game_engine_bucket_data_component::find_bucket(e_game_engine_type game_engine_type)
{
    s_bucket * found_bucket = 0;
    for (s_bucket * bucket = m_buckets.begin(); bucket != m_buckets.end(); ++bucket)
    {
        if (bucket->m_game_engine_type == game_engine_type)
        {
            found_bucket = bucket;
            break;
        }
    }
    return found_bucket;
}

void c_content_game_engine_bucket_data_component::on_enumerate_content(
    s_content_enumeration_result const & enumeration_result)
{
    if (filter_mini_metadata(&enumeration_result.mini_metadata))
    {
        // Matches the split addi rX, rY, 0x138; addi r3, rX, 0x02 pattern in Reach
        // (see content_item_data_component.cpp, firefight_game_variant_data_component.cpp).
        s_bucket * bucket = find_bucket(
            *reinterpret_cast<c_content_item_game_engine_type const *>(
                reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)));
        if (bucket != 0)
        {
            bucket->m_item_count++;
        }
    }
}

void c_content_game_engine_bucket_data_component::handle_content_addition(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (controller_index == m_controller_index && !m_enumerator.is_busy())
    {
        on_enumerate_content(enumeration_result);
    }
}

void c_content_game_engine_bucket_data_component::handle_content_deletion(
    e_controller_index controller_index,
    s_content_enumeration_result const & enumeration_result)
{
    if (controller_index == m_controller_index
        && !m_enumerator.is_busy()
        && filter_mini_metadata(&enumeration_result.mini_metadata))
    {
        // Matches the split addi rX, rY, 0x138; addi r3, rX, 0x02 pattern in Reach
        // (see content_item_data_component.cpp, firefight_game_variant_data_component.cpp).
        s_bucket * bucket = find_bucket(
            *reinterpret_cast<c_content_item_game_engine_type const *>(
                reinterpret_cast<unsigned char const *>(&enumeration_result.mini_metadata) - (-0x02)));
        if (bucket != 0 && bucket->m_item_count != 0)
        {
            bucket->m_item_count--;
        }
    }
}

// Explicit template instantiation anchor for cui_component_create.
template c_cui_component * cui_component_create<c_content_game_engine_bucket_data_component>(void);
