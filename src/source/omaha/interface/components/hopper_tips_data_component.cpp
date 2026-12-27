/* ---------- headers */

#include "omaha\interface\components\hopper_tips_data_component.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\online\online_url.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\hopper_tips_data_component.cpp"

/* ---------- constants */

long const c_hopper_tips_data_component::k_default_cycle_seconds = 15;

/* ---------- definitions */

/* ---------- prototypes */

extern bool user_interface_squad_local_peer_is_host(void);

/* ---------- globals */

static s_cui_object_property_table_entry g_hopper_tips_data_component_properties[] =
{
    {
        { 0x000E063E, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_tips_data_component, long, &c_hopper_tips_data_component::get_tip_cycle_seconds>,
        cui_set_scalar_property_by_value<c_hopper_tips_data_component, long, &c_hopper_tips_data_component::set_tip_cycle_seconds>,
    },
    {
        { 0x000E063F, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_hopper_tips_data_component, wchar_t const *, &c_hopper_tips_data_component::get_tip_text>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_hopper_tips_data_component>::g_instance(
    g_hopper_tips_data_component_properties,
    sizeof(g_hopper_tips_data_component_properties) / sizeof(g_hopper_tips_data_component_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_hopper_tips_data_component>::g_instance =
{
    0,
    0x00100096,
    9,
    &cui_component_create<c_hopper_tips_data_component>,
    &cui_component_clone<c_hopper_tips_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_hopper_tips_data_component::c_hopper_tips_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_hopper_tips_data_component>::get(),
        c_cui_class_property_table<c_hopper_tips_data_component>::get_instance()),
    m_downloader(),
    m_current_tip_index(NONE),
    m_last_cycle_time_milliseconds(0),
    m_tip_cycle_seconds(k_default_cycle_seconds),
    m_tip_text()
{
}

long c_hopper_tips_data_component::get_tip_cycle_seconds(void) const
{
    return m_tip_cycle_seconds;
}

void c_hopper_tips_data_component::set_tip_cycle_seconds(long seconds)
{
    m_tip_cycle_seconds = seconds < 0 ? 0 : seconds;
}

wchar_t const * c_hopper_tips_data_component::get_tip_text(void) const
{
    return m_tip_text.get_string();
}

/* ---------- private code */

void c_hopper_tips_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        c_downloader_url url;
        s_matchmaking_tips const * tips = 0;
        online_url_make_matchmaking_tips(&url);
        m_downloader.set_url(&url);

        if (user_interface_squad_local_peer_is_host())
        {
            unsigned long current_time_milliseconds = update_context->get_milliseconds();
            unsigned long next_cycle_time_milliseconds = m_last_cycle_time_milliseconds + (m_tip_cycle_seconds * 1000);
            if (current_time_milliseconds >= next_cycle_time_milliseconds)
            {
                long next_tip_index = NONE;
                if (m_current_tip_index == NONE)
                {
                    next_tip_index = 0;
                }
                else
                {
                    do
                    {
#line 99
                        next_tip_index = _random_range(get_local_random_seed_address(), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 99, 0, k_maximum_matchmaking_tips);
                    }
                    while (next_tip_index == m_current_tip_index);
                }

                if (user_interface_squad_set_matchmaking_tip(next_tip_index))
                {
                    m_current_tip_index = next_tip_index;
                    m_last_cycle_time_milliseconds = current_time_milliseconds;
                }
            }
        }

        if (m_downloader.get_data(&tips, 0) == _http_download_status_succeeded && tips != 0 && tips->count > 0)
        {
            long tip_index = user_interface_squad_get_matchmaking_tip();
            utf8 const * tip_text = tips->tips[tip_index % tips->count].text;
            m_tip_text.set_utf8(tip_text);
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
