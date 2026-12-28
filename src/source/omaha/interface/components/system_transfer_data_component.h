#ifndef __SYSTEM_TRANSFER_DATA_COMPONENT_H__
#define __SYSTEM_TRANSFER_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\files\online_file_transfer.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/system_transfer_data_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_system_transfer_data_component :
    public c_cui_object_component
{
public:
    typedef c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count> t_transfer_type_enum;
    typedef c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> t_transfer_status_enum;

    c_system_transfer_data_component(void);
    c_system_transfer_data_component(c_system_transfer_data_component const & other);

    long get_count(void) const
    {
        return m_count;
    }
    bool get_type(t_transfer_type_enum * out_type) const
    {
        assert_tag_debug_untracked_jul_11_2011(43, out_type);
        return m_transfer.is_valid()
            ? (*out_type = m_transfer.get_type(), 1)
            : 0;
    }
    bool get_status(t_transfer_status_enum * out_status) const
    {
        assert_tag_debug_untracked_jul_11_2011(51, out_status);
        return m_transfer.is_valid()
            ? (*out_status = m_transfer.get_status(), 1)
            : 0;
    }
    bool get_progress(long * out_progress) const
    {
        assert_tag_debug_untracked_jul_11_2011(59, out_progress);
        return m_transfer.is_valid()
            ? (*out_progress = static_cast<long>(
                m_transfer.get_progress() * 100.0f +
                real_sgn(m_transfer.get_progress() * 100.0f) * 0.5f), 1)
            : 0;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    long m_count; // 0x38
    c_online_file_transfer m_transfer; // 0x40
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SYSTEM_TRANSFER_DATA_COMPONENT_H__

