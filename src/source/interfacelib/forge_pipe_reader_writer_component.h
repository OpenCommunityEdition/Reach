#pragma once
#ifndef __FORGE_PIPE_READER_WRITER_COMPONENT_H__
#define __FORGE_PIPE_READER_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_forge_pipe;

class c_forge_pipe_reader_writer_component :
    public c_screen_pipe_client_component
{
public:
    c_forge_pipe_reader_writer_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    c_forge_pipe * get_forge_pipe(void) const;

    long m_stack_index;
    long m_option_index;
    bool m_set_current_item_index_pending;
    bool m_set_item_spinner_index_pending;
    long m_pending_current_item_index;
    long m_pending_item_spinner_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FORGE_PIPE_READER_WRITER_COMPONENT_H__

