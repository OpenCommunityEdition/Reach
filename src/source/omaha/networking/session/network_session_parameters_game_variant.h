#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_GAME_VARIANT_H__
#define __NETWORK_SESSION_PARAMETERS_GAME_VARIANT_H__

/* ---------- headers */

#include "omaha\game\game_engine_variant.h"
#include "omaha\networking\session\network_session_parameters_base.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

struct s_network_session_parameter_game_variant
{
    s_network_session_parameter_game_variant(void);

    bool valid;
    unsigned char m_pad_01[3];
    c_game_variant game_variant;
};

class c_network_session_parameter_game_variant :
    public c_generic_network_session_parameter_data<s_network_session_parameter_game_variant>
{
public:
    bool set(c_game_variant const * variant);
    bool request_change(c_game_variant const * variant);
    c_game_variant const * get(void) const;

private:
    virtual void encode_update(c_bitstream * bitstream, s_network_session_parameter_game_variant const * variant);
    virtual bool decode_update(c_bitstream * bitstream, s_network_session_parameter_game_variant * variant);
    virtual void encode_change_request(c_bitstream * bitstream, s_network_session_parameter_game_variant const * variant);
    virtual bool decode_change_request(c_bitstream * bitstream, s_network_session_parameter_game_variant * variant);
    virtual bool lossy_compare(s_network_session_parameter_game_variant * left, s_network_session_parameter_game_variant * right);
    bool set_and_scrub_lossy_data(c_game_variant const * variant);
    static bool variant_valid(c_game_variant const * variant);

    unsigned char m_pad_1F080[0x290EC - sizeof(c_generic_network_session_parameter_data<s_network_session_parameter_game_variant>)];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_GAME_VARIANT_H__
