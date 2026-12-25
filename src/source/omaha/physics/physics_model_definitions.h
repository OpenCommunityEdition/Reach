#ifndef __PHYSICS_MODEL_DEFINITIONS_H__
#define __PHYSICS_MODEL_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_physics_model_definition_tag = 'phmo',
};

enum e_physics_model_rigid_body_flags
{
    _physics_model_rigid_body_is_expensive_plant_bit_18 = 18,
    _physics_model_rigid_body_is_expensive_plant_bit_19 = 19,
};

/* ---------- definitions */

struct s_physics_model_rigid_body
{
    unsigned char m_pad_00[0xA0];
    unsigned long flags;
    unsigned char m_pad_A4[0xC0 - 0xA4];
};

struct s_physics_model_definition
{
    unsigned char m_pad_00[0x5C];
    s_tag_block rigid_bodies;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PHYSICS_MODEL_DEFINITIONS_H__
