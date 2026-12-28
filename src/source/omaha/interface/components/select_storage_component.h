#ifndef __SELECT_STORAGE_COMPONENT_H__
#define __SELECT_STORAGE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

/* ---------- definitions */

class c_select_storage_component : public c_event_handler_component
{
public:
    c_select_storage_component(void);
    c_select_storage_component(c_select_storage_component const & other);

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_input_event_component m_result_event_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool c_select_storage_component::get_result_event_component(c_input_event_component ** out_result_event_component) const
{
    assert_decomp(
        out_result_event_component,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/select_storage_component.h",
        38);
    return (m_result_event_component.get_event_name() != k_string_id_invalid) &&
        ((*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component)), true);
}

#endif // __SELECT_STORAGE_COMPONENT_H__

