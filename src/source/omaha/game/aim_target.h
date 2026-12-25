#pragma once
#ifndef __AIM_TARGET_H__
#define __AIM_TARGET_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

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

private:
    long get(e_aim_target_type type) const;
    void set(long target_index, e_aim_target_type type);

    long m_target_index; // 0x8
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __AIM_TARGET_H__

