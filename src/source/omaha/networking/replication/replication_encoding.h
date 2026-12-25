#pragma once
#ifndef __REPLICATION_ENCODING_H__
#define __REPLICATION_ENCODING_H__

/* ---------- headers */

#include "blamlib\aim_assist_encoding.h"
#include "omaha\game\aim_assist.h"
#include "omaha\game\aim_target.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\replication\replication_entity.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_player_motion;
struct s_player_prediction;

struct s_player_predicted_aim_assist
{
    c_aim_target_predicted target; // 0x0
    float primary_autoaim_level; // 0xC
    float secondary_autoaim_level; // 0x10
    vector3d lead_vector; // 0x14
    c_flags_no_init<e_aim_assist_targeting_result_flags, unsigned char, k_aim_assist_targeting_result_flag_count> flags; // 0x20
};

class c_player_prediction_object
{
public:
    void initialize(void);
    bool is_valid(void) const;
    void encode(c_bitstream * packet, e_replication_entity_encoding_type entity_encoding_type, bool encode_for_networking) const;
    void decode(c_bitstream * packet, e_replication_entity_encoding_type entity_encoding_type, bool decode_for_networking);
    void set_object_index(long object_index);
    long get_object_index(void) const;
    void prepare_for_gameworld(void);

private:
    long m_entity_index; // 0x0
    long m_object_glue_index; // 0x4
};

/* ---------- prototypes */

extern void player_motion_encode(c_bitstream * packet, s_player_motion const * motion);
extern bool player_motion_decode(c_bitstream * packet, s_player_motion * motion);
extern bool player_motion_compare(s_player_motion const * motion1, s_player_motion * motion2);
extern bool player_motion_valid(s_player_motion const * motion);
extern void predicted_aim_assist_clear(s_player_predicted_aim_assist * aim_assist);
extern void predicted_aim_assist_encode(c_bitstream * packet, s_player_predicted_aim_assist const * aim_assist, bool predicted_aim_assist_valid, e_aim_assist_encoding_precision precision);
extern bool predicted_aim_assist_decode(c_bitstream * packet, s_player_predicted_aim_assist * aim_assist, e_aim_assist_encoding_precision precision);
extern bool predicted_aim_assist_compare(s_player_predicted_aim_assist const * aim_assist1, s_player_predicted_aim_assist * aim_assist2);
extern void player_prediction_encode(c_bitstream * packet, s_player_prediction const * prediction, bool encode_for_networking);
extern bool player_prediction_decode(c_bitstream * packet, s_player_prediction * prediction, bool decode_for_networking);
extern bool real_vector3d_compare_identical(vector3d const * vector_1, vector3d const * vector_2);
extern bool player_prediction_compare_identical(s_player_prediction const * prediction_1, s_player_prediction const * prediction_2);
extern bool player_prediction_valid(s_player_prediction const * prediction);

/* ---------- globals */

/* ---------- public code */

#endif // __REPLICATION_ENCODING_H__

