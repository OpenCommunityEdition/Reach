#pragma once
#ifndef __SIMULATION_ENTITY_ENCODING_H__
#define __SIMULATION_ENTITY_ENCODING_H__

/* ---------- headers */

#include <string.h>

#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"

/* ---------- constants */

enum
{
    k_simulation_entity_maximum_component_block_delimiters = 10,
};

/* ---------- definitions */

class c_bitstream;
struct s_simulation_view_telemetry_data;

typedef c_flags_no_init<long, unsigned __int64, 64, s_default_enum_string_resolver> t_simulation_entity_update_mask_no_init;
typedef c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> t_simulation_entity_update_mask;

struct s_entity_update_encode_data
{
    s_entity_update_encode_data(void)
    {
        memset(this, 0, sizeof(*this));
    }
    void set_entity_index(long index)
    {
        entity_index = index;
    }

    bool is_creation;
    t_simulation_entity_update_mask update_mask;
    t_simulation_entity_update_mask * update_mask_written;
    long state_data_size;
    void const * state_data;
    void * m_unknown_1C;
    e_simulation_entity_type entity_type;
    c_bitstream * bitstream;
    long m_unknown_28;
    bool m_unknown_2C;
    long entity_index;
    long m_unknown_34;
};

struct s_entity_update_decode_data
{
    s_entity_update_decode_data(void)
    {
        memset(this, 0, sizeof(*this));
    }

    bool is_creation;
    t_simulation_entity_update_mask * update_mask;
    long state_data_size;
    void * state_data;
    c_bitstream * bitstream;
    bool m_unknown_14;
    e_simulation_entity_type entity_type;
};

struct s_entity_evaluate_update_inputs
{
    s_entity_evaluate_update_inputs(void)
    {
        memset(this, 0, sizeof(*this));
    }

    t_simulation_entity_update_mask update_mask; // 0x00
    unsigned long update_timestamp; // 0x08
    s_simulation_view_telemetry_data const * telemetry_data; // 0x0C
    void const * state_data; // 0x10
};

struct s_entity_evaluate_update_outputs
{
    s_entity_evaluate_update_outputs(void)
    {
        memset(this, 0, sizeof(*this));
    }

    bool m_unused; // 0x00
};

class c_entity_update_encode_helper
{
public:
    c_entity_update_encode_helper(void);
    ~c_entity_update_encode_helper(void);

    bool start_encoding_update(c_bitstream * bitstream, long required_leave_space_bits, long user_reserved_bits, long update_component_first_index, long update_component_count, t_simulation_entity_update_mask update_mask, long const * component_block_delimiters, long component_block_delimiters_count);
    bool start_encoding_update_simpler(c_bitstream * bitstream, long required_leave_space_bits, long user_reserved_bits, long update_component_first_index, long update_component_count, t_simulation_entity_update_mask update_mask, long component_block_delimiter);
    bool start_encoding_update_simplest(c_bitstream * bitstream, long required_leave_space_bits, long user_reserved_bits, long update_component_first_index, long update_component_count, t_simulation_entity_update_mask update_mask);
    void finish_encoding_update(t_simulation_entity_update_mask * update_mask_written);
    bool start_component(long update_component_index, char const * update_component_name);
    void finish_component(void);
    void cancel_component(void);
    void notify_of_bits_written_outside_of_components(long bits_written);

private:
    void handle_component_block_delimiter(long update_component_index);
    void skip_component_silently(long update_component_index);
    bool start_component_not_skipping_block(long update_component_index, char const * update_component_name);
    void finish_component_not_skipping_block(void);

    c_bitstream * m_bitstream; // 0x00
    long m_update_component_first_index; // 0x04
    long m_component_block_delimiters[k_simulation_entity_maximum_component_block_delimiters]; // 0x08
    long m_component_block_delimiters_count; // 0x30
    long m_update_component_next_frequency_shift_index; // 0x34
    bool m_skipping_component_block; // 0x38
    long m_update_component_count; // 0x3C
    t_simulation_entity_update_mask m_update_mask; // 0x40
    t_simulation_entity_update_mask m_update_considered_mask; // 0x48
    t_simulation_entity_update_mask m_update_overflowed_mask; // 0x50
    t_simulation_entity_update_mask m_update_skipped_mask; // 0x58
    t_simulation_entity_update_mask m_update_written_mask; // 0x60
    t_simulation_entity_update_mask m_update_cancelled_mask; // 0x68
    bool m_able_to_write_update; // 0x70
    long m_current_update_component_index; // 0x74
    long m_last_update_component_index; // 0x78
    char const * m_current_update_component_name; // 0x7C
    long m_required_leave_space_bits; // 0x80
    long m_user_reserved_bits; // 0x84
    long m_current_leave_space_bits; // 0x88
};

class c_entity_update_decode_helper
{
public:
    c_entity_update_decode_helper(void);
    ~c_entity_update_decode_helper(void);

    void start_decoding_update(c_bitstream * bitstream, long update_component_first_index, long update_component_count, long const * component_block_delimiters, long component_block_delimiters_count);
    void start_decoding_update_simpler(c_bitstream * bitstream, long update_component_first_index, long update_component_count, long component_block_delimiter);
    void start_decoding_update_simplest(c_bitstream * bitstream, long update_component_first_index, long update_component_count);
    void finish_decoding_update(t_simulation_entity_update_mask * update_mask_read);
    bool read_component(long update_component_index, char const * update_component_name);
    void skip_component(long update_component_index);
    t_simulation_entity_update_mask get_current_update_mask_read(void);

private:
    void read_handle_block_delimiters(long update_component_index);
    void read_validate_and_setup(long update_component_index);

    c_bitstream * m_bitstream; // 0x00
    long m_update_component_first_index; // 0x04
    long m_component_block_delimiters[k_simulation_entity_maximum_component_block_delimiters]; // 0x08
    long m_component_block_delimiters_count; // 0x30
    long m_update_component_next_frequency_shift_index; // 0x34
    bool m_skipping_component_block; // 0x38
    long m_update_component_count; // 0x3C
    t_simulation_entity_update_mask m_update_mask_read; // 0x40
    long m_last_update_component_index; // 0x48
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_ENTITY_ENCODING_H__
