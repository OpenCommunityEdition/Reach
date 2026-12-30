#pragma once
#ifndef __PARTICLE_DEFINITIONS_H__
#define __PARTICLE_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_particle_definition
{
public:
    long get_used_particle_states() const;
    bool get_particle_has_sweetener() const;
    unsigned long get_attachment_count() const;
    struct s_particle_attachment const * get_attachment(unsigned long index) const;

private:
    long m_definition_fields[115]; // 0x000..0x1CB
    long m_used_particle_states; // 0x1CC
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_DEFINITIONS_H__

