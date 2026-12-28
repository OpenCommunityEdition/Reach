/* ---------- headers */

#include "interfacelib\emblem_info_reader_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\game\player_control.h"

/* ---------- constants */

enum
{
    k_emblem_info_reader_component_type_name = 0x00100042,
    k_emblem_info_reader_component_category = 9
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_emblem_info_reader_component_properties[] =
{
    {
        { 0x000E01FC, _cui_property_type_emblem_info, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, s_emblem_info, &c_emblem_info_component_base::get_emblem_info>,
        cui_set_scalar_property_by_const_reference<c_emblem_info_component_base, s_emblem_info, &c_emblem_info_component_base::set_emblem_info>
    },
    {
        { 0x000E04A7, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, c_emblem_info_flags, &c_emblem_info_component_base::get_emblem_flags>,
        NULL
    },
    {
        { 0x000E04AD, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, long, &c_emblem_info_component_base::get_foreground_emblem_index>,
        NULL
    },
    {
        { 0x000E0492, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, long, &c_emblem_info_component_base::get_background_emblem_index>,
        NULL
    },
    {
        { 0x000E04D4, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_emblem_info_component_base, argb_color, &c_emblem_info_component_base::get_primary_emblem_color>,
        NULL
    },
    {
        { 0x000E04D5, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, c_emblem_player_color_index, &c_emblem_info_component_base::get_primary_emblem_color_index>,
        NULL
    },
    {
        { 0x000E04E1, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_emblem_info_component_base, argb_color, &c_emblem_info_component_base::get_secondary_emblem_color>,
        NULL
    },
    {
        { 0x000E04E2, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, c_emblem_player_color_index, &c_emblem_info_component_base::get_secondary_emblem_color_index>,
        NULL
    },
    {
        { 0x000E0490, _cui_property_type_argb_color, 2, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_emblem_info_component_base, argb_color, &c_emblem_info_component_base::get_background_emblem_color>,
        NULL
    },
    {
        { 0x000E0491, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, c_emblem_player_color_index, &c_emblem_info_component_base::get_background_emblem_color_index>,
        NULL
    },
    {
        { 0x000E04AE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, bool, &c_emblem_info_component_base::get_foreground_toggle>,
        NULL
    },
    {
        { 0x000E04AC, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, bool, &c_emblem_info_component_base::get_flip_foreground>,
        NULL
    },
    {
        { 0x000E04AB, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_emblem_info_component_base, bool, &c_emblem_info_component_base::get_flip_background>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_emblem_info_reader_component>::g_instance =
{
    NULL,
    k_emblem_info_reader_component_type_name,
    k_emblem_info_reader_component_category,
    cui_component_create<c_emblem_info_reader_component>,
    cui_component_clone<c_emblem_info_reader_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_emblem_info_reader_component>::g_instance(
    g_emblem_info_reader_component_properties,
    sizeof(g_emblem_info_reader_component_properties) / sizeof(g_emblem_info_reader_component_properties[0]));

/* ---------- public code */

c_emblem_info_reader_component::c_emblem_info_reader_component(void) :
    c_emblem_info_component_base(
        c_cui_class_component_description<c_emblem_info_reader_component>::get(),
        c_cui_class_property_table<c_emblem_info_reader_component>::get_instance())
{
}

/* ---------- private code */
