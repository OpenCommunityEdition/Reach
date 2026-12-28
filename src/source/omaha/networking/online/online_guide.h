#ifndef __ONLINE_GUIDE_H__
#define __ONLINE_GUIDE_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\cseries\language.h"
#include "omaha\text\static_wchar_string.h"
#include <string.h>
#include <xtl.h>
#include <xonline.h>

/* ---------- constants */

enum
{
    k_invite_task_message_length = 256
};

/* ---------- definitions */

class c_invite_task : public c_overlapped_task
{
public:
    c_invite_task(void);
    virtual ~c_invite_task(void);

    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);

    void set_controller_index(e_controller_index controller_index);
    void set_target_xuid(unsigned __int64 target_xuid);
    void set_message_text(wchar_t const * message_text);

private:
    e_controller_index m_controller_index;                  // +0x18
    unsigned __int64 m_target_xuid;                         // +0x20
    wchar_t m_message_text[k_invite_task_message_length];   // +0x28
};

class c_verify_strings_task_base : public c_overlapped_task
{
public:
    c_verify_strings_task_base(void);
    c_verify_strings_task_base(char const * file, long line);
    virtual ~c_verify_strings_task_base(void);

    virtual char const * get_context_string(void) const;
    virtual void reset(void);

    long get_string_count(void) const
    {
        return m_string_count;
    }
    e_language get_language(void) const
    {
        return m_language;
    }

protected:
    void initialize(e_language language, unsigned long string_count)
    {
        m_language = language;
        m_string_count = string_count;
    }

private:
    e_language m_language;
    unsigned long m_string_count;
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/online_guide.h"

template<unsigned long t_max_string_count, unsigned long t_max_string_length>
class c_verify_strings_task : public c_verify_strings_task_base
{
public:
    static unsigned long const k_max_string_count = t_max_string_count;
    static unsigned long const k_max_string_length = t_max_string_length;

    c_verify_strings_task(void) :
        c_verify_strings_task_base()
    {
        memset(m_results, 0, sizeof(m_results));
    }

    c_verify_strings_task(c_verify_strings_task const & other) :
        c_verify_strings_task_base(other),
        m_strings(other.m_strings)
    {
        memset(m_results, 0, sizeof(m_results));
    }

    void initialize(e_language language, wchar_t const ** strings, long string_count)
    {
        assert_tag_debug_untracked_jul_11_2011(347, strings);
        assert_tag_debug_untracked_jul_11_2011(348, string_count <= t_max_string_count);
        c_verify_strings_task_base::initialize(language, string_count);
        for (long index = 0; index < string_count; ++index)
        {
            m_strings[index].set(strings[index]);
        }
        memset(m_results, 0, sizeof(m_results));
    }

    virtual void reset(void)
    {
        c_verify_strings_task_base::reset();
        for (long index = 0; index < get_string_count(); ++index)
        {
            m_strings[index].clear();
        }
        memset(m_results, 0, sizeof(m_results));
    }

    virtual unsigned long start(void * platform_handle)
    {
        for (long index = 0; index < get_string_count(); ++index)
        {
            m_string_data[index].wStringSize = static_cast<WORD>(m_strings[index].length() + 1);
            m_string_data[index].pszString = m_strings[index].get_buffer();
        }
        return XStringVerify(
            0,
            get_language_iso_639_1_name(get_language()),
            get_string_count(),
            m_string_data.begin(),
            sizeof(m_results),
            reinterpret_cast<STRING_VERIFY_RESPONSE *>(m_results),
            static_cast<XOVERLAPPED *>(platform_handle));
    }

    wchar_t const * get_string(long index) const
    {
        return m_strings[index].get_string();
    }

    bool string_passed_verification(long index) const
    {
        return (index >= 0 &&
            index < reinterpret_cast<STRING_VERIFY_RESPONSE const *>(m_results)->wNumStrings &&
            reinterpret_cast<STRING_VERIFY_RESPONSE const *>(m_results)->pStringResult != NULL)
            ? SUCCEEDED(reinterpret_cast<STRING_VERIFY_RESPONSE const *>(m_results)->pStringResult[index])
            : false;
    }

private:
    s_static_array<c_static_wchar_string<t_max_string_length>, t_max_string_count> m_strings;
    s_static_array<STRING_DATA, t_max_string_count> m_string_data;
    unsigned long m_results[(sizeof(STRING_VERIFY_RESPONSE) + sizeof(HRESULT) * t_max_string_count + sizeof(unsigned long) - 1) / sizeof(unsigned long)];
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

extern unsigned long online_guide_show_gamer_card_ui(e_controller_index controller_index, unsigned __int64 xuid);
extern void online_guide_show_marketplace_offer(e_controller_index controller_index, unsigned __int64 offer_id);
extern unsigned long online_guide_show_friend_request_ui(e_controller_index controller_index, unsigned __int64 xuid);
extern unsigned long online_guide_show_player_review_ui(e_controller_index controller_index, unsigned __int64 target_xuid);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_GUIDE_H__

