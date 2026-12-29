#ifndef __ALERT_PIPE_CLIENT_COMPONENT_H__
#define __ALERT_PIPE_CLIENT_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\alert_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_alert.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_alert_pipe_client_component :
    public c_screen_pipe_client_component
{
public:
    c_cui_alert_pipe * get_pipe(void) const
    {
        c_alert_pipe_component const * alert_pipe_component = cui_dynamic_cast<c_alert_pipe_component const *>(get_pipe_component());
        return (alert_pipe_component != 0) ? alert_pipe_component->get_pipe() : 0;
    }

    bool get_name(c_cui_string_id * out_name) const
    {
        assert_decomp(out_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/alert_pipe_client_component.h", 67);
        c_cui_alert_pipe * alert_pipe = get_pipe();
        return alert_pipe != 0 && (*out_name = alert_pipe->m_parameters.error_name, true);
    }

    bool get_category(c_enum<e_gui_error_category, unsigned char, _gui_error_category_default, k_gui_error_category_count> * out_category) const
    {
        assert_decomp(out_category, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/alert_pipe_client_component.h", 112);
        c_cui_alert_pipe * alert_pipe = get_pipe();
        return alert_pipe != 0 && (*out_category = alert_pipe->m_parameters.error_category, true);
    }

    bool get_icon(c_enum<e_gui_error_icon, unsigned char, _gui_error_icon_default, k_gui_error_icon_count> * out_icon) const
    {
        assert_decomp(out_icon, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/alert_pipe_client_component.h", 127);
        c_cui_alert_pipe * alert_pipe = get_pipe();
        return alert_pipe != 0 && (*out_icon = alert_pipe->m_parameters.error_icon, true);
    }

    bool get_auto_dismiss_enabled(bool * out_auto_dismiss_enabled) const
    {
        assert_decomp(out_auto_dismiss_enabled, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/alert_pipe_client_component.h", 142);
        c_cui_alert_pipe * alert_pipe = get_pipe();
        return alert_pipe != 0 && (*out_auto_dismiss_enabled = alert_pipe->m_parameters.allow_auto_dismissal, true);
    }

    bool get_show_spinner(bool * out_show_spinner) const
    {
        assert_decomp(out_show_spinner, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/alert_pipe_client_component.h", 157);
        c_cui_alert_pipe * alert_pipe = get_pipe();
        return alert_pipe != 0 && (*out_show_spinner = alert_pipe->m_parameters.uses_spinner, true);
    }

    wchar_t const * get_title_text(void) const
    {
        c_cui_alert_pipe * alert_pipe = get_pipe();
        return (alert_pipe != 0) ? reinterpret_cast<wchar_t const *>(reinterpret_cast<unsigned char const *>(&alert_pipe->m_parameters) - (-0x10)) : 0;
    }

    wchar_t const * get_message_text(void) const
    {
        c_cui_alert_pipe * alert_pipe = get_pipe();
        return (alert_pipe != 0) ? reinterpret_cast<wchar_t const *>(reinterpret_cast<unsigned char const *>(&alert_pipe->m_parameters) - (-0x210)) : 0;
    }

protected:
    c_alert_pipe_client_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ALERT_PIPE_CLIENT_COMPONENT_H__

