/* ---------- headers */

#include <stddef.h>

#include "interfacelib\nag_message_data_component.h"

#include "omaha\interface\components\nag_message_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_nag_message.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"

/* ---------- constants */

enum
{
    k_nag_message_data_component_type_name = 0x001000C6,
    k_nag_message_data_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_nag_message_data_component_properties[] =
{
    {
        { 0x000E0642, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, wchar_t const *, &c_nag_message_data_component::get_title_text>,
        0
    },
    {
        { 0x000E02BD, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, wchar_t const *, &c_nag_message_data_component::get_header_text>,
        0
    },
    {
        { 0x000E0004, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, wchar_t const *, &c_nag_message_data_component::get_accept_text>,
        0
    },
    {
        { 0x000E06AC, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, wchar_t const *, &c_nag_message_data_component::get_wait_text>,
        0
    },
    {
        { 0x000E043B, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, wchar_t const *, &c_nag_message_data_component::get_message_text>,
        0
    },
    {
        { 0x000E0454, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, long, &c_nag_message_data_component::get_message_id>,
        0
    },
    {
        { 0x000E0307, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, bool, &c_nag_message_data_component::get_is_global_message>,
        0
    },
    {
        { 0x000E050F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, long, &c_nag_message_data_component::get_prevent_dismissal_duration>,
        0
    },
    {
        { 0x000E0297, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, bool, &c_nag_message_data_component::has_marketplace_offer_id>,
        0
    },
    {
        { 0x000E03D1, _cui_property_type_qword, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_nag_message_data_component, unsigned __int64, &c_nag_message_data_component::get_marketplace_offer_id>,
        0
    },
};

s_cui_component_description const c_cui_class_component_description<c_nag_message_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_nag_message_data_component_type_name,
    k_nag_message_data_component_category,
    &cui_component_create<c_nag_message_data_component>,
    &cui_component_clone<c_nag_message_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_nag_message_data_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_nag_message_data_component_properties,
    sizeof(g_nag_message_data_component_properties) / sizeof(g_nag_message_data_component_properties[0]));

/* ---------- public code */

c_nag_message_data_component::c_nag_message_data_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_nag_message_data_component>::get(),
        c_cui_class_property_table<c_nag_message_data_component>::get_instance())
{
}

c_nag_message_data_component::c_nag_message_data_component(c_nag_message_data_component const & other) :
    c_screen_pipe_client_component(other)
{
}

c_cui_nag_message_pipe * c_nag_message_data_component::get_pipe(void) const
{
    c_nag_message_pipe_component const * pipe_component =
        cui_dynamic_cast<c_nag_message_pipe_component const *>(get_pipe_component());
    return pipe_component != 0 ? pipe_component->get_pipe() : 0;
}

wchar_t const * c_nag_message_data_component::get_title_text(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? pipe->m_parameters.header : 0;
}

wchar_t const * c_nag_message_data_component::get_header_text(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? reinterpret_cast<wchar_t const *>(reinterpret_cast<unsigned char const *>(&pipe->m_parameters) - (-static_cast<long>(offsetof(s_cui_nag_message_parameters, subheader)))) : 0;
}

wchar_t const * c_nag_message_data_component::get_accept_text(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? reinterpret_cast<wchar_t const *>(reinterpret_cast<unsigned char const *>(&pipe->m_parameters) - (-static_cast<long>(offsetof(s_cui_nag_message_parameters, option_a)))) : 0;
}

wchar_t const * c_nag_message_data_component::get_wait_text(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? reinterpret_cast<wchar_t const *>(reinterpret_cast<unsigned char const *>(&pipe->m_parameters) - (-static_cast<long>(offsetof(s_cui_nag_message_parameters, option_b)))) : 0;
}

wchar_t const * c_nag_message_data_component::get_message_text(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? reinterpret_cast<wchar_t const *>(reinterpret_cast<unsigned char const *>(&pipe->m_parameters) - (-static_cast<long>(offsetof(s_cui_nag_message_parameters, message)))) : 0;
}

long c_nag_message_data_component::get_message_id(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? pipe->m_parameters.unknown_980 : -1;
}

bool c_nag_message_data_component::get_is_global_message(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? pipe->m_parameters.unknown_990 : false;
}

bool c_nag_message_data_component::has_marketplace_offer_id(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? (pipe->m_parameters.unknown_988 != 0ULL) : false;
}

unsigned __int64 c_nag_message_data_component::get_marketplace_offer_id(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? pipe->m_parameters.unknown_988 : 0;
}

long c_nag_message_data_component::get_prevent_dismissal_duration(void) const
{
    c_cui_nag_message_pipe * pipe = get_pipe();
    return pipe != 0 ? pipe->m_parameters.unknown_984 : 0;
}

/* ---------- private code */
