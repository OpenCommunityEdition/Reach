#pragma once
#ifndef __REPLICATION_ENTITY_H__
#define __REPLICATION_ENTITY_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"

/* ---------- constants */

enum
{
    k_replication_entity_table_length = 1024,
    k_replication_entity_index_bits = 10,
    k_replication_entity_index_mask = (1 << k_replication_entity_index_bits) - 1,
    k_replication_entity_seed_bits = 2,
    k_replication_entity_seed_shift = 32 - k_replication_entity_seed_bits,
    k_replication_entity_creation_nonce_bits = 8,
};

enum e_replication_entity_flags
{
    _replication_entity_allocated_flag = 0,
    _replication_entity_marked_for_deletion_flag,
    _replication_entity_local_flag,
    _replication_entity_requires_explicit_deletion_flag,
    _replication_entity_processing_for_reuse_flag,

    k_replication_entity_flags_count
};

enum e_replication_entity_encoding_type
{
    _replication_entity_encoding_type_object = 0,
    _replication_entity_encoding_type_object_prefer_biped_or_vehicle,
    _replication_entity_encoding_type_biped,
    _replication_entity_encoding_type_vehicle,
    _replication_entity_encoding_type_biped_or_vehicle,
    _replication_entity_encoding_type_projectile,
    _replication_entity_encoding_type_non_object,
    _replication_entity_encoding_type_any,
    _replication_entity_encoding_type_none,

    k_replication_entity_encoding_type_count
};

enum e_replication_entity_allocation_bucket
{
    _replication_entity_allocation_bucket_non_object = 0,
    _replication_entity_allocation_bucket_biped,
    _replication_entity_allocation_bucket_vehicle,
    _replication_entity_allocation_bucket_projectile,
    _replication_entity_allocation_bucket_misc_object,

    k_replication_entity_allocation_bucket_count
};

/* ---------- definitions */

class c_bitstream;

struct s_allocation_bucket_configuration
{
    long first_absolute_index;
    long entity_count;
};

typedef c_flags<e_replication_entity_flags, unsigned char, k_replication_entity_flags_count> c_replication_entity_flags;

struct s_replication_entity_data
{
    c_replication_entity_flags flags; // 0x0
    unsigned char seed; // 0x1
    unsigned long creation_nonce; // 0x4
    unsigned long deletion_mask; // 0x8
};

class c_replication_entity_bucket_encoding_scope_controller
{
public:
    c_replication_entity_bucket_encoding_scope_controller(bool enabled);
    ~c_replication_entity_bucket_encoding_scope_controller(void);

private:
    bool m_previous_bucket_encoding_enabled;
};

/* ---------- prototypes */

void replication_entity_get_allocation_range_for_type(e_simulation_entity_type entity_type, long * first_absolute_index, long * entity_count, long * out_bucket_index);
void replication_entity_set_bucket_encoding_enabled(bool enabled);
bool replication_entity_get_bucket_encoding_enabled(void);
bool replication_entity_bucket_encoding_setting_is_overridden(void);
void replication_entity_reset_on_entity_manager_reset(void);
e_replication_entity_encoding_type operator++(e_replication_entity_encoding_type & value, int);
bool replication_entity_index_can_be_encoded(e_replication_entity_encoding_type entity_encoding_type, long entity_index);
void replication_entity_get_encoding_range_for_encoding_type(char const * name, e_replication_entity_encoding_type entity_encoding_type, long * first_absolute_index, long * entity_count);
void replication_entity_index_encode(char const * name, c_bitstream * packet, e_replication_entity_encoding_type entity_encoding_type, long entity_index);
void replication_entity_index_decode(char const * name, c_bitstream * packet, e_replication_entity_encoding_type entity_encoding_type, long * out_entity_index);
bool replication_entity_first_creation_nonce_is_newer(unsigned long first_creation_nonce, unsigned long second_creation_nonce);

/* ---------- globals */

/* ---------- public code */

#endif // __REPLICATION_ENTITY_H__
