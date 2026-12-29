#pragma once
#ifndef __STORY_COMPONENTS_H__
#define __STORY_COMPONENTS_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

enum
{
    k_cui_story_data_id = 0x00100152,
    k_cui_story_pipe_id = 0x00100153,
};

/* ---------- definitions */

struct _terminal_definition;
struct terminal_definition;
struct s_terminal_page_definition;
class c_cui_story_pipe;
class c_cui_string_id;
struct s_tag_reference;

class c_cui_story_parameters
{
public:
    c_cui_story_parameters(void);
    c_cui_story_parameters(long terminal_definition_index) :
        m_terminal_definition_index(terminal_definition_index)
    {
    }

    terminal_definition const * get_terminal_definition(void) const;

private:
    long m_terminal_definition_index;
};

class c_story_pipe_component :
    public c_screen_pipe_component
{
public:
    c_story_pipe_component(void);
    c_story_pipe_component(c_story_pipe_component const & other);

    c_cui_story_pipe * get_pipe(void) const;

protected:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

class c_story_pipe_client_component :
    public c_screen_pipe_client_component
{
public:
    c_story_pipe_client_component(c_story_pipe_client_component const & other);

    c_cui_story_pipe * get_pipe(void) const;

protected:
    c_story_pipe_client_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

class c_story_data_component :
    public c_story_pipe_client_component
{
public:
    c_story_data_component(void);
    c_story_data_component(c_story_data_component const & other);

    bool get_story_name(c_cui_string_id * out_story_name) const;
    bool get_bitmap_reference(s_tag_reference * out_bitmap_reference) const;
    bool get_strings_reference(s_tag_reference * out_strings_reference) const;
    long get_page_count(void) const;
    bool get_page_count(long * out_page_count) const;
    bool get_page_bitmap_sequence_index(long page_index, short * out_page_bitmap_sequence_index) const;
    bool get_page_bitmap_sprite_index(long page_index, short * out_page_bitmap_sprite_index) const;
    bool get_page_text_id(long page_index, c_cui_string_id * out_page_text_id) const;

private:
    _terminal_definition const * get_terminal_definition(void) const;
    s_terminal_page_definition const * get_terminal_page_definition(long page_index) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STORY_COMPONENTS_H__

