#pragma once
#ifndef __TAG_GROUP_EDITING_H__
#define __TAG_GROUP_EDITING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern struct s_tag_block * tag_block_index_resolve_slow(long tag_index, struct s_tag_field const * field, void const * element, void const * address);

extern char const * tag_field_name_find_end(char const * name);

/* ---------- globals */

/* ---------- public code */


/* ---------- additive declarations for tag_group_editing.cpp */

#include "omaha\tag_files\tag_group_series.h"

struct s_tag_block;
struct s_tag_block_definition;
struct s_tag_field;
struct s_tag_reference;
struct s_tag_reference_definition;
struct s_tag_struct_definition;
struct s_block_index_custom_search_definition;
union argb_color;
class c_tag_aggregate_wrapper;
class c_tag_field_scanner;
template<typename t_type> class c_basic_buffer;
template<typename t_type> class c_wrapped_array;

enum
{
    k_field_int64_integer = 7,
    k_field_rectangle_2d = 17,
    k_field_argb_color = 19,
    k_field_real_argb_color = 32,
    k_field_real_hsv_color = 33,
    k_field_real_ahsv_color = 34,
    k_field_short_integer_bounds = 35,
    k_field_real_fraction_bounds = 38,
    k_field_long_block_flags = 41,
    k_field_byte_block_flags = 43,
    k_field_custom_char_block_index = 45,

    k_tag_field_type_integer = 0,
    k_tag_field_type_color = 3,
    k_tag_field_type_real = 6,
    k_tag_field_type_string = 8,
};

typedef bool (*t_tag_block_index_custom_resolve_proc)(
    long tag_index,
    s_tag_field const *field,
    void const *block_index_reference,
    void const *parent_element_address,
    __int64 locator_offset,
    struct s_tag_block_resolve_custom_result *out_result);

typedef bool (*t_tag_block_index_custom_matches_definition_proc)(
    s_tag_field const *field,
    s_tag_block_definition const *block_definition);

struct s_tag_block_index_custom_search_callbacks
{
    char const *name;
    t_tag_block_index_custom_resolve_proc resolve_block_proc;
    t_tag_block_index_custom_matches_definition_proc matches_definition_proc;
};

struct s_tag_block_index_adjust_context
{
    long const *old_to_new_map;
    long map_count;
};

class c_tag_block_resolver
{
public:
    c_tag_block_resolver(s_tag_block_definition const *block_definition, __int64 locator_offset);
    bool find_block(c_tag_aggregate_wrapper const &aggregate);
    __int64 get_block_offset(void) const;
    s_tag_block *get_block(void) const;

private:
    bool find_block_recursive(
        c_tag_aggregate_wrapper const &root_aggregate,
        c_tag_aggregate_wrapper const &current_aggregate,
        __int64 offset_to_this_element,
        __int64 field_locator_offset);
    bool find_block_in_element(
        c_tag_aggregate_wrapper const &root_aggregate,
        c_tag_aggregate_wrapper const &current_aggregate,
        __int64 offset_to_this_element);

    s_tag_block_definition const *m_block_definition;
    __int64 m_original_offset;
    __int64 m_found_offset;
    s_tag_block *m_found_block;
};

extern bool display_colors_in_banded_gamma;

extern s_tag_block *tag_block_index_resolve_top_level_block(long tag_index, s_tag_field const *field, void const *block_index_reference, void const *parent_element_address);
extern s_tag_block *tag_block_resolve_custom_index_kludge(long tag_index, s_tag_field const *field, void const *block_index_reference, void const *parent_element_address, __int64 locator_offset, __int64 *out_block_locator_offset);
extern s_tag_block *tag_block_index_resolve_with_reference(long tag_index, s_tag_field const *field, void const *block_index_reference, void const *parent_element_address, s_tag_block *owner_block);
extern s_tag_block *tag_block_index_resolve_with_locator(long tag_index, s_tag_field const *field, void const *block_index_reference, __int64 locator_offset, __int64 *out_block_locator_offset);
extern s_tag_block *tag_block_index_resolve_with_definition_and_locator(long tag_index, s_tag_block_definition const *block_definition, __int64 locator_offset, __int64 *out_block_locator_offset);
extern s_tag_block *tag_block_index_resolve_relative_to_block_element_with_definition_and_locator(s_tag_block const *root_block, long element_index, s_tag_block_definition const *block_definition, __int64 locator_offset, __int64 *out_block_locator_offset);
extern void tag_block_indexes_adjust(long tag_index, s_tag_block *block, long const *old_block_index_to_new_block_index_map, long count);
extern void tag_process_block_references(long tag_index, s_tag_block *block, void (*process_proc)(s_tag_field const *, void *, s_tag_block *, long, void *), void *context);
extern bool tag_block_remap_elements(s_tag_block *in_block, long const *old_block_index_to_new_block_index_map, long count);
extern long tag_insert_block_element(long tag_index, s_tag_block *block, long element_index);
extern void tag_remove_block_indices(long tag_index, s_tag_block *block, unsigned long const *deleted_items_bit_vector);
extern void tag_remove_block_element(long tag_index, s_tag_block *block, long index);
extern void tag_remove_all_block_elements(long tag_index, s_tag_block *block);
extern void tag_process_block_references_recursive(s_tag_block *block, long tag_index, __int64 offset_to_block, s_tag_block *target_block, void (*process_proc)(s_tag_field const *, void *, s_tag_block *, long, void *), void *context, bool found_target, bool *out_found_target, bool *out_any_found);
extern void tag_field_adjust_block_index(s_tag_field const *field, void *address, s_tag_block *block, long element_index, void *context);
extern s_tag_block *tag_block_index_resolve_recursive(s_tag_block *block, s_tag_field const *field, void const *block_index_reference);
extern s_tag_block *tag_block_index_resolve_recursive_with_reference(s_tag_block *block, s_tag_field const *field, void const *block_index_reference, s_tag_block *owner_block, long depth, long *current_depth, long *best_depth, bool *found_reference);
extern bool tag_field_copy(s_tag_field const *field, void *destination, void const *source);
extern bool tag_field_initialize(s_tag_field const *field, c_basic_buffer<void> &buffer);
extern bool tag_field_matches_block_definition(s_tag_field const *field, s_tag_block_definition const *block_definition);
extern bool tag_field_custom_search_matches_block_definition(s_tag_field const *field, s_block_index_custom_search_definition const *custom_search_definition, s_tag_block_definition const *block_definition);
extern long tag_field_get_block_index(s_tag_field const *field, void const *address);
extern bool tag_field_try_to_set_block_index(s_tag_field const *field, void *address, long index);
extern void tag_field_set_block_index(s_tag_field const *field, void *address, long index);
extern long tag_field_get_enum(s_tag_field const *field, void const *address);
extern void tag_field_set_enum(s_tag_field const *field, void *address, long new_value);
extern long tag_field_max_string_size(s_tag_field const *field);
extern void tag_field_get_string(s_tag_field const *field, void const *address, char *out_string, long out_string_size);
extern void tag_field_set_string(s_tag_field const *field, void *address, char const *in_string);
extern char const *tag_field_get_string_const(s_tag_field const *field, void const *address);
extern unsigned long tag_field_get_flag_bits(s_tag_field const *field, void const *address);
extern void tag_field_set_flag_bits(s_tag_field const *field, void *address, unsigned long flags);
extern bool tag_field_get_flag(s_tag_field const *field, void const *address, long flag_index);
extern void tag_field_set_flag(s_tag_field const *field, void *address, long flag_index, bool value);
extern long tag_field_get_component_count(s_tag_field const *field);
extern long tag_field_get_integer(s_tag_field const *field, void const *address, long index);
extern void tag_field_set_integer(s_tag_field const *field, void *address, long index, long value);
extern void tag_field_set_integer_and_check_precision(s_tag_field const *field, void *address, long index, long value, bool *out_clamped);
extern float tag_field_get_real(s_tag_field const *field, void const *address, long index);
extern void tag_field_set_real(s_tag_field const *field, void *address, long index, float value);
extern void tag_field_set_real_and_check_precision(s_tag_field const *field, void *address, long index, float value, bool *out_clamped);
extern void tag_field_get_color(s_tag_field const *field, void const *address, argb_color *out_color);
extern void tag_field_set_color(s_tag_field const *field, void *address, argb_color const *in_color);
extern void tag_field_convert_color_to_native(e_tag_field field_type, void *address);
extern void tag_field_convert_color_from_native(e_tag_field field_type, void *address);
extern void tag_field_convert_color_for_display_from_native(e_tag_field field_type, void *address);
extern long tag_field_get_long(s_tag_field const *field, void const *address);
extern __int64 tag_field_get_int64(e_tag_field field_type, void const *address);
extern void tag_field_set_int64(e_tag_field field_type, void *address, __int64 value);
extern __int64 tag_field_get_int64_from_array(e_tag_field field_type, void const *address, long index);
extern void tag_field_set_int64_from_array(e_tag_field field_type, void *address, long index, __int64 value);
extern long tag_block_find_named_element(s_tag_block const *block, long name_id);
extern long tag_block_find_or_create_named_element(s_tag_block *block, long name_id);
extern void *tag_block_get_element_unchecked(s_tag_block const *block, long element_index);
extern void dump_loaded_tags(void);
extern bool tag_valid_for_tag_reference(s_tag_reference_definition const *reference_definition, unsigned long group_tag);
extern bool tag_references_match(s_tag_reference const *lhs, s_tag_reference const *rhs);
extern long find_tag_string_end(char const *string);
extern char const *find_tag_string_end_explicit(char const *string, char const *delimiters);
extern bool string_compare_exact(c_wrapped_array<char const> const &lhs, c_wrapped_array<char const> const &rhs);
extern bool strings_match_with_delimiters(char const *lhs_string, char const *lhs_delimiters, char const *rhs_string, char const *rhs_delimiters);
extern char const *get_field_name_delimiters(void);
extern bool tag_field_name_strings_match(char const *lhs, char const *rhs);
extern bool string_is_null_or_empty(char const *string);
extern long tag_block_find_element_with_name(s_tag_block const *block, char const *name);
extern long tag_field_get_maximum_element_count(s_tag_field const *field);
extern void *tag_field_get_external_element(s_tag_field const *field, void *external_aggregate, long element_index);
extern void const *tag_field_get_external_element_const(s_tag_field const *field, void const *external_aggregate, long element_index);
extern __int64 tag_field_get_locator_adjustment(s_tag_field const *field);
extern bool tag_blocks_match_slow(s_tag_block const *lhs, s_tag_block const *rhs, bool assert_on_mismatch);
extern long tag_block_find_element(s_tag_block const *block, s_tag_block const *source_block, long source_index, bool (*match_proc)(void *, void *));
extern long tag_block_find_element_in_range(s_tag_block const *block, long first_block_index, long one_past_last_block_index, s_tag_block const *source_block, long source_index, bool (*match_proc)(void *, void *));
extern bool tag_block_match_element_recursive(s_tag_struct_definition const *struct_definition, void *lhs_element, void *rhs_element);
extern long tag_get_distance_to_tag(unsigned long tag_a, unsigned long tag_b);
extern long tag_get_distance_to_tag_list(unsigned long tag_a, c_wrapped_array<unsigned long const> tag_list);
extern bool tag_fix_word_to_dword_or_long_backward_comaptibility(long *value);

#endif // __TAG_GROUP_EDITING_H__

