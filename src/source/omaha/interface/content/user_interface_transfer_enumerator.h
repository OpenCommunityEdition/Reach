#pragma once
#ifndef __USER_INTERFACE_TRANSFER_ENUMERATOR_H__
#define __USER_INTERFACE_TRANSFER_ENUMERATOR_H__

/* ---------- headers */

#include "omaha\networking\online\files\online_file_transfer_tracker.h"

/* ---------- constants */

/* ---------- definitions */

class c_key
{
public:
    c_key(c_online_file_transfer const * transfer);
    c_key(char const * filename);
    c_key(s_content_item_platform_handle const * content_item_platform_handle);
    c_key(s_online_file_metadata const * online_file_metadata);
    long compare(c_key const & other) const;

private:
    enum e_type
    {
        _type_filename,
        _type_container_name,
        _type_file_id
    };

    e_type m_type;
    union
    {
        s_static_string<256> m_filename;
        s_static_string<k_online_file_transfer_container_name_length> m_container_name;
        unsigned __int64 m_file_id;
    };
};

class c_ui_transfer_enumerator
{
public:
    typedef c_cui_static_vector<c_online_file_transfer, k_maximum_user_transfer_count> t_transfers;
    typedef c_cui_static_vector<c_online_file_transfer const *, k_maximum_user_transfer_count> t_transfer_pointers;

    class c_enumerate_async
    {
    public:
        typedef e_async_completion t_async_result;

        static bool submit(c_enumerate_async * other, t_transfers * out_transfers, c_synchronized_int32 * cancel, c_async_task<e_async_completion> * out_task);
        void reset(s_file_reference const * directory_reference);
        e_async_completion operator()(t_transfers * out_transfers, c_synchronized_int32 * cancel);

    private:
        s_find_file_data m_find_file_data;
    };

    c_ui_transfer_enumerator(void);
    c_ui_transfer_enumerator(c_ui_transfer_enumerator const & other);
    ~c_ui_transfer_enumerator(void);

    e_controller_index get_controller_index(void) const
    {
        return m_controller_index;
    }
    bool is_busy(void) const
    {
        c_online_file_transfer_tracker * tracker = online_file_transfer_tracker_get();
        return m_enumerate_task.is_busy() || (tracker != NULL && tracker->is_busy());
    }
    t_transfers const & get_transfers(void) const
    {
        return m_transfers;
    }
    void set_controller_index(e_controller_index controller_index);
    bool update(void);
    c_online_file_transfer const * get_by_filename(char const * filename) const;
    c_online_file_transfer const * get_by_content_item_platform_handle(s_content_item_platform_handle const * content_item_platform_handle) const;
    c_online_file_transfer const * get_by_online_file_metadata(s_online_file_metadata const * online_file_metadata) const;

private:
    e_controller_index m_controller_index;
    unsigned int m_tracker_token;
    unsigned int m_current_token;
    unsigned int m_enumerating_token;
    unsigned int m_enumerated_token;
    __declspec(align(8)) t_transfers m_enumerating_transfers;
    __declspec(align(8)) t_transfers m_transfers;
    __declspec(align(8)) t_transfer_pointers m_transfer_pointers;
    c_enumerate_async m_enumerate_async;
    c_async_task<e_async_completion> m_enumerate_task;
    c_synchronized_int32 m_cancel;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<>
inline c_cui_static_vector<c_online_file_transfer, k_maximum_user_transfer_count>::c_cui_static_vector(c_cui_static_vector const & other)
{
    m_count = 0;
    for (c_online_file_transfer const * transfer = other.begin(); transfer != other.end(); ++transfer)
        push_back(*transfer);
}

template<>
inline c_cui_static_vector<c_online_file_transfer const *, k_maximum_user_transfer_count>::c_cui_static_vector(c_cui_static_vector const & other)
{
    m_count = 0;
    for (c_online_file_transfer const * const * transfer = other.begin(); transfer != other.end(); ++transfer)
        push_back(*transfer);
}

template<typename t_arg0, typename t_arg1>
struct s_async_indirect_function2<c_ui_transfer_enumerator::c_enumerate_async, t_arg0, t_arg1>
{
    typedef c_ui_transfer_enumerator::c_enumerate_async t_class;
    s_async_indirect_function2(t_class * in_function) :
        function(in_function)
    {
        assert_decomp(function, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h", 755);
    }

    e_async_completion operator()(t_arg0 arg0, t_arg1 arg1)
    {
        return (*function)(arg0, arg1);
    }

    t_class * function;
};

template<typename t_class, typename t_arg0, typename t_arg1>
c_async_function2<typename t_class::t_async_result, s_async_indirect_function2<t_class, t_arg0, t_arg1>, t_arg0, t_arg1> async_function_make(
    t_class * object, t_arg0 arg0, t_arg1 arg1)
{
    return c_async_function2<typename t_class::t_async_result, s_async_indirect_function2<t_class, t_arg0, t_arg1>, t_arg0, t_arg1>(
        s_async_indirect_function2<t_class, t_arg0, t_arg1>(object), arg0, arg1);
}

#endif // __USER_INTERFACE_TRANSFER_ENUMERATOR_H__

