#pragma once
#ifndef __FILE_MANAGER_DELETE_COMPONENT_H__
#define __FILE_MANAGER_DELETE_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_file_share_listing_component;
class c_screen_pipe_component;

class c_file_manager_delete_component :
    public c_dialog_event_handler_component
{
public:
    typedef c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> t_content_item_category_enum;

    c_file_manager_delete_component(void);
    c_file_manager_delete_component(c_file_manager_delete_component const & other);

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);

    c_cui_component * get_file_manager_component(void) const;
    void set_file_manager_component(c_cui_component * component);

    t_content_item_category_enum get_file_type(void) const;
    void set_file_type(t_content_item_category_enum file_type);

    long get_file_index(void) const;
    void set_file_index(long file_index);

    bool is_busy(void) const;

protected:
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);
    void delete_shared(
        e_controller_index controller_index,
        c_file_browser_pipe_component * pipe_component,
        c_file_share_listing_component * file_share_listing,
        long file_index);

private:
    c_file_browser_pipe_component * m_pipe_component;
    c_file_share_listing_component * m_file_share_listing_component;
    e_content_item_category m_file_type;
    long m_file_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_DELETE_COMPONENT_H__

