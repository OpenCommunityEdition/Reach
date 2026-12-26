#ifndef __GAME_VARIANT_H__
#define __GAME_VARIANT_H__
#pragma once

/* ---------- headers */

#include "blamlib\game_variant_macro_hell.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cache\security_functions.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\saved_games\saved_game_files.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_variant.h"

/* ---------- constants */

enum
{
    k_game_variant_storage_size = 0xF800,
};

/* ---------- definitions */

class c_bitstream;
class c_game_engine_base_variant;
class c_game_engine_custom_variant;
class c_game_engine_sandbox_variant;
class c_game_engine_survival_variant;
enum e_text_value_pair_parameter_type;

class c_game_variant
{
public:
    c_game_variant(void);

    void get_storage(c_game_engine_base_variant const ** out_variant, unsigned int * out_variant_size) const;
    void get_storage(c_game_engine_base_variant ** out_variant, unsigned int * out_variant_size);
    unsigned __int64 get_unique_id(void) const;
    void encode(c_bitstream * packet) const;
    bool decode(c_bitstream * packet);
    bool lossy_compare(c_game_variant * other);
    void copy_from_unsafe(c_game_variant const * other);
    void copy_from_and_validate(c_game_variant const * other);
    bool is_equal_to(c_game_variant const * other) const;
    void recreate_variant_vtable_for_game_engine_index(e_game_engine_type game_engine_index);
    long get_variant_size_for_game_engine_index(e_game_engine_type game_engine_index) const;
    void set_game_engine_index(e_game_engine_type game_engine_index);
    bool get_rules_are_symmetric(void) const;
    bool get_integer_game_engine_setting(e_game_variant_parameter parameter, long * out_value) const;
    bool get_string_id_game_engine_setting(e_game_variant_parameter parameter, long * out_value) const;
    bool set_integer_game_engine_setting(e_game_variant_parameter parameter, long value);
    bool set_string_id_game_engine_setting(e_game_variant_parameter parameter, long value);
    static e_text_value_pair_parameter_type get_expected_game_engine_setting_parameter_type(e_game_variant_parameter parameter);
    c_game_engine_base_variant * get_active_variant_writeable(void);

    e_game_engine_type get_game_engine_index(void) const
    {
        return m_game_engine_index;
    }

    c_game_engine_base_variant const * get_active_variant(void) const
    {
        return (c_game_engine_base_variant const *)m_variant_storage;
    }

    bool is_custom_variant(void) const
    {
        return get_game_engine_index() == _game_engine_type_megalogamengine || get_game_engine_index() == _game_engine_type_sandbox;
    }

    c_game_engine_sandbox_variant * get_sandbox_variant_writeable(void)
    {
#line 180
        vassert_tag_debug_untracked_jul_11_2011(180, get_game_engine_index()==_game_engine_type_sandbox, "this variant is not the sandbox editor!");
        return (c_game_engine_sandbox_variant *)get_active_variant();
    }

    c_game_engine_custom_variant * get_custom_variant_writeable(void)
    {
#line 181
        vassert_tag_debug_untracked_jul_11_2011(181, get_game_engine_index()==_game_engine_type_megalogamengine || get_game_engine_index()==_game_engine_type_sandbox, "this variant is not custom!");
        return (c_game_engine_custom_variant *)get_active_variant();
    }

    c_game_engine_survival_variant * get_survival_variant_writeable(void)
    {
#line 183
        vassert_tag_debug_untracked_jul_11_2011(183, get_game_engine_index()==_game_engine_type_survival, "this variant is not survival!");
        return (c_game_engine_survival_variant *)get_active_variant();
    }

    c_game_engine_sandbox_variant const * get_sandbox_variant(void) const
    {
#line 185
        vassert_tag_debug_untracked_jul_11_2011(185, get_game_engine_index()==_game_engine_type_sandbox, "this variant is not the sandbox editor!");
        return (c_game_engine_sandbox_variant const *)get_active_variant();
    }

    c_game_engine_custom_variant const * get_custom_variant(void) const
    {
#line 186
        vassert_tag_debug_untracked_jul_11_2011(186, get_game_engine_index()==_game_engine_type_megalogamengine || get_game_engine_index()==_game_engine_type_sandbox, "this variant is not custom!");
        return (c_game_engine_custom_variant const *)get_active_variant();
    }

    c_game_engine_survival_variant const * get_survival_variant(void) const
    {
#line 188
        vassert_tag_debug_untracked_jul_11_2011(188, get_game_engine_index()==_game_engine_type_survival, "this variant is not survival!");
        return (c_game_engine_survival_variant const *)get_active_variant();
    }

protected:
    bool get_game_engine_setting(e_game_variant_parameter parameter, e_text_value_pair_parameter_type parameter_type, long * out_value) const;
    bool set_game_engine_setting(e_game_variant_parameter parameter, e_text_value_pair_parameter_type parameter_type, long value);

public:
    e_game_engine_type m_game_engine_index; // 0x0
    unsigned char m_variant_storage[k_game_variant_storage_size]; // 0x4, holds the c_game_engine_*_variant selected by m_game_engine_index
}; // 0xF804

#pragma pack(push, 1)
struct s_blf_chunk_game_variant
{
    enum
    {
        k_chunk_type = 'mpvr',
        k_version_major = 54,
        k_version_minor = 1,
        k_maximum_encoded_size = 20480,
    };

    s_blf_chunk_game_variant(void)
    {
        header.setup(k_chunk_type, sizeof(s_blf_chunk_game_variant), k_version_major, k_version_minor);
    }

    void encode_from(c_game_variant const * variant);
    bool decode_to(c_game_variant * out_variant) const;

    s_blf_header header; // 0x0
    s_network_http_request_hash hash; // 0xC
    unsigned char m_pad_20[4]; // 0x20
    unsigned long encoded_size; // 0x24
    unsigned char encoded_variant[k_maximum_encoded_size]; // 0x28
}; // 0x5028

struct s_blffile_game_variant : public s_blffile_saved_game_file
{
    s_blffile_game_variant(void)
    {
    }

    bool copy_to_and_validate(c_game_variant * out_variant, bool * out_variant_is_valid) const;

    s_blf_chunk_game_variant variant; // 0x2F0
    s_blf_chunk_end_of_file end_of_file; // 0x5318
}; // 0x5329
#pragma pack(pop)

/* ---------- prototypes */

extern unsigned __int64 game_variant_get_uid(c_game_variant const * game_variant);
extern void game_variant_initialize_built_in_metadata(c_game_variant * game_variant, unsigned __int64 timestamp);
extern void game_variant_update_built_in_metadata(c_game_variant * game_variant);
extern void game_variant_update_built_in_localized_metadata(c_game_variant * game_variant);
extern bool game_variant_change_custom_variant_type(c_game_variant const * in_game_variant, e_game_engine_type new_game_engine_type, c_game_variant * out_game_variant);

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __GAME_VARIANT_H__

