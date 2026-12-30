#ifndef __FILE_BROWSER_PIPE_COMPONENT_H__
#define __FILE_BROWSER_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_screen_pipe.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_catalog_data;
class c_file_browser_details_cache;
class c_file_browser_file_details_data;
class c_file_browser_recommendation_data;
class c_file_browser_new_item_data;
class c_file_browser_remote_search_data;
class c_file_browser_predefined_search_data;
struct s_online_file_search_query;
enum e_map_id;


class c_file_browser_pipe :
    public c_cui_screen_pipe
{
public:
    enum e_custom_search_defaults
    {
        _custom_search_defaults_0 = 0,
    };

    c_file_browser_catalog_data * get_catalog_data(void);
    c_file_browser_details_cache * get_details_cache(void);
    c_file_browser_recommendation_data * get_recommendation_data(void)
    {
        return reinterpret_cast<c_file_browser_recommendation_data *>(reinterpret_cast<unsigned char *>(this) + 0x2CC68);
    }
    c_file_browser_file_details_data const * get_file_details_data(void) const
    {
        return reinterpret_cast<c_file_browser_file_details_data const *>(reinterpret_cast<unsigned char const *>(this) + 0x4E248);
    }
    c_file_browser_file_details_data * get_file_details_data(void)
    {
        return reinterpret_cast<c_file_browser_file_details_data *>(reinterpret_cast<unsigned char *>(this) + 0x4E248);
    }
    c_file_browser_remote_search_data * get_remote_search_data(void);
    c_file_browser_predefined_search_data * get_predefined_search_data(void);
    c_file_browser_new_item_data * get_new_item_data(void);
    s_online_file_search_query const * get_custom_search_entry(void) const;
    void set_custom_search_entry(s_online_file_search_query const * query);
    void set_custom_search_default_values(e_custom_search_defaults defaults, s_online_file_search_query * query) const;

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index)
    {
        m_driving_controller_index = driving_controller_index;
    }

    long get_saved_search_index(void) const;
    void set_saved_search_index(long saved_search_index)
    {
        m_saved_search_index = saved_search_index;
    }

    long get_predefined_search_index(void) const;
    void set_predefined_search_index(long predefined_search_index)
    {
        m_predefined_search_index = predefined_search_index;
    }

    unsigned __int64 get_share_id(void) const;
    void set_share_id(unsigned __int64 share_id)
    {
        m_share_id = share_id;
    }

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_category_category(void) const;
    void set_category_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category);

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_lock_item_category(void) const;
    void set_lock_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category);

    e_content_item_category get_filter_content_item_category(void) const;
    void set_filter_content_item_category(e_content_item_category category);

    e_map_id get_filter_map_id(void) const;
    void set_filter_map_id(e_map_id map_id);

    e_game_engine_type get_filter_game_engine_type(void) const;
    void set_filter_game_engine_type(e_game_engine_type game_engine_type);

    char get_filter_megalo_category_index(void) const;
    void set_filter_megalo_category_index(char megalo_category_index);

private:
    unsigned char m_pipe_storage[0x81720];
    e_controller_index m_driving_controller_index;
    long m_saved_search_index;
    long m_predefined_search_index;
    unsigned __int64 m_share_id;
    e_content_item_category m_category_category;
    e_content_item_category m_lock_item_category;
    e_content_item_category m_filter_content_item_category;
    e_map_id m_filter_map_id;
    e_game_engine_type m_filter_game_engine_type;
    char m_filter_megalo_category_index;
};

class c_file_browser_pipe_component :
    public c_screen_pipe_component
{
public:
    c_file_browser_pipe * get_pipe(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline s_online_file_search_query const * c_file_browser_pipe::get_custom_search_entry(void) const
{
    return reinterpret_cast<s_online_file_search_query const *>(m_pipe_storage + 0x816E8);
}

inline c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_file_browser_pipe::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

inline long c_file_browser_pipe::get_saved_search_index(void) const
{
    return m_saved_search_index;
}

inline long c_file_browser_pipe::get_predefined_search_index(void) const
{
    return m_predefined_search_index;
}

inline unsigned __int64 c_file_browser_pipe::get_share_id(void) const
{
    return m_share_id;
}

inline c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> c_file_browser_pipe::get_category_category(void) const
{
    return m_category_category;
}

inline c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> c_file_browser_pipe::get_lock_item_category(void) const
{
    return m_lock_item_category;
}

inline e_content_item_category c_file_browser_pipe::get_filter_content_item_category(void) const
{
    return m_filter_content_item_category;
}

inline e_map_id c_file_browser_pipe::get_filter_map_id(void) const
{
    return m_filter_map_id;
}

inline e_game_engine_type c_file_browser_pipe::get_filter_game_engine_type(void) const
{
    return m_filter_game_engine_type;
}

inline char c_file_browser_pipe::get_filter_megalo_category_index(void) const
{
    return m_filter_megalo_category_index;
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_browser_pipe_component.h"

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_file_browser_pipe_component ** out_file_browser_pipe_component)
{
    assert_tag_debug_untracked_jul_11_2011(198, property_value);
    assert_tag_debug_untracked_jul_11_2011(199, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(200, out_file_browser_pipe_component);
    *out_file_browser_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_file_browser_pipe_component * value)
{
    assert_tag_debug_untracked_jul_11_2011(210, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __FILE_BROWSER_PIPE_COMPONENT_H__

