#pragma once
#ifndef __AIM_TARGET_H__
#define __AIM_TARGET_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_aim_target_object;
class c_aim_target_predicted;
class c_aim_target_simulation_entity;
class c_bitstream;
struct s_model_target;
struct s_simulation_view_telemetry_data;
union real_point3d;

class c_aim_target_base
{
public:
    enum e_aim_target_type
    {
        _aim_target_type_none = 0,
        _aim_target_type_object,
        _aim_target_type_laser_designation,
        k_aim_target_type_count
    };

protected:
    c_aim_target_base(void);

public:
    bool is_object(void) const;
    bool is_laser_designation(void) const;
    bool has_model(void) const;
    long get_object_model(void) const;
    void set_object_model(long object_model);

protected:
    c_enum<e_aim_target_type, unsigned char, _aim_target_type_none, k_aim_target_type_count> m_type; // 0x0
    long m_object_model; // 0x4
};

class c_aim_target_object :
    public c_aim_target_base
{
public:
    c_aim_target_object(void);
    void reset(void);
    bool is_valid_for_encoding(void) const;
    long get_object_index(void) const;
    long get_laser_designation(void) const;
    bool equals(long object_index) const;
    bool equals(c_aim_target_object const * target) const;
    void set_object_index(long object_index);
    void set_laser_designation(long laser_designation);
    bool is_valid(void) const;
    bool is_trackable(void) const;
    s_model_target const * get_model_target(void) const;
    void get_target_point(real_point3d * target_point) const;
    void encode(c_bitstream * bitstream) const;
    bool decode(c_bitstream * bitstream);
    bool setup(c_aim_target_predicted * new_target) const;
    bool setup(c_aim_target_simulation_entity * new_target) const;
    char const * object_describe(void) const;

private:
    long get(e_aim_target_type type) const;
    void set(long target_index, e_aim_target_type type);

    long m_target_index; // 0x8
};

class c_aim_target_predicted :
    public c_aim_target_base
{
public:
    c_aim_target_predicted(void);
    void reset(void);
    bool is_valid(void) const;
    long get_entity_index(void) const;
    long get_laser_designation(void) const;
    void set_entity_index(long entity_index);
    void set_laser_designation(long laser_designation);
    void encode(c_bitstream * packet) const;
    bool decode(c_bitstream * packet);
    bool setup(c_aim_target_object * new_target) const;

private:
    long get(e_aim_target_type type) const;
    void set(long target_index, e_aim_target_type type);

    long m_target_index; // 0x8
};

class c_aim_target_simulation_entity :
    public c_aim_target_base
{
public:
    c_aim_target_simulation_entity(void);
    bool is_valid(void) const;
    bool is_active(s_simulation_view_telemetry_data const * telemetry_data) const;
    void reset(void);
    long get_entity_index(void) const;
    long get_laser_designation(void) const;
    void set_entity_index(long entity_index);
    void set_laser_designation(long laser_designation);
    bool prepare_for_gameworld(void);
    void rotate_entity_index(void);
    bool setup(c_aim_target_object * new_target) const;
    void encode(c_bitstream * bitstream, bool encode_for_networking) const;
    void decode(c_bitstream * bitstream, bool decode_for_networking);

private:
    long get(e_aim_target_type type) const;
    void set(long target_index, e_aim_target_type type);

    bool m_valid; // 0x8
    long m_target_index; // 0xC
    long m_object_glue_index; // 0x10
};

/* ---------- prototypes */

extern void aim_target_find_hud_aim_target(c_aim_target_object const * aim_target, c_aim_target_object * out_aim_target);

/* ---------- globals */

/* ---------- public code */

#endif // __AIM_TARGET_H__

