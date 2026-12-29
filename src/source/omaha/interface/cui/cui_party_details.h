#pragma once
#ifndef __CUI_PARTY_DETAILS_H__
#define __CUI_PARTY_DETAILS_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_screen_pipe.h"
#include "omaha\interface\cui\cui_screen_reference.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_party_details_pipe_type = 0x001000E0,
    k_cui_party_details_pipe_id = 0x001000E0,
    k_cui_party_details_screen_name = 0x00020660
};

/* ---------- definitions */

class c_cui_screen_manager;
struct s_cui_screen_parameters;

class c_cui_party_details_parameters
{
public:
    c_cui_party_details_parameters(void);
    c_cui_party_details_parameters(unsigned __int64 xuid, s_player_identifier const & player_identifier);
    c_cui_party_details_parameters(unsigned __int64 xuid, s_network_session_status_data const & session_status_data);

    unsigned __int64 get_xuid(void) const
    {
        return m_xuid;
    }

    void set_xuid(unsigned __int64 xuid)
    {
        m_xuid = xuid;
    }

    s_player_identifier const & get_player_identifier(void) const
    {
        return m_player_identifier;
    }

    void set_player_identifier(s_player_identifier const & player_identifier)
    {
        m_player_identifier = player_identifier;
    }

    s_network_session_status_data const & get_network_session_status_data(void) const
    {
        return m_session_status_data;
    }

    s_network_session_status_data & get_network_session_status_data(void)
    {
        return m_session_status_data;
    }

    void set_network_session_status_data(s_network_session_status_data const & session_status_data)
    {
        m_session_status_data = session_status_data;
        m_has_session_status_data = true;
    }

    bool is_valid(void) const
    {
        return m_has_session_status_data;
    }

private:
    unsigned __int64 m_xuid;
    s_player_identifier m_player_identifier;
    s_network_session_status_data m_session_status_data;
    bool m_has_session_status_data;
};

class c_cui_party_details_reference : public c_cui_screen_reference
{
public:
    bool create_by_tag_index(
        c_cui_screen_manager * screen_manager,
        long tag_index,
        s_cui_screen_parameters const * screen_parameters,
        c_cui_party_details_parameters const * party_details_parameters);
    bool create_by_name(
        c_cui_screen_manager * screen_manager,
        long name,
        s_cui_screen_parameters const * screen_parameters,
        c_cui_party_details_parameters const * party_details_parameters);
    bool create(
        c_cui_screen_manager * screen_manager,
        s_cui_screen_parameters const * screen_parameters,
        c_cui_party_details_parameters const * party_details_parameters);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

class c_cui_party_details_pipe : public c_cui_screen_pipe
{
public:
    c_cui_party_details_pipe(void);
    c_cui_party_details_pipe(c_cui_party_details_parameters const & party_details_parameters);

    c_cui_party_details_parameters & get_parameters(void)
    {
        return m_parameters;
    }

private:
    c_cui_party_details_parameters m_parameters;
};

/* ---------- prototypes */

extern bool cui_party_details_reference_create(
    c_cui_party_details_reference * reference,
    c_cui_screen_manager * screen_manager,
    e_window_index window_index,
    e_controller_index controller_index,
    long screen_name,
    c_cui_party_details_parameters const * party_details_parameters);
extern bool cui_party_details_reference_create(
    c_cui_party_details_reference * reference,
    c_cui_screen_manager * screen_manager,
    e_window_index window_index,
    e_controller_index controller_index,
    c_cui_party_details_parameters const * party_details_parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_PARTY_DETAILS_H__
