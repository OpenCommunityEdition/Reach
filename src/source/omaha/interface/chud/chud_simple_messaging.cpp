#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_simple_messaging.cpp"

/* ---------- headers */

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\interface\chud\chud_megalo.h"
#include "omaha\interface\chud\chud_simple_messaging.h"
#include "omaha\memory\crc.h"
#include "omaha\multithreading\threads.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void chud_simple_messaging_post(
    e_output_user_index output_user_index,
    c_static_string<256> const * text,
    c_chud_simple_messaging_message_parameters const * parameters)
{
    if (game_time_initialized() && output_user_index >= 0 && output_user_index < k_number_of_output_users)
    {
        c_chud_simple_messaging_manager::get(output_user_index)->post(text, parameters);
    }
}

void c_chud_simple_messaging_manager::post(
    c_static_string<256> const * text,
    c_chud_simple_messaging_message_parameters const * parameters)
{
    long checksum = fast_checksum_buffer(fast_checksum_new(), text->get_string(), text->length());
    long message_index = find_message_index_by_checksum(checksum);
    if (message_index == NONE)
    {
        long new_message_index = allocate_message_index();
        if (new_message_index != NONE)
        {
            s_chud_simple_messaging_message * message = &m_messages[new_message_index];
            message->text.set_char(*text);
            message->checksum = checksum;
            message->parameters = *parameters;
            memset(&message->state, 0, sizeof(message->state));
            message->state.remaining_ticks = static_cast<float>(game_seconds_to_ticks_round(parameters->duration_seconds));
        }
    }
    else
    {
        s_chud_simple_messaging_message * message = &m_messages[message_index];
        message->parameters = *parameters;
        memset(&message->state, 0, sizeof(message->state));
        message->state.remaining_ticks = static_cast<float>(game_seconds_to_ticks_round(parameters->duration_seconds));
    }
}

void c_chud_simple_messaging_manager::update(e_output_user_index output_user_index)
{
    for (long message_index = 0; message_index < k_message_count; message_index++)
    {
        if (m_messages[message_index].valid)
        {
            m_messages[message_index].state.remaining_ticks -= 1.0f;
            if (m_messages[message_index].state.remaining_ticks < 0.0f)
            {
                free_message_index(message_index);
            }
        }
    }
}

void c_chud_simple_messaging_manager::reset(void)
{
    for (long message_index = 0; message_index < k_message_count; message_index++)
    {
        if (m_messages[message_index].valid)
        {
            free_message_index(message_index);
        }
    }
}

/* ---------- private code */

void c_chud_simple_messaging_message_parameters::initialize(void)
{
    memset(this, 0, sizeof(*this));
    x = 0.0f;
    y = 0.0f;
    duration_seconds = 1.0f;
    color = static_cast<unsigned long>(NONE);
    scale = 1.0f;
    field_14 = 0.0f;
}

void c_chud_simple_messaging_message_parameters::dispose(void)
{
}

long c_chud_simple_messaging_manager::find_message_index_by_checksum(long checksum)
{
    long result = NONE;
    for (long message_index = 0; message_index < k_message_count; message_index++)
    {
        if (m_messages[message_index].valid && m_messages[message_index].checksum == checksum)
        {
            result = message_index;
            break;
        }
    }
    return result;
}

long c_chud_simple_messaging_manager::allocate_message_index(void)
{
    long result = NONE;
#line 148
    assert_tag_debug_untracked_jul_11_2011(148, is_main_thread());
    for (long message_index = 0; message_index < k_message_count; message_index++)
    {
        if (!m_messages[message_index].valid)
        {
            m_messages[message_index].valid = true;
            result = message_index;
            break;
        }
    }
    return result;
}

void c_chud_simple_messaging_manager::free_message_index(long message_index)
{
#line 166
    assert_tag_debug_untracked_jul_11_2011(166, is_main_thread());
#line 167
    assert_tag_debug_untracked_jul_11_2011(167, m_messages[message_index].valid);
    m_messages[message_index].valid = false;
}
