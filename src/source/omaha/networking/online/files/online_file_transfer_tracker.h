#ifndef __ONLINE_FILE_TRANSFER_TRACKER_H__
#define __ONLINE_FILE_TRANSFER_TRACKER_H__
#pragma once

/* ---------- headers */

// saved before the includes: async_helpers.h leaves its own path in the macro
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\tag_files\files.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_transfer_tracker.h"

/* ---------- constants */

enum
{
    k_maximum_user_transfer_count = 16,
    k_transfer_record_buffer_size = 4096,
    k_transfer_tracker_async_category = 5,
    k_transfer_select_async_priority = 4,
    k_transfer_commit_async_priority = 6
};

/* ---------- definitions */

class c_online_controllers
{
public:
    c_online_controllers(void);

    bool xuid_signed_into_live(unsigned __int64 xuid) const;
    long get_signed_into_live_count(void) const;
    bool update(void);

private:
    c_flags<e_controller_index, unsigned char, k_number_of_controllers> m_signed_into_live; // 0x0
    unsigned __int64 m_xuids[k_number_of_controllers]; // 0x8
};

class c_online_file_transfer_tracker
{
private:
    struct s_commit
    {
        enum e_type
        {
            _type_none = -1,
            _type_insert = 0,
            _type_update = 1,
            _type_delete = 2,
            k_type_count = 3
        };

        s_commit(void) :
            type(_type_none)
        {
        }

        s_commit(e_type commit_type, c_online_file_transfer const & commit_transfer) :
            type(commit_type),
            transfer(commit_transfer)
        {
#line 185
            assert_tag_debug_untracked_jul_11_2011(185, IN_RANGE_INCLUSIVE(type, _type_none, _type_delete));
        }

        e_type type; // 0x0
        c_online_file_transfer transfer; // 0x8
    };

    class c_insert_transfer_async
    {
        friend class c_online_file_transfer_tracker;

    public:
        typedef e_async_pending_bool t_async_result;

        enum e_error
        {
            _error_none = -1,
            _error_already_exists = 0,
            _error_too_many_transfers = 1,
            _error_write_failed = 2,
            k_error_count = 3
        };

        e_async_pending_bool operator()(c_online_file_transfer const * transfer);
        e_error get_error(void) const
        {
            return m_error;
        }

    private:
        enum e_state
        {
            _state_start = 0,
            _state_next = 1,
            _state_finish_failure = 2,
            _state_finish_success = 3,
            k_state_count = 4
        };

        c_insert_transfer_async(void);

        void reset(void);
        void switch_state(e_state state);
        e_async_pending_bool start(c_online_file_transfer const * transfer);
        void next(c_online_file_transfer const * transfer);
        e_async_pending_bool finish(c_online_file_transfer const * transfer);

        e_state m_state; // 0x0
        e_error m_error; // 0x4
        unsigned int m_transfer_count; // 0x8
        s_find_file_data m_find_file_data; // 0xC
    };

    class c_select_transfer_async
    {
    public:
        struct s_aggregates
        {
            unsigned int * system_count; // 0x0
            long * max_priority; // 0x4
        };

        c_select_transfer_async(void);

        void reset(void);
        e_async_pending_bool operator()(c_online_controllers const & controllers, c_online_file_transfer * in_out_transfer, s_aggregates const & aggregates, c_synchronized_int32 * cancel);

    private:
        enum e_state
        {
            _state_start = 0,
            _state_next = 1,
            _state_finish_failure = 2,
            _state_finish_success = 3,
            k_state_count = 4
        };

        void switch_state(e_state state);
        void start(void);
        void next(c_online_controllers const & controllers, c_online_file_transfer * in_out_transfer, unsigned int * system_count, long * max_priority);
        e_async_pending_bool finish(void);

        e_state m_state; // 0x0
        s_find_file_data m_find_file_data; // 0x4
    };

public:
    c_online_file_transfer_tracker(void);
    ~c_online_file_transfer_tracker(void);

    bool is_busy(void) const
    {
        return m_commit_task.is_valid() || m_select_task.is_valid();
    }
    bool enqueue_insert(c_online_file_transfer const & transfer);
    bool enqueue_update(c_online_file_transfer const & transfer)
    {
        return enqueue_commit(s_commit::_type_update, transfer);
    }
    bool enqueue_delete(c_online_file_transfer const & transfer)
    {
        return enqueue_commit(s_commit::_type_delete, transfer);
    }
    c_online_file_transfer const * get_selected_transfer(void) const
    {
        return &m_selected_transfer;
    }
    long get_max_priority(void) const
    {
        return m_max_priority;
    }
    void start(void)
    {
        m_started = true;
    }
    void stop(void);
    void update(void);
    unsigned int get_token(void) const
    {
        return m_selected_token;
    }
    unsigned int get_system_transfer_count(void) const
    {
        return m_system_transfer_count;
    }

private:
    enum
    {
        k_maximum_commit_count = 24
    };

    bool enqueue_commit(s_commit::e_type type, c_online_file_transfer const & transfer);

    bool m_started; // 0x0
    unsigned int m_current_token; // 0x4
    unsigned int m_selected_token; // 0x8
    unsigned int m_selecting_token; // 0xC
    c_online_controllers m_controllers; // 0x10
    c_cui_static_vector<s_commit, k_maximum_commit_count> m_commit_queue; // 0x38
    s_commit m_commit; // 0x5F80
    c_online_file_transfer m_selected_transfer; // 0x6378
    c_online_file_transfer m_selecting_transfer; // 0x6768
    unsigned int m_system_transfer_count; // 0x6B58
    long m_max_priority; // 0x6B5C
    c_insert_transfer_async m_insert_transfer_async; // 0x6B60
    c_async_task<e_async_pending_bool> m_commit_task; // 0x6EF4
    c_select_transfer_async m_select_transfer_async; // 0x6F04
    c_async_task<e_async_pending_bool> m_select_task; // 0x7290
    c_synchronized_int32 m_cancel_select; // 0x72A0
};

/* ---------- prototypes */

extern void online_file_transfer_tracker_initialize(void);
extern void online_file_transfer_tracker_dispose(void);
extern void online_file_transfer_tracker_update(void);
extern void online_file_transfer_tracker_start(void);
extern void online_file_transfer_tracker_stop(void);
extern c_online_file_transfer_tracker * online_file_transfer_tracker_get(void);
extern unsigned int online_file_transfer_tracker_get_token(void);

extern bool insert_transfer_record_file(c_online_file_transfer const & transfer);
extern bool write_transfer_record_file(s_file_reference * record_file, c_online_file_transfer const & transfer);
extern bool update_transfer_record_file(c_online_file_transfer const * transfer);
extern bool delete_transfer(c_online_file_transfer const * transfer);
extern bool delete_transfer_temp_file(c_online_file_transfer const & transfer);
extern bool delete_file_and_remove_empty_directories(s_file_reference const & file);

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ONLINE_FILE_TRANSFER_TRACKER_H__
