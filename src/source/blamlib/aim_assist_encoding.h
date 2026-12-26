#pragma once
#ifndef __AIM_ASSIST_ENCODING_H__
#define __AIM_ASSIST_ENCODING_H__

/* ---------- headers */

/* ---------- constants */

enum e_aim_assist_encoding_precision
{
    _aim_assist_encoding_precision_0 = 0,
    _aim_assist_encoding_precision_1,
    k_aim_assist_encoding_precision_count
};

/* ---------- definitions */

class c_bitstream;
union vector3d;

/* ---------- prototypes */

extern void aim_assist_encode_lead_vector(c_bitstream * packet, vector3d const * lead_vector, e_aim_assist_encoding_precision precision);
extern void aim_assist_decode_lead_vector(c_bitstream * packet, vector3d * lead_vector, e_aim_assist_encoding_precision precision);
extern bool aim_assist_compare_lead_vectors(vector3d const * a, vector3d const * b, e_aim_assist_encoding_precision precision);
extern bool aim_assist_can_encode_lead_vector(vector3d * lead_vector);

/* ---------- globals */

/* ---------- public code */

#endif // __AIM_ASSIST_ENCODING_H__

