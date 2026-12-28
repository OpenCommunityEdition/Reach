#pragma once
#ifndef __FILE_BROWSER_PIPE_WRITER_COMPONENT_H__
#define __FILE_BROWSER_PIPE_WRITER_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"


/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe;

class c_file_browser_pipe_writer_component :
    public c_screen_pipe_client_component
{
public:
    c_file_browser_pipe_writer_component(void);
    c_file_browser_pipe_writer_component(c_file_browser_pipe_writer_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index);

    long get_saved_search_index(void) const;
    void set_saved_search_index(long saved_search_index);

    long get_predefined_search_index(void) const;
    void set_predefined_search_index(long predefined_search_index);

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_category_category(void) const;
    void set_category_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category);

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_lock_item_category(void) const;
    void set_lock_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category);

    unsigned __int64 get_share_id(void) const;
    void set_share_id(unsigned __int64 share_id);

    bool get_filter_content_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> * out_filter_content_item_category) const;
    bool set_filter_content_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> filter_content_item_category);

    bool get_filter_map_id(long * out_filter_map_id) const;
    bool set_filter_map_id(long filter_map_id);

    bool get_filter_game_engine_type(c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> * out_filter_game_engine_type) const;
    bool set_filter_game_engine_type(c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> filter_game_engine_type);

    bool get_filter_megalo_category_index(char * out_filter_megalo_category_index) const;
    bool set_filter_megalo_category_index(char filter_megalo_category_index);

    c_file_browser_pipe * get_pipe(void) const;

private:

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> m_category_category;
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> m_lock_item_category;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline long c_file_browser_pipe_writer_component::get_saved_search_index(void) const
{
    long saved_search_index = 0;
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        saved_search_index = pipe->get_saved_search_index();
    }
    return saved_search_index;
}

inline void c_file_browser_pipe_writer_component::set_saved_search_index(long saved_search_index)
{
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        pipe->set_saved_search_index(saved_search_index);
    }
}

inline long c_file_browser_pipe_writer_component::get_predefined_search_index(void) const
{
    long predefined_search_index = 0;
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        predefined_search_index = pipe->get_predefined_search_index();
    }
    return predefined_search_index;
}

inline void c_file_browser_pipe_writer_component::set_predefined_search_index(long predefined_search_index)
{
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        pipe->set_predefined_search_index(predefined_search_index);
    }
}

inline c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> c_file_browser_pipe_writer_component::get_category_category(void) const
{
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category = m_category_category;
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        category = pipe->get_category_category();
    }
    return category;
}

inline void c_file_browser_pipe_writer_component::set_category_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category)
{
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        pipe->set_category_category(category);
    }
    m_category_category = category;
}

inline c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> c_file_browser_pipe_writer_component::get_lock_item_category(void) const
{
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category = m_lock_item_category;
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        category = pipe->get_lock_item_category();
    }
    return category;
}

inline void c_file_browser_pipe_writer_component::set_lock_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category)
{
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        pipe->set_lock_item_category(category);
    }
    m_lock_item_category = category;
}

inline unsigned __int64 c_file_browser_pipe_writer_component::get_share_id(void) const
{
    unsigned __int64 share_id = 0;
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        share_id = pipe->get_share_id();
    }
    return share_id;
}

inline void c_file_browser_pipe_writer_component::set_share_id(unsigned __int64 share_id)
{
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        pipe->set_share_id(share_id);
    }
}

inline bool c_file_browser_pipe_writer_component::get_filter_content_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> * out_filter_content_item_category) const
{
    assert_decomp(out_filter_content_item_category, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_browser_pipe_writer_component.h", 218);
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL && (*out_filter_content_item_category = pipe->get_filter_content_item_category(), true);
}

inline bool c_file_browser_pipe_writer_component::set_filter_content_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> filter_content_item_category)
{
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL && (pipe->set_filter_content_item_category(filter_content_item_category), true);
}

inline bool c_file_browser_pipe_writer_component::get_filter_map_id(long * out_filter_map_id) const
{
    assert_decomp(out_filter_map_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_browser_pipe_writer_component.h", 236);
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL && (*out_filter_map_id = pipe->get_filter_map_id(), true);
}

inline bool c_file_browser_pipe_writer_component::set_filter_map_id(long filter_map_id)
{
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL && (pipe->set_filter_map_id(static_cast<e_map_id>(filter_map_id)), true);
}

inline bool c_file_browser_pipe_writer_component::get_filter_game_engine_type(c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> * out_filter_game_engine_type) const
{
    assert_decomp(out_filter_game_engine_type, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_browser_pipe_writer_component.h", 254);
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL && (*out_filter_game_engine_type = pipe->get_filter_game_engine_type(), true);
}

inline bool c_file_browser_pipe_writer_component::set_filter_game_engine_type(c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> filter_game_engine_type)
{
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL && (pipe->set_filter_game_engine_type(filter_game_engine_type), true);
}

inline bool c_file_browser_pipe_writer_component::get_filter_megalo_category_index(char * out_filter_megalo_category_index) const
{
    assert_decomp(out_filter_megalo_category_index, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_browser_pipe_writer_component.h", 272);
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL && (*out_filter_megalo_category_index = pipe->get_filter_megalo_category_index(), true);
}

inline bool c_file_browser_pipe_writer_component::set_filter_megalo_category_index(char filter_megalo_category_index)
{
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL && (pipe->set_filter_megalo_category_index(filter_megalo_category_index), true);
}


#endif // __FILE_BROWSER_PIPE_WRITER_COMPONENT_H__

