/* ---------- headers */

#include "omaha\interface\components\megalo_game_variant_tasks.h"
#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\tag_files\files.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\megalo_game_variant_tasks.cpp"

/* ---------- globals */

bool g_mglo_files_enabled = true;

/* ---------- public code */

bool c_load_game_variant_from_mglo_async::submit(
    c_load_game_variant_from_mglo_async * task,
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel,
    c_async_task<e_async_pending_bool> * out_task)
{
    if (cancel != NULL)
    {
        cancel->set(0);
    }

    return async_function_submit(
        async_function_make(&c_load_game_variant_from_mglo_async::update, task, file_reference, cancel),
        6, 4, out_task);
}

c_load_game_variant_from_mglo_async::c_load_game_variant_from_mglo_async(void) :
    m_current_state(_state_none),
    m_desired_state(_state_stat),
    m_file_size(0)
{
}

e_async_pending_bool c_load_game_variant_from_mglo_async::update(
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel)
{
    assert_tag_debug_untracked_jul_11_2011(49, file_reference);

    e_async_pending_bool result = _async_pending_bool_pending;
    if (cancel != NULL && cancel->peek() != 0)
    {
        switch (m_current_state)
        {
            case _state_stat:
            case _state_decode:
                result = _async_pending_bool_false;
                break;
        }
    }

    if (result == _async_pending_bool_pending)
    {
        if (m_desired_state != m_current_state)
        {
            exit_current_state();
            enter_desired_state();
            m_current_state = m_desired_state;
        }

        switch (m_current_state)
        {
            case _state_stat:
                result = update_stat(file_reference);
                break;
            case _state_load:
                result = update_load(file_reference, cancel);
                break;
            case _state_decode:
                result = update_decode();
                break;
        }
    }

    if (result != _async_pending_bool_pending)
    {
        exit_current_state();
        m_current_state = _state_none;
        switch_state(_state_stat);
    }

    return result;
}

/* ---------- private code */

void c_load_game_variant_from_mglo_async::switch_state(e_state state)
{
    m_desired_state = state;
}

void c_load_game_variant_from_mglo_async::enter_desired_state(void)
{
    switch (m_desired_state)
    {
        case _state_load:
            new (m_load_buffer_task.get()) c_saved_game_file_load_buffer_async(m_buffer, m_file_size, 0x2000);
            break;
        case _state_decode:
            new (m_bitstream.get()) c_bitstream(m_buffer, m_file_size);
            break;
    }
}

void c_load_game_variant_from_mglo_async::exit_current_state(void)
{
    switch (m_current_state)
    {
        case _state_load:
            m_load_buffer_task.get()->~c_saved_game_file_load_buffer_async();
            break;
        case _state_decode:
            m_bitstream.get()->~c_bitstream();
            break;
    }
}

e_async_pending_bool c_load_game_variant_from_mglo_async::update_stat(s_file_reference * file_reference)
{
    e_async_pending_bool result = _async_pending_bool_false;
    if (file_get_size(file_reference, &m_file_size) && m_file_size <= sizeof(m_buffer))
    {
        switch_state(_state_load);
        result = _async_pending_bool_pending;
    }
    return result;
}

e_async_pending_bool c_load_game_variant_from_mglo_async::update_load(
    s_file_reference * file_reference,
    c_synchronized_int32 * cancel)
{
    e_async_pending_bool result = (*m_load_buffer_task.get())(file_reference, cancel);
    if (result == _async_pending_bool_true)
    {
        switch_state(_state_decode);
        result = _async_pending_bool_pending;
    }
    return result;
}

e_async_pending_bool c_load_game_variant_from_mglo_async::update_decode(void)
{
    m_game_variant.set_game_engine_index(_game_engine_type_megalogamengine);
    c_game_engine_custom_variant * custom_variant = m_game_variant.get_custom_variant_writeable();
    custom_variant->initialize();

    c_bitstream * bitstream = m_bitstream.get();
    bitstream->begin_reading();
    custom_variant->decode(bitstream);
    bitstream->finish_reading();
    custom_variant->validate();
    return static_cast<e_async_pending_bool>(!bitstream->error_occurred());
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
