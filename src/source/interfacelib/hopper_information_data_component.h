#pragma once
#ifndef __HOPPER_INFORMATION_DATA_COMPONENT_H__
#define __HOPPER_INFORMATION_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_hopper_information_data_component :
    public c_cui_object_component
{
public:
    c_hopper_information_data_component(void);

    unsigned short get_hopper_id(void) const;
    void set_hopper_id(unsigned short hopper_id);
    c_enum<e_network_file_load_status, char, _network_file_load_none, k_network_file_load_count> get_load_status(void) const;
    bool is_load_status_in_progress(void) const;
    bool is_load_status_complete(void) const;
    bool is_load_status_error(void) const;
    wchar_t const * get_hopper_name(void) const;
    short get_hopper_category_id(void) const;
    long get_image_index(void) const;
    bool is_visible(void) const;
    bool is_playable(void) const;
    bool is_skill_visible(void) const;
    bool get_has_xp_penalty(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    unsigned short m_hopper_id;                // 0x38
    s_hopper_information m_hopper_information; // 0x3C
    e_network_file_load_status m_load_status;  // 0x8C
};

/* ---------- prototypes */

extern void clear_hopper_information(s_hopper_information * hopper_information);

/* ---------- globals */

/* ---------- public code */

#endif // __HOPPER_INFORMATION_DATA_COMPONENT_H__

