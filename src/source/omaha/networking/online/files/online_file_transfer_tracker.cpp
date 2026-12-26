#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_transfer_tracker.cpp"
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

/* ---------- headers */

#include "omaha\networking\online\files\online_file_transfer_tracker.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\math\integer_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_typed_opaque_data<c_online_file_transfer_tracker, sizeof(c_online_file_transfer_tracker), __alignof(c_online_file_transfer_tracker)> g_tracker;

/* ---------- public code */

c_online_controllers::c_online_controllers(void)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        m_xuids[controller_index] = 0;
    }
}

bool c_online_controllers::xuid_signed_into_live(unsigned __int64 xuid) const
{
    bool result = false;
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        if (m_signed_into_live.test(controller_index) && m_xuids[controller_index] == xuid)
        {
            result = true;
            break;
        }
    }
    return result;
}

bool c_online_controllers::update(void)
{
    bool changed = false;
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        c_controller_interface const * controller = controller_get(controller_index);
        bool signed_into_live = controller->is_signed_in_to_live();
        unsigned __int64 xuid = signed_into_live ? controller->get_player_xuid() : 0;
        changed |= signed_into_live != m_signed_into_live.test(controller_index) || xuid != m_xuids[controller_index];
        m_signed_into_live.set(controller_index, signed_into_live);
        m_xuids[controller_index] = xuid;
    }
    return changed;
}

long c_online_controllers::get_signed_into_live_count(void) const
{
    return m_signed_into_live.count_set();
}

c_online_file_transfer_tracker::c_online_file_transfer_tracker(void) :
    m_started(false),
    m_current_token(0),
    m_selected_token(0),
    m_selecting_token(0),
    m_system_transfer_count(0),
    m_max_priority(0)
{
}

c_online_file_transfer_tracker::~c_online_file_transfer_tracker(void)
{
    if (m_commit_task.is_busy())
    {
        m_commit_task.yield_until_done();
    }
    if (m_select_task.is_busy())
    {
        m_cancel_select.set(true);
        m_select_task.yield_until_done();
    }
}

void c_online_file_transfer_tracker::stop(void)
{
    if (m_select_task.is_busy())
    {
        m_cancel_select.set(true);
    }
    m_started = false;
}

void c_online_file_transfer_tracker::update(void)
{
    if (m_controllers.update())
    {
        m_current_token++;
        generate_event(_event_message, "networking:online_files:tracker: online controller state changed");
    }

    for (;;)
    {
        if (!m_commit_task.is_valid())
        {
            if (!m_commit_queue.empty())
            {
                m_commit = m_commit_queue.front();
                if (m_commit.type == s_commit::_type_insert)
                {
                    m_insert_transfer_async.reset();
                    if (async_function_submit(async_function_make(&m_insert_transfer_async, &m_commit.transfer), k_transfer_commit_async_priority, k_transfer_tracker_async_category, &m_commit_task))
                    {
                        generate_event(_event_message, "networking:online_files:tracker: inserting transfer");
                    }
                    else
                    {
                        generate_event(_event_error, "networking:online_files:tracker: failed to submit insert transfer task");
                    }
                }
                else if (m_commit.type == s_commit::_type_update)
                {
                    if (async_function_submit(async_function_make(update_transfer_record_file, &m_commit.transfer), k_transfer_commit_async_priority, k_transfer_tracker_async_category, &m_commit_task))
                    {
                        generate_event(_event_message, "networking:online_files:tracker: updating transfer");
                    }
                    else
                    {
                        generate_event(_event_error, "networking:online_files:tracker: failed to submit update transfer task");
                    }
                }
                else if (m_commit.type == s_commit::_type_delete)
                {
                    if (async_function_submit(async_function_make(delete_transfer, &m_commit.transfer), k_transfer_commit_async_priority, k_transfer_tracker_async_category, &m_commit_task))
                    {
                        generate_event(_event_message, "networking:online_files:tracker: deleting transfer");
                    }
                    else
                    {
                        generate_event(_event_error, "networking:online_files:tracker: failed to submit delete transfer task");
                    }
                }

                if (m_commit_task.is_valid())
                {
                    m_commit_queue.erase(m_commit_queue.begin());
                }
            }

            if (!m_commit_task.is_valid())
            {
                break;
            }
        }
        else if (m_commit_task.is_busy())
        {
            break;
        }
        else if (m_commit_task.is_complete())
        {
            if (m_commit_task.get_result() != _async_pending_bool_false)
            {
                m_current_token++;
                generate_event(_event_message, "networking:online_files:tracker: commit succeeded");
            }
            else
            {
                if (m_commit.type == s_commit::_type_insert && m_insert_transfer_async.get_error() == c_insert_transfer_async::_error_too_many_transfers)
                {
                    user_interface_error_manager_get()->post_toast(_string_id_toast_too_many_file_transfers);
                }
                generate_event(_event_error, "networking:online_files:tracker: commit failed");
            }
            m_commit_task.reset();
        }
    }

    if (m_started)
    {
        if (!m_select_task.is_valid())
        {
            if (m_controllers.get_signed_into_live_count() != 0 && m_selected_token != m_current_token && !m_commit_task.is_busy())
            {
                m_selecting_token = m_current_token;
                m_selecting_transfer = c_online_file_transfer();
                m_system_transfer_count = 0;
                m_max_priority = 0;
                m_cancel_select.set(false);
                m_select_transfer_async.reset();

                c_select_transfer_async::s_aggregates aggregates = { &m_system_transfer_count, &m_max_priority };
                if (async_function_submit(async_function_make(&m_select_transfer_async, m_controllers, &m_selecting_transfer, aggregates, &m_cancel_select), k_transfer_select_async_priority, k_transfer_tracker_async_category, &m_select_task))
                {
                    generate_event(_event_message, "networking:online_files:tracker: selecting transfer (%d/%d)", m_selecting_token, m_current_token);
                }
                else
                {
                    generate_event(_event_error, "networking:online_files:tracker: failed to submit select task");
                }
            }
        }
        else if (m_select_task.is_busy())
        {
            if (m_selecting_token != m_current_token)
            {
                m_cancel_select.set(true);
                generate_event(_event_message, "networking:online_files:tracker: cancelling select task");
            }
        }
        else if (m_select_task.is_complete())
        {
            if (m_select_task.get_result() != _async_pending_bool_false)
            {
                m_selected_token = m_selecting_token;
                m_selected_transfer = m_selecting_transfer;
                generate_event(_event_message, "networking:online_files:tracker: select completed successfully (%d/%d)", m_selected_token, m_current_token);
            }
            m_select_task.reset();
        }
    }
}

bool c_online_file_transfer_tracker::enqueue_commit(s_commit::e_type type, c_online_file_transfer const & transfer)
{
#line 289
    assert_tag_debug_untracked_jul_11_2011(289, transfer.is_valid());

    bool result = false;
    if (!m_commit_queue.full())
    {
        m_commit_queue.push_back(s_commit(type, transfer));
        result = true;
    }
    else
    {
        generate_event(_event_warning, "networking:online_files:tracker: failed to enqueue commit; no room in queue");
    }
    return result;
}

c_online_file_transfer_tracker::c_insert_transfer_async::c_insert_transfer_async(void) :
    m_state(_state_start),
    m_error(_error_none),
    m_transfer_count(0)
{
}

e_async_pending_bool c_online_file_transfer_tracker::c_insert_transfer_async::operator()(c_online_file_transfer const * transfer)
{
#line 311
    assert_tag_debug_untracked_jul_11_2011(311, transfer);

    e_async_pending_bool result = _async_pending_bool_pending;
    switch (m_state)
    {
    case _state_start:
        result = start(transfer);
        break;
    case _state_next:
        next(transfer);
        break;
    case _state_finish_failure:
    case _state_finish_success:
        result = finish(transfer);
        break;
    }
    return result;
}

void c_online_file_transfer_tracker::c_insert_transfer_async::reset(void)
{
    switch_state(_state_start);
    m_error = _error_none;
    m_transfer_count = 0;
}

void c_online_file_transfer_tracker::c_insert_transfer_async::switch_state(e_state state)
{
    m_state = state;
}

e_async_pending_bool c_online_file_transfer_tracker::c_insert_transfer_async::start(c_online_file_transfer const * transfer)
{
    e_async_pending_bool result = _async_pending_bool_false;
    s_file_reference record_reference;

    transfer->get_record_file_reference(&record_reference);
    if (file_exists(&record_reference))
    {
        m_error = _error_already_exists;
    }
    else
    {
        file_create_parent_directories_if_not_present(&record_reference);
        if (transfer->is_owner_system())
        {
            switch_state(_state_finish_success);
            result = _async_pending_bool_pending;
        }
        else if (transfer->is_owner_user())
        {
            file_reference_remove_name(&record_reference);
            file_reference_remove_directory(&record_reference);
            file_reference_remove_directory(&record_reference);
            find_files_start(&m_find_file_data, 1, &record_reference);
            switch_state(_state_next);
            result = _async_pending_bool_pending;
        }
    }
    return result;
}

void c_online_file_transfer_tracker::c_insert_transfer_async::next(c_online_file_transfer const * transfer)
{
    s_file_reference file;

    if (find_files_next(&m_find_file_data, &file, NULL))
    {
        unsigned int transfer_count = m_transfer_count + 1;
        m_transfer_count = transfer_count;
        if (transfer_count >= k_maximum_user_transfer_count)
        {
            m_error = _error_too_many_transfers;
            switch_state(_state_finish_failure);
        }
    }
    else
    {
        switch_state(_state_finish_success);
    }
}

e_async_pending_bool c_online_file_transfer_tracker::c_insert_transfer_async::finish(c_online_file_transfer const * transfer)
{
    e_async_pending_bool result = _async_pending_bool_false;

    find_files_end(&m_find_file_data);
    if (m_state == _state_finish_success)
    {
        if (insert_transfer_record_file(*transfer))
        {
            result = _async_pending_bool_true;
        }
        else
        {
            m_error = _error_write_failed;
        }
    }
    return result;
}

c_online_file_transfer_tracker::c_select_transfer_async::c_select_transfer_async(void) :
    m_state(_state_start)
{
}

e_async_pending_bool c_online_file_transfer_tracker::c_select_transfer_async::operator()(
    c_online_controllers const & controllers,
    c_online_file_transfer * in_out_transfer,
    s_aggregates const & aggregates,
    c_synchronized_int32 * cancel)
{
#line 420
    assert_tag_debug_untracked_jul_11_2011(420, in_out_transfer);
#line 421
    assert_tag_debug_untracked_jul_11_2011(421, aggregates.system_count);
#line 422
    assert_tag_debug_untracked_jul_11_2011(422, aggregates.max_priority);

    e_async_pending_bool result = _async_pending_bool_pending;
    if (cancel && cancel->peek() != 0)
    {
        switch (m_state)
        {
        case _state_start:
            result = _async_pending_bool_false;
            break;
        case _state_next:
            switch_state(_state_finish_failure);
            break;
        }
    }

    if (result == _async_pending_bool_pending)
    {
        switch (m_state)
        {
        case _state_start:
            start();
            // fall through
        case _state_next:
            next(controllers, in_out_transfer, aggregates.system_count, aggregates.max_priority);
            break;
        case _state_finish_failure:
        case _state_finish_success:
            result = finish();
            break;
        }
    }
    return result;
}

void c_online_file_transfer_tracker::c_select_transfer_async::reset(void)
{
    switch_state(_state_start);
}

void c_online_file_transfer_tracker::c_select_transfer_async::switch_state(e_state state)
{
    m_state = state;
}

void c_online_file_transfer_tracker::c_select_transfer_async::start(void)
{
    s_file_reference directory;

    online_file_transfer_get_records_directory_reference(&directory);
    find_files_start(&m_find_file_data, 1, &directory);
    switch_state(_state_next);
}

void c_online_file_transfer_tracker::c_select_transfer_async::next(
    c_online_controllers const & controllers,
    c_online_file_transfer * in_out_transfer,
    unsigned int * system_count,
    long * max_priority)
{
    s_file_reference file;

    if (find_files_next(&m_find_file_data, &file, NULL))
    {
        unsigned long error_code = 0;
        bool valid = false;

        if (file_open(&file, _permission_read_bit, &error_code))
        {
            c_online_file_transfer transfer;
            if (file_read(&file, sizeof(transfer), true, &transfer))
            {
                valid = true;
            }

            if (valid && transfer.is_valid())
            {
                bool selectable = transfer.is_owner_system() || controllers.xuid_signed_into_live(transfer.get_user_xuid());
                if (selectable)
                {
                    if (!in_out_transfer->is_valid() || transfer < *in_out_transfer)
                    {
                        *in_out_transfer = transfer;
                    }
                }
                else
                {
                    delete_transfer_temp_file(transfer);
                }

                if (transfer.is_owner_system())
                {
                    (*system_count)++;
                }
                *max_priority = int_max(*max_priority, transfer.get_priority());
            }
            file_close(&file);
        }

        if (!valid)
        {
            file_delete(&file);
        }
    }
    else
    {
        switch_state(_state_finish_success);
    }
}

e_async_pending_bool c_online_file_transfer_tracker::c_select_transfer_async::finish(void)
{
    find_files_end(&m_find_file_data);
    return m_state == _state_finish_success ? _async_pending_bool_true : _async_pending_bool_false;
}

void online_file_transfer_tracker_initialize(void)
{
    if (!g_tracker.alive())
    {
        g_tracker.construct();
    }
}

void online_file_transfer_tracker_dispose(void)
{
    if (g_tracker.alive())
    {
        g_tracker.destruct();
    }
}

void online_file_transfer_tracker_update(void)
{
    if (g_tracker.alive())
    {
        g_tracker.get()->update();
    }
}

void online_file_transfer_tracker_start(void)
{
    if (g_tracker.alive())
    {
        g_tracker.get()->start();
    }
}

void online_file_transfer_tracker_stop(void)
{
    if (g_tracker.alive())
    {
        g_tracker.get()->stop();
    }
}

c_online_file_transfer_tracker * online_file_transfer_tracker_get(void)
{
    return g_tracker.alive() ? g_tracker.get() : NULL;
}

unsigned int online_file_transfer_tracker_get_token(void)
{
    c_online_file_transfer_tracker * tracker = online_file_transfer_tracker_get();
    unsigned int token = 0;
    if (tracker)
    {
        token = tracker->get_token();
    }
    return token;
}

/* ---------- private code */

bool insert_transfer_record_file(c_online_file_transfer const & transfer)
{
    s_file_reference file;

    transfer.get_record_file_reference(&file);
    return file_create(&file) && write_transfer_record_file(&file, transfer);
}

bool write_transfer_record_file(s_file_reference * record_file, c_online_file_transfer const & transfer)
{
    unsigned long error_code = 0;
    bool result = false;

    if (file_open(record_file, _permission_read_bit | _permission_write_bit, &error_code))
    {
        c_aligned_stored_buffered_file_writer<k_transfer_record_buffer_size> writer;
        writer.initialize(record_file);
        if (writer.write(reinterpret_cast<char const *>(&transfer), sizeof(transfer)) && writer.flush())
        {
            result = true;
        }
        file_close(record_file);
    }
    return result;
}

bool update_transfer_record_file(c_online_file_transfer const * transfer)
{
#line 637
    assert_tag_debug_untracked_jul_11_2011(637, transfer);

    s_file_reference file;
    transfer->get_record_file_reference(&file);
    return file_exists(&file) && write_transfer_record_file(&file, *transfer);
}

bool delete_transfer(c_online_file_transfer const * transfer)
{
#line 665
    assert_tag_debug_untracked_jul_11_2011(665, transfer);

    s_file_reference file;
    transfer->get_temp_file_reference(&file);
    if (delete_file_and_remove_empty_directories(file))
    {
        transfer->get_record_file_reference(&file);
        delete_file_and_remove_empty_directories(file);
        if (transfer->is_upload() && transfer->get_delete_upload_source_file())
        {
            transfer->get_upload_source_file_reference(&file);
            delete_file_and_remove_empty_directories(file);
        }
    }
    else
    {
        c_online_file_transfer failed_transfer = *transfer;
        failed_transfer.set_status_failed();
        update_transfer_record_file(&failed_transfer);
    }
    return true;
}

bool delete_transfer_temp_file(c_online_file_transfer const & transfer)
{
    s_file_reference file;

    transfer.get_temp_file_reference(&file);
    return delete_file_and_remove_empty_directories(file);
}

bool delete_file_and_remove_empty_directories(s_file_reference const & file)
{
    s_file_reference file_to_delete = file;
    bool deleted = false;

    if (!file_exists(&file_to_delete) || file_delete_and_remove_empty_directories(&file_to_delete))
    {
        deleted = true;
    }
    return deleted;
}
