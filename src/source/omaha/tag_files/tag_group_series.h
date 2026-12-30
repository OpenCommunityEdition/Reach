#ifndef __TAG_GROUP_SERIES_H__
#define __TAG_GROUP_SERIES_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

enum e_tag_field
{
    _field_string = 0,
    _field_long_string = 1,
    _field_string_id = 2,
    _field_old_string_id = 3,
    _field_char_integer = 4,
    _field_short_integer = 5,
    _field_long_integer = 6,
    _field_angle = 8,
    _field_tag = 9,
    _field_char_enum = 10,
    _field_enum = 11,
    _field_long_enum = 12,
    _field_long_flags = 13,
    _field_word_flags = 14,
    _field_byte_flags = 15,
    _field_point_2d = 16,
    _field_rgb_color = 18,
    _field_real = 20,
    _field_real_fraction = 21,
    _field_real_point_2d = 22,
    _field_real_point_3d = 23,
    _field_real_vector_3d = 25,
    _field_real_euler_angles_3d = 28,
    _field_real_rgb_color = 31,
    _field_angle_bounds = 36,
    _field_real_bounds = 37,
    _field_tag_reference = 39,
    _field_block = 40,
    _field_word_block_flags = 42,
    _field_char_block_index = 44,
    _field_short_block_index = 46,
    _field_custom_short_block_index = 47,
    _field_long_block_index = 48,
    _field_custom_long_block_index = 49,
    _field_data = 50,
    _field_pad = 52,
    _field_useless_pad = 53,
    _field_skip = 54,
    _field_explanation = 55,
    _field_custom = 56,
    _field_struct = 57,
    _field_array = 58,
    _field_resource = 59,
    _field_interop = 60,
    _field_terminator = 61,
    k_tag_field_count = 62,
};

enum e_tag_field_base_type
{
    _tag_field_base_type_block = 1,
    _tag_field_base_type_custom_block_index = 2,
    _tag_field_base_type_char_enum = 4,
    _tag_field_base_type_custom_block = 5,
    _tag_field_base_type_long_block_flags = 7,
};

/* ---------- definitions */

struct s_tag_struct_definition;
struct s_tag_field;
struct s_string_list_definition;
struct byte_swap_definition;
class c_tag_struct_vtable_interface;
class c_tag_memory_attributes;
template<typename t_type> class c_wrapped_array;

struct s_block_index_custom_search_definition;
struct s_tag_data_definition;
struct s_tag_resource_definition;

struct s_string_list_definition_source
{
    char const *file;
    long line;
};

struct s_string_list_definition
{
    char const *name;
    long string_count;
    char const * const *strings;
    void const *postprocess_proc;
    void const *postprocess_context;
    s_string_list_definition_source source;
};

struct s_tag_block_definition
{
    char const *name;
    char const *block_name;
    long maximum_element_count;
    char const *maximum_element_count_string;
    s_tag_struct_definition *struct_definition;
    s_tag_field const *get_fields(void) const;
    __int64 get_exploded_maximum_block_size(void) const;
    char const *get_block_name(void) const;
    long get_alignment_bits(void) const;
    long get_element_size(void) const;
    long get_cache_file_element_size(void) const;
    byte_swap_definition *get_byte_swap_definition(void) const;
    c_tag_struct_vtable_interface const *get_struct_vtable(void) const;
    bool does_not_exist_in_cache_build(void) const;
    c_tag_memory_attributes const &get_memory_attributes(void) const;
    struct s_tag_persistent_identifier const &get_persistent_identifier(void) const;
};

struct s_tag_array_definition
{
    char const *name;
    long element_count;
    char const *element_count_string;
    s_tag_struct_definition *struct_definition;
    long get_element_size(void) const;
    char const *get_array_name(void) const;
};

struct s_tag_resource_definition_runtime_data
{
    s_tag_resource_definition const *next_definition;
};

struct s_tag_resource_definition
{
    char const * name;
    unsigned long flags;
    s_tag_struct_definition *struct_definition;
    void const *resource_vtable;
    unsigned long persistent_flags;
    char const *file;
    long line;
    s_tag_resource_definition_runtime_data runtime_data;
    char const *get_resource_name(void) const;
    long get_alignment_bits(void) const;
    long get_resource_size(void) const;
    struct s_tag_persistent_identifier const & get_persistent_identifier(void) const;
    char const * get_pretty_name(void) const;
    bool streamed(void) const;
};

struct s_tag_persistent_identifier
{
    unsigned long data[4];
};

class c_tag_resource_definition_dictionary
{
public:
    c_tag_resource_definition_dictionary(void);
    virtual s_tag_resource_definition const * lookup_resource_definition(s_tag_persistent_identifier const & identifier) = 0;
};

class c_tag_interop_vtable_interface;

struct s_tag_interop_definition
{
    s_tag_persistent_identifier identifier;
    s_tag_struct_definition *descriptor_struct_definition;
    c_tag_interop_vtable_interface const *interop_vtable;
    char const *name;
    s_tag_interop_definition const *next_definition;

    long get_descriptor_size(void) const;
    c_tag_interop_vtable_interface const *get_interop_vtable(void) const;
    s_tag_struct_definition const *get_descriptor_definition(void) const;
    s_tag_struct_definition *get_descriptor_definition(void);
    s_tag_persistent_identifier const &get_interop_type_identifier(void) const;
    char const *get_interop_name(void) const;
};

enum e_tag_reference_definition_flag
{
    _tag_reference_definition_not_a_dependency_bit = 0,
    _tag_reference_definition_dont_resolve_in_editor_bit = 1,
    _tag_reference_definition_resolved_manually_bit = 2,
    _tag_reference_definition_resolved_by_game_bit = 3,
    _tag_reference_definition_not_a_resource_dependency_bit = 4,
    _tag_reference_definition_dependency_for_cache_file_sharing_bit = 5,
    k_tag_reference_definition_flag_count,
};

struct s_tag_reference_definition
{
    unsigned long flags;
    unsigned long group_tag;
    unsigned long const *group_tags;
};

struct s_custom_tool_command_definition
{
    char const * command;
    void (*argument_callback)(long tag_index, long argument_index, char * buffer, long buffer_size);
    void * context;
};

struct s_tag_field
{
    e_tag_field type;
    char const *name;
    void const *definition;
    void const *custom_data;
};

struct s_tag_field_slider_definition
{
    float minimum;
    float maximum;
    float step;
};

template<e_tag_field k_field_type>
struct s_tag_field_type_traits;

template<> struct s_tag_field_type_traits<_field_tag_reference> { typedef s_tag_reference_definition t_definition; };
template<> struct s_tag_field_type_traits<_field_block> { typedef s_tag_block_definition t_definition; };
template<> struct s_tag_field_type_traits<_field_data> { typedef s_tag_data_definition t_definition; };
template<> struct s_tag_field_type_traits<_field_struct> { typedef s_tag_struct_definition t_definition; };
template<> struct s_tag_field_type_traits<_field_array> { typedef s_tag_array_definition t_definition; };
template<> struct s_tag_field_type_traits<_field_resource> { typedef s_tag_resource_definition t_definition; };
template<> struct s_tag_field_type_traits<_field_interop> { typedef s_tag_interop_definition t_definition; };

template<e_tag_field_base_type k_field_base_type>
struct s_tag_field_base_type_traits;

template<> struct s_tag_field_base_type_traits<_tag_field_base_type_block> { typedef s_tag_block_definition t_definition; };
template<> struct s_tag_field_base_type_traits<_tag_field_base_type_custom_block_index> { typedef s_block_index_custom_search_definition t_definition; };
template<> struct s_tag_field_base_type_traits<_tag_field_base_type_char_enum> { typedef s_string_list_definition t_definition; };
template<> struct s_tag_field_base_type_traits<_tag_field_base_type_custom_block> { typedef s_tag_block_definition t_definition; };
template<> struct s_tag_field_base_type_traits<_tag_field_base_type_long_block_flags> { typedef s_string_list_definition t_definition; };

/* ---------- prototypes */

extern bool tag_persistent_identifiers_equal(s_tag_persistent_identifier const &a, s_tag_persistent_identifier const &b);
extern long tag_field_size(s_tag_field const *field);
extern long tag_field_cache_size(s_tag_field const *field);
extern char *append_tag_field_name(char *buffer, char const *name, long buffer_length);
extern c_wrapped_array<char const> get_bounded_tag_field_name(char const *name);
extern e_tag_field_base_type tag_field_get_base_type(s_tag_field const *field);
extern e_tag_field_base_type tag_field_type_get_base_type(e_tag_field field_type);
extern long tag_field_type_raw_size(e_tag_field field_type);

template<e_tag_field k_field_type>
extern typename s_tag_field_type_traits<k_field_type>::t_definition *get_field_definition(s_tag_field const *field);

extern bool tag_field_is_non_custom_block_reference(s_tag_field const *field);
extern bool tag_field_is_block_reference(s_tag_field const *field);
extern s_tag_block_definition const *tag_field_get_block_reference_definition(s_tag_field const *field);
extern bool tag_field_is_aggregate(s_tag_field const *field);
extern bool tag_field_is_inlined_aggregate(s_tag_field const *field);
extern bool tag_field_is_external_aggregate(s_tag_field const *field);
extern long tag_field_get_inline_aggregate_count(s_tag_field const *field);
extern s_tag_struct_definition const *tag_field_get_aggregate_definition(s_tag_field const *field);
extern long tag_field_get_external_element_count(s_tag_field const *field, void const *external_aggregate);
extern long tag_field_get_external_maximum_element_count(s_tag_field const *field);
extern s_string_list_definition const *tag_field_get_string_list_definition(s_tag_field const *field);

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_series.h"

#line 59
template<e_tag_field_base_type k_field_base_type>
typename s_tag_field_base_type_traits<k_field_base_type>::t_definition const *get_field_definition(s_tag_field const *field)
{
    assert_tag_debug_untracked_jul_11_2011(61, field);
    assert_tag_debug_untracked_jul_11_2011(62, tag_field_get_base_type(field)==k_field_base_type);
    return static_cast<typename s_tag_field_base_type_traits<k_field_base_type>::t_definition const *>(field->definition);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")


#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_series.h"

template<e_tag_field k_field_type>
typename s_tag_field_type_traits<k_field_type>::t_definition *get_field_definition(s_tag_field const *field)
{
    assert_tag_debug_untracked_jul_11_2011(23, field);
    assert_tag_debug_untracked_jul_11_2011(24, field->type==k_field_type);
    return static_cast<typename s_tag_field_type_traits<k_field_type>::t_definition *>(const_cast<void *>(field->definition));
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __TAG_GROUP_SERIES_H__
