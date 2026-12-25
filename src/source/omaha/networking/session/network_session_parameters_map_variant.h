#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_MAP_VARIANT_H__
#define __NETWORK_SESSION_PARAMETERS_MAP_VARIANT_H__

/* ---------- headers */

#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_chunked.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

struct s_network_session_parameter_map_variant
{
    bool valid;
    unsigned char m_pad_01[3];
    c_opaque_data<c_map_variant, 55728, 4> map_variant;
};

class c_network_session_parameter_map_variant :
    public c_network_session_parameter_chunked<s_network_session_parameter_map_variant, 28672>
{
public:
    bool set(c_map_variant const * map_variant);
    c_map_variant const * get(void) const;
    bool request_change(c_map_variant const * map_variant);

private:
    virtual bool lossy_compare(s_network_session_parameter_map_variant * parameter, s_network_session_parameter_map_variant * compare_to);
    virtual void encode_update(c_bitstream * bitstream, s_network_session_parameter_map_variant const * map_variant);
    virtual bool decode_update(c_bitstream * bitstream, s_network_session_parameter_map_variant * map_variant);
    virtual void encode_change_request(c_bitstream * bitstream, s_network_session_parameter_map_variant const * map_variant);
    virtual bool decode_change_request(c_bitstream * bitstream, s_network_session_parameter_map_variant * map_variant);

    bool set_and_scrub_lossy_data(c_map_variant const * map_variant);
    static bool variant_valid(c_map_variant const * map_variant);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_MAP_VARIANT_H__
