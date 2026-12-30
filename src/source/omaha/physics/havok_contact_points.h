#pragma once
#ifndef __HAVOK_CONTACT_POINTS_H__
#define __HAVOK_CONTACT_POINTS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- definitions */

class c_havok_contact_point
{
public:
    void set_impact_datum_index(long index);
    long get_rigid_body_index_a(void) const;
    long get_contact_point_object_index(void) const;
    vector3d const * get_normal(void) const;
    bool get_life_cycle_flag_is_deleted(void) const;
    bool matches_contact_description(unsigned short contact_point_id, long structure_bsp_index, long havok_component_index_b, long rigid_body_index_a, long rigid_body_index_b) const;
    void update(bool is_new, class hkVector4 const * position, class hkVector4 const * normal, class hkpDynamicsContactMgr * contact_mgr, class hkpShape const * shape, bool flipped, long havok_component_index_a, long rigid_body_index_a);

private:
    unsigned char m_data[80];
};

class c_havok_contact_point_iterator
{
public:
    c_havok_contact_point_iterator(long object_index, bool include_inactive);
    void next(void);
    bool valid(void);
    c_havok_contact_point * get_contact_point(void);

private:
    unsigned char m_data[16];
};

/* ---------- prototypes */

extern long havok_object_contact_point_count(long object_index);
extern struct s_data_array * g_havok_contact_point_data;

#endif // __HAVOK_CONTACT_POINTS_H__
