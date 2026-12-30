#pragma once
#ifndef __PARTICLE_H__
#define __PARTICLE_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\effects\effect_globals.h"
#include "omaha\effects\material_effects.h"
#include "omaha\effects\particle_states.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

enum e_particle_attachment_type
{
    _particle_attachment_birth = 0,
    _particle_attachment_collision,
    _particle_attachment_death,
    _particle_attachment_first_collision,
    k_particle_attachment_type_count,
};

struct s_particle_attachment
{
    e_particle_attachment_type get_type(void) const;
    long get_tag_index(void) const;
    c_particle_state_list::e_particle_state_input get_primary_scale(void) const;
    c_particle_state_list::e_particle_state_input get_secondary_scale(void) const;

    s_tag_reference m_tag;
    unsigned char m_type;
    unsigned char m_skip_fraction;
    unsigned char m_primary_scale;
    unsigned char m_secondary_scale;
};

class c_particle
{
public:
    enum
    {
        k_random_seed_count_per_particle = 8,
    };

    short identifier;
    unsigned short m_flags : 13;
    unsigned short m_collision_countdown : 3;
    long m_next_particle;
    long m_parent_emitter_index;
    unsigned long m_gpu_address;
    float m_age;
    float m_inverse_lifespan;
    float m_emission_time;
    unsigned short m_random_seed[k_random_seed_count_per_particle];
    real_point3d m_position;
    vector3d m_velocity;
    unsigned char m_runtime_state[0x48];

    static void initialize_for_game(void);
    static void initialize_for_map(void);
    static void dispose_from_map(void);
    static void dispose_from_game(void);
    static long create(unsigned char priority);
    static void destroy(long datum_index);

    void play_attachments(enum e_particle_attachment_type attachment_type, long object_index, class c_particle_collision_event const * collision_event, c_particle_state_list const * state_list) const;
    void set_scales(unsigned long used_states, unsigned char primary_scale_input, unsigned char secondary_scale_input, float * primary_scale, float * secondary_scale) const;

    static __declspec(thread) struct s_data_array * x_data_array;

private:
    float calculate_effect_scale(void) const;
    void spawn_effect(long object_index, struct s_particle_attachment const * attachment, class c_particle_collision_event const * collision_event, c_particle_state_list const * state_list, struct s_location const * location) const;
    void spawn_sound(struct s_particle_attachment const * attachment, class c_particle_collision_event const * collision_event) const;
    void spawn_material_effect(struct s_particle_attachment const * attachment, class c_particle_collision_event const * collision_event, e_sweetener_size sweetener_size) const;

    static e_effect_holdback_type const x_holdback_type;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_H__
