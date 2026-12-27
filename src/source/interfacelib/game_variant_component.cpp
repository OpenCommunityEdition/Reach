/* ---------- headers */

#include "interfacelib\game_variant_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_game_variant_component_type_name = 0x000001C9,
    k_game_variant_component_category = 9
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_game_variant_component>::g_instance =
{
    NULL,
    k_game_variant_component_type_name,
    k_game_variant_component_category,
    cui_component_create<c_game_variant_component>,
    cui_component_clone<c_game_variant_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_game_variant_component>::g_instance(
    NULL,
    0);

/* ---------- public code */

c_game_variant_component::c_game_variant_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_game_variant_component>::get(),
        c_cui_class_property_table<c_game_variant_component>::get_instance()),
    m_game_variant(),
    m_owned_content_item()
{
}

c_game_variant_component::c_game_variant_component(c_game_variant_component const & other) :
    c_cui_object_component(other),
    m_game_variant(),
    m_owned_content_item()
{
    m_game_variant.copy_from_unsafe(&other.m_game_variant);
}

/* ---------- private code */
