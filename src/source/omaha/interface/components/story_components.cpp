/* ---------- headers */

#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\interface\components\story_components.h"
#include "omaha\interface\cui\cui_story.h"
#include "omaha\devices\device_terminals.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\story_components.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static s_terminal_page_definition const * get_terminal_page_definition(_terminal_definition const * terminal_definition, long page_index);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_story_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    k_cui_story_pipe_id,
    9,
    &cui_component_create<c_story_pipe_component>,
    &cui_component_clone<c_story_pipe_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_story_pipe_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_component>::get_instance(),
    0,
    0);

static s_cui_object_property_table_entry const g_story_data_properties[] =
{
    {
        { 0x000E0456, _cui_property_type_string_id, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_story_data_component, c_cui_string_id, &c_story_data_component::get_story_name>,
        0
    },
    {
        { 0x000E004C, _cui_property_type_tag_reference, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_story_data_component, s_tag_reference, &c_story_data_component::get_bitmap_reference>,
        0
    },
    {
        { 0x000E060D, _cui_property_type_tag_reference, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_story_data_component, s_tag_reference, &c_story_data_component::get_strings_reference>,
        0
    },
    {
        { 0x000E047C, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_story_data_component, long, &c_story_data_component::get_page_count>,
        0
    },
    {
        { 0x000E0599, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_story_data_component, &c_story_data_component::get_page_count>,
        cui_try_get_array_property_element_by_out_pointer<c_story_data_component, short, &c_story_data_component::get_page_count, &c_story_data_component::get_page_bitmap_sequence_index>,
        0
    },
    {
        { 0x000E05D7, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_story_data_component, &c_story_data_component::get_page_count>,
        cui_try_get_array_property_element_by_out_pointer<c_story_data_component, short, &c_story_data_component::get_page_count, &c_story_data_component::get_page_bitmap_sprite_index>,
        0
    },
    {
        { 0x000E0636, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<c_story_data_component, &c_story_data_component::get_page_count>,
        cui_try_get_array_property_element_by_out_pointer<c_story_data_component, c_cui_string_id, &c_story_data_component::get_page_count, &c_story_data_component::get_page_text_id>,
        0
    },
};

s_cui_component_description const c_cui_class_component_description<c_story_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_cui_story_data_id,
    9,
    &cui_component_create<c_story_data_component>,
    &cui_component_clone<c_story_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_story_data_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    const_cast<s_cui_object_property_table_entry *>(g_story_data_properties),
    7);

/* ---------- public code */

c_story_pipe_component::c_story_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_story_pipe_component>::get(),
        c_cui_class_property_table<c_story_pipe_component>::get_instance())
{
}

c_story_pipe_component::c_story_pipe_component(c_story_pipe_component const & other) :
    c_screen_pipe_component(other)
{
}

c_cui_screen_pipe * c_story_pipe_component::do_create_pipe(void)
{
#line 165 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\story_components.cpp"
    return new(__FILE__, 165, _ui_allocation_marker) c_cui_story_pipe();
}

c_cui_story_pipe::c_cui_story_pipe(void) :
    c_cui_screen_pipe(),
    m_parameters()
{
}

c_cui_story_parameters::c_cui_story_parameters(void) :
    m_terminal_definition_index(NONE)
{
}

c_story_data_component::c_story_data_component(void) :
    c_story_pipe_client_component(
        c_cui_class_component_description<c_story_data_component>::get(),
        c_cui_class_property_table<c_story_data_component>::get_instance())
{
}

c_story_data_component::c_story_data_component(c_story_data_component const & other) :
    c_story_pipe_client_component(other)
{
}

c_story_pipe_client_component::c_story_pipe_client_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_screen_pipe_client_component(description, property_table)
{
}

c_story_pipe_client_component::c_story_pipe_client_component(c_story_pipe_client_component const & other) :
    c_screen_pipe_client_component(other)
{
}

bool c_story_data_component::get_story_name(c_cui_string_id * out_story_name) const
{
    assert_tag_debug_untracked_jul_11_2011(180, out_story_name);
    _terminal_definition const * terminal = get_terminal_definition();
    return terminal != 0 ? (*out_story_name = terminal->m_unknown_218, 1) : 0;
}

bool c_story_data_component::get_bitmap_reference(s_tag_reference * out_bitmap_reference) const
{
    assert_tag_debug_untracked_jul_11_2011(190, out_bitmap_reference);
    _terminal_definition const * terminal = get_terminal_definition();
    return terminal != 0 ? (*out_bitmap_reference = terminal->bitmap, 1) : 0;
}

bool c_story_data_component::get_strings_reference(s_tag_reference * out_strings_reference) const
{
    assert_tag_debug_untracked_jul_11_2011(200, out_strings_reference);
    _terminal_definition const * terminal = get_terminal_definition();
    return terminal != 0 ? (*out_strings_reference = terminal->strings, 1) : 0;
}

long c_story_data_component::get_page_count(void) const
{
    _terminal_definition const * terminal = get_terminal_definition();
    return terminal != 0 ? terminal->pages.count : 0;
}

bool c_story_data_component::get_page_count(long * out_page_count) const
{
    assert_tag_debug_untracked_jul_11_2011(217, out_page_count);
    _terminal_definition const * terminal = get_terminal_definition();
    return terminal != 0 ? (*out_page_count = terminal->pages.count, 1) : 0;
}

bool c_story_data_component::get_page_bitmap_sequence_index(long page_index, short * out_page_bitmap_sequence_index) const
{
    assert_tag_debug_untracked_jul_11_2011(230, out_page_bitmap_sequence_index);
    s_terminal_page_definition const * page = get_terminal_page_definition(page_index);
    return page != 0 ? (*out_page_bitmap_sequence_index = page->bitmap_sequence_index, 1) : 0;
}

bool c_story_data_component::get_page_bitmap_sprite_index(long page_index, short * out_page_bitmap_sprite_index) const
{
    assert_tag_debug_untracked_jul_11_2011(243, out_page_bitmap_sprite_index);
    s_terminal_page_definition const * page = get_terminal_page_definition(page_index);
    return page != 0 ? (*out_page_bitmap_sprite_index = page->bitmap_sprite_index, 1) : 0;
}

bool c_story_data_component::get_page_text_id(long page_index, c_cui_string_id * out_page_text_id) const
{
    assert_tag_debug_untracked_jul_11_2011(256, out_page_text_id);
    s_terminal_page_definition const * page = get_terminal_page_definition(page_index);
    return page != 0 ? (*out_page_text_id = page->text, 1) : 0;
}

_terminal_definition const * c_story_data_component::get_terminal_definition(void) const
{
    c_cui_story_pipe const * pipe = get_pipe();
    terminal_definition const * definition = pipe != 0 ? pipe->get_terminal_definition() : 0;
    return definition != 0 ? &definition->terminal : 0;
}

terminal_definition const * c_cui_story_pipe::get_terminal_definition(void) const
{
    return m_parameters.get_terminal_definition();
}

terminal_definition const * c_cui_story_parameters::get_terminal_definition(void) const
{
    return m_terminal_definition_index != NONE ? static_cast<terminal_definition const *>(tag_get(TERMINAL_DEFINITION_TAG, m_terminal_definition_index)) : 0;
}

c_cui_story_pipe * c_story_pipe_client_component::get_pipe(void) const
{
    c_story_pipe_component const * pipe_component = cui_dynamic_cast<c_story_pipe_component const *>(get_pipe_component());
    return pipe_component != 0 ? pipe_component->get_pipe() : 0;
}

c_cui_story_pipe * c_story_pipe_component::get_pipe(void) const
{
    return static_cast<c_cui_story_pipe *>(c_screen_pipe_component::get_pipe());
}

s_terminal_page_definition const * c_story_data_component::get_terminal_page_definition(long page_index) const
{
    return ::get_terminal_page_definition(get_terminal_definition(), page_index);
}

/* ---------- private code */

static s_terminal_page_definition const * get_terminal_page_definition(_terminal_definition const * terminal_definition, long page_index)
{
    return (page_index >= 0 && page_index < terminal_definition->pages.count) ? static_cast<s_terminal_page_definition const *>(tag_block_get_element_with_size(&terminal_definition->pages, page_index, sizeof(s_terminal_page_definition))) : 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
