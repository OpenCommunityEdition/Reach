#ifndef __ONLINE_FILE_DETAILS_PIPE_COMPONENT_H__
#define __ONLINE_FILE_DETAILS_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\interface\components\file_details_pipe_component.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\networking\online\files\online_file_tag.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/online_file_details_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_manager_listing_component;

class c_online_file_details_pipe :
    public c_file_details_pipe
{
public:
    c_online_file_details_pipe(void);
    c_online_file_details_pipe(s_content_item_metadata const & metadata);

    void set_xuid(unsigned __int64 xuid);
    void set_share_id(unsigned __int64 share_id);
    void set_file_id(unsigned __int64 file_id);
    unsigned __int64 get_xuid(void) const { return m_xuid; }
    unsigned __int64 get_share_id(void) const { return m_share_id; }
    unsigned __int64 get_file_id(void) const { return m_file_id; }
    void clear_tags(void);
    void add_tag(s_online_file_tag const * tag);
    long get_tag_count(void) const;
    s_online_file_tag const * get_tag(long index) const;
    bool is_my_file_share(void) const;
    void set_is_my_file_share(bool is_my_file_share);

private:
    static unsigned int const k_max_tag_count = 7;

    unsigned __int64 m_xuid;
    unsigned __int64 m_share_id;
    unsigned __int64 m_file_id;
    c_cui_static_vector<c_online_file_tag, k_max_tag_count> m_tags;
    bool m_is_my_file_share;
};

class c_online_file_details_pipe_component :
    public c_file_details_pipe_component
{
public:
    c_online_file_details_pipe_component(void);

    c_online_file_details_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

class c_online_file_details_pipe_writer_component :
    public c_file_details_pipe_writer_component
{
public:
    c_online_file_details_pipe_writer_component(void);

    c_cui_component * get_file_manager_component(void) const;
    void set_file_manager_component(c_cui_component * component);
    long get_item_index(void) const;
    void set_item_index(long item_index);
    bool is_my_file_share(bool * out_is_my_file_share) const;
    bool set_is_my_file_share(bool is_my_file_share);
    c_online_file_details_pipe * get_pipe(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_file_manager_listing_component * m_file_manager_component;
    long m_item_index;
};

class c_online_file_details_pipe_reader_component :
    public c_file_details_pipe_reader_component
{
public:
    c_online_file_details_pipe_reader_component(void);

    bool get_tag_count(long * out_tag_count) const;
    long get_tag_count(void) const;
    char const * get_tag_string(long index) const;
    char const * get_tag_short_string(void) const;
    char const * get_tag_long_string(void) const;
    bool is_my_file_share(void) const;
    c_online_file_details_pipe * get_pipe(void) const;

protected:
    static long const k_max_spacer_string_length = 1;
    static long const k_max_more_tags_string_length = 1;
    static long const k_max_short_tag_string_count = 3;
    static long const k_max_short_tag_string_length =
        k_max_short_tag_string_count * (k_online_file_tag_length + k_max_spacer_string_length) +
        k_max_more_tags_string_length;
    static long const k_max_long_tag_string_count = 7;
    static long const k_max_long_tag_string_length =
        k_max_long_tag_string_count * (k_online_file_tag_length + k_max_spacer_string_length) +
        k_max_more_tags_string_length;

    virtual void do_update(c_cui_update_context * update_context);
    c_static_string<256> build_append_string(
        s_online_file_tag const * tag,
        c_cui_update_context * update_context,
        long tag_index,
        long max_tag_count);

private:
    c_static_string<k_max_short_tag_string_length> m_tag_short_string;
    c_static_string<k_max_long_tag_string_length> m_tag_long_string;
};

/* ---------- prototypes */

void cui_property_value_set(s_cui_property_value * property_value, c_online_file_details_pipe_component * value);
bool cui_property_value_get(s_cui_property_value const * property_value, c_online_file_details_pipe_component ** out_value);

/* ---------- globals */

/* ---------- public code */

inline void c_online_file_details_pipe::add_tag(s_online_file_tag const * tag)
{
    assert_tag_debug_untracked_jul_11_2011(50, tag);
    c_online_file_tag online_tag(*tag);
    m_tags.push_back(online_tag);
}

inline long c_online_file_details_pipe_writer_component::get_item_index(void) const
{
    return m_item_index;
}

inline void c_online_file_details_pipe_writer_component::set_item_index(long item_index)
{
    m_item_index = item_index;
}

inline bool c_online_file_details_pipe_writer_component::is_my_file_share(bool * out_is_my_file_share) const
{
    assert_tag_debug_untracked_jul_11_2011(120, out_is_my_file_share);
    c_online_file_details_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_is_my_file_share = pipe->is_my_file_share(), 1) : 0;
}

inline bool c_online_file_details_pipe::is_my_file_share(void) const
{
    return m_is_my_file_share;
}

inline bool c_online_file_details_pipe_writer_component::set_is_my_file_share(bool is_my_file_share)
{
    c_online_file_details_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (pipe->set_is_my_file_share(is_my_file_share), 1) : 0;
}

inline void c_online_file_details_pipe::set_is_my_file_share(bool is_my_file_share)
{
    m_is_my_file_share = is_my_file_share;
}

inline bool c_online_file_details_pipe_reader_component::get_tag_count(long * out_tag_count) const
{
    assert_tag_debug_untracked_jul_11_2011(195, out_tag_count);
    c_online_file_details_pipe * pipe = get_pipe();
    return (pipe != NULL) ? (*out_tag_count = pipe->get_tag_count(), 1) : 0;
}

inline long c_online_file_details_pipe_reader_component::get_tag_count(void) const
{
    c_online_file_details_pipe * pipe = get_pipe();
    return pipe != NULL ? pipe->get_tag_count() : 0;
}

inline char const * c_online_file_details_pipe_reader_component::get_tag_string(long index) const
{
    c_online_file_details_pipe * pipe = get_pipe();
    return pipe != NULL ? pipe->get_tag(index)->value : NULL;
}

inline char const * c_online_file_details_pipe_reader_component::get_tag_short_string(void) const
{
    return m_tag_short_string.get_string();
}

inline char const * c_online_file_details_pipe_reader_component::get_tag_long_string(void) const
{
    return m_tag_long_string.get_string();
}

inline bool c_online_file_details_pipe_reader_component::is_my_file_share(void) const
{
    c_online_file_details_pipe * pipe = get_pipe();
    return pipe != NULL ? pipe->is_my_file_share() : false;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_online_file_details_pipe_component * online_file_details_pipe_component)
{
    assert_tag_debug_untracked_jul_11_2011(234, property_value);
    property_value->type = _cui_property_type_component_ptr;
    *reinterpret_cast<c_online_file_details_pipe_component **>(&property_value->storage) = online_file_details_pipe_component;
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_online_file_details_pipe_component ** out_online_file_details_pipe_component)
{
    assert_tag_debug_untracked_jul_11_2011(221, property_value);
    assert_tag_debug_untracked_jul_11_2011(222, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(223, out_online_file_details_pipe_component);
    *out_online_file_details_pipe_component = cui_dynamic_cast<c_online_file_details_pipe_component *>(*reinterpret_cast<c_cui_component * const *>(&property_value->storage));
    return true;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ONLINE_FILE_DETAILS_PIPE_COMPONENT_H__


