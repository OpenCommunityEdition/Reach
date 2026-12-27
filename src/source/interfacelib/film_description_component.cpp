/* ---------- headers */

#include "interfacelib\film_description_component.h"
#include "omaha\interface\cui\cui_component_description.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_film_description_component_type_name = 0x00100077,
    k_film_description_component_category = 9
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_film_description_component>::g_instance =
{
    NULL,
    k_film_description_component_type_name,
    k_film_description_component_category,
    cui_component_create<c_film_description_component>,
    cui_component_clone<c_film_description_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_film_description_component>::g_instance(
    NULL,
    0);

/* ---------- public code */

c_film_description_component::c_film_description_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_film_description_component>::get(),
        c_cui_class_property_table<c_film_description_component>::get_instance()),
    m_description(),
    m_options()
{
    memset(&m_options, 0, sizeof(m_options));
}

c_film_description_component::c_film_description_component(c_film_description_component const & other) :
    c_cui_object_component(other),
    m_description(other.m_description),
    m_options(other.m_options)
{
}

/* ---------- private code */
