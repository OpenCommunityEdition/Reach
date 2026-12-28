#ifndef __IN_PROGRESS_DATA_COMPONENT_H__
#define __IN_PROGRESS_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\in_progress_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_in_progress_data_component :
    public c_screen_pipe_client_component
{
public:
    c_in_progress_data_component(void);

    bool get_title_text_id(c_cui_string_id * out_title_text_id) const
    {
        assert_decomp(out_title_text_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/in_progress_data_component.h", 43);
        c_cui_in_progress_pipe * pipe = get_pipe();
        return pipe != 0 && ((*out_title_text_id = pipe->m_parameters.title), true);
    }

    bool get_message_text_id(c_cui_string_id * out_message_text_id) const
    {
        assert_decomp(out_message_text_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/in_progress_data_component.h", 51);
        c_cui_in_progress_pipe * pipe = get_pipe();
        return pipe != 0 && ((*out_message_text_id = pipe->m_parameters.message), true);
    }

private:
    c_cui_in_progress_pipe * get_pipe(void) const
    {
        c_in_progress_pipe_component const * pipe_component = cui_dynamic_cast<c_in_progress_pipe_component const *>(get_pipe_component());
        return (pipe_component != 0) ? pipe_component->get_pipe() : 0;
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __IN_PROGRESS_DATA_COMPONENT_H__

