#ifndef __ALERT_DATA_COMPONENT_H__
#define __ALERT_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\alert_pipe_client_component.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

class c_alert_data_component :
    public c_alert_pipe_client_component
{
public:
    c_alert_data_component(void);

    bool get_title_text_id(c_cui_string_id * out_title_text_id) const
    {
        assert_decomp(out_title_text_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/alert_data_component.h", 33);
        c_cui_alert_pipe * alert_pipe = get_pipe();
        bool result = false;
        if (alert_pipe != 0)
        {
            if (ustrnlen(reinterpret_cast<wchar_t const *>(reinterpret_cast<unsigned char const *>(&alert_pipe->m_parameters) - (-0x10)), s_cui_alert_parameters::k_max_title_length) != 0)
            {
                *out_title_text_id = k_string_id_invalid;
            }
            else
            {
                *out_title_text_id = alert_pipe->m_parameters.title_string;
            }
            result = true;
        }
        return result;
    }

    bool get_message_text_id(c_cui_string_id * out_message_text_id) const
    {
        assert_decomp(out_message_text_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/alert_data_component.h", 60);
        c_cui_alert_pipe * alert_pipe = get_pipe();
        bool result = false;
        if (alert_pipe != 0)
        {
            if (ustrnlen(reinterpret_cast<wchar_t const *>(reinterpret_cast<unsigned char const *>(&alert_pipe->m_parameters) - (-0x210)), s_cui_alert_parameters::k_max_message_length) != 0)
            {
                *out_message_text_id = k_string_id_invalid;
            }
            else
            {
                *out_message_text_id = alert_pipe->m_parameters.message_string;
            }
            result = true;
        }
        return result;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ALERT_DATA_COMPONENT_H__

