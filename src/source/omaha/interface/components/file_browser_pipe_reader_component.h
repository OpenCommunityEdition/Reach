#ifndef __FILE_BROWSER_PIPE_READER_COMPONENT_H__
#define __FILE_BROWSER_PIPE_READER_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\files\online_file_tag.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_reader_component :
    public c_screen_pipe_client_component
{
public:
    c_file_browser_pipe_reader_component(void);
    c_file_browser_pipe_reader_component(c_file_browser_pipe_reader_component const & other);

    c_file_browser_pipe * get_pipe(void) const;
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    long get_saved_search_index(void) const;
    long get_predefined_search_index(void) const;
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_category_category(void) const;
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_lock_item_category(void) const;
    bool get_is_item_category_locked(void) const;
    wchar_t const * get_current_gamertag_string(void) const;
    wchar_t const * get_current_tag_string(void) const;
    unsigned __int64 get_share_id(void) const;
    bool get_filter_content_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> * out_filter_content_item_category) const;
    bool get_filter_map_id(long * out_filter_map_id) const;
    bool get_filter_game_engine_type(c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> * out_filter_game_engine_type) const;
    bool get_filter_megalo_category_index(char * out_filter_megalo_category_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_static_wchar_string<k_content_item_author_name_length> m_current_gamertag_string;
    c_static_wchar_string<k_online_file_tag_length> m_current_tag_string;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_file_browser_pipe * c_file_browser_pipe_reader_component::get_pipe(void) const
{
    c_file_browser_pipe_component * pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(get_pipe_component());
    return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
}


inline c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_file_browser_pipe_reader_component::get_driving_controller_index(void) const
{
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> result(k_no_controller);
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        result = pipe->get_driving_controller_index();
    }
    return result;
}

inline long c_file_browser_pipe_reader_component::get_saved_search_index(void) const
{
    long result = 0;
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        result = pipe->get_saved_search_index();
    }
    return result;
}

inline long c_file_browser_pipe_reader_component::get_predefined_search_index(void) const
{
    long result = 0;
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        result = pipe->get_predefined_search_index();
    }
    return result;
}

inline c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> c_file_browser_pipe_reader_component::get_category_category(void) const
{
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> result(k_content_item_category_none);
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        result = pipe->get_category_category();
    }
    return result;
}

inline c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> c_file_browser_pipe_reader_component::get_lock_item_category(void) const
{
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> result(k_content_item_category_none);
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        result = pipe->get_lock_item_category();
    }
    return result;
}

inline bool c_file_browser_pipe_reader_component::get_is_item_category_locked(void) const
{
    return get_lock_item_category() != k_content_item_category_none;
}

inline wchar_t const * c_file_browser_pipe_reader_component::get_current_gamertag_string(void) const
{
    return m_current_gamertag_string.get_string();
}

inline wchar_t const * c_file_browser_pipe_reader_component::get_current_tag_string(void) const
{
    return m_current_tag_string.get_string();
}

inline unsigned __int64 c_file_browser_pipe_reader_component::get_share_id(void) const
{
    unsigned __int64 result = 0;
    c_file_browser_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        result = pipe->get_share_id();
    }
    return result;
}

inline bool c_file_browser_pipe_reader_component::get_filter_content_item_category(
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> * out_filter_content_item_category) const
{
    assert_decomp(out_filter_content_item_category, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_browser_pipe_reader_component.h", 146);
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_filter_content_item_category = pipe->get_filter_content_item_category(), 1) : 0;
}

inline bool c_file_browser_pipe_reader_component::get_filter_map_id(long * out_filter_map_id) const
{
    assert_decomp(out_filter_map_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_browser_pipe_reader_component.h", 156);
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_filter_map_id = static_cast<long>(pipe->get_filter_map_id()), 1) : 0;
}

inline bool c_file_browser_pipe_reader_component::get_filter_game_engine_type(
    c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> * out_filter_game_engine_type) const
{
    assert_decomp(out_filter_game_engine_type, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_browser_pipe_reader_component.h", 166);
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_filter_game_engine_type = pipe->get_filter_game_engine_type(), 1) : 0;
}

inline bool c_file_browser_pipe_reader_component::get_filter_megalo_category_index(char * out_filter_megalo_category_index) const
{
    assert_decomp(out_filter_megalo_category_index, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_browser_pipe_reader_component.h", 176);
    c_file_browser_pipe * pipe = get_pipe();
    return pipe != NULL ? (*out_filter_megalo_category_index = pipe->get_filter_megalo_category_index(), 1) : 0;
}

#endif // __FILE_BROWSER_PIPE_READER_COMPONENT_H__


