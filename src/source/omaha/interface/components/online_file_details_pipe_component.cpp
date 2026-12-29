#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\online_file_details_pipe_component.cpp"

/* ---------- headers */

#include "omaha\interface\components\online_file_details_pipe_component.h"

#include "omaha\interface\components\file_manager_listing_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\online\files\online_file_metadata.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_online_file_details_pipe_type_name = 0x001000D9,
    k_online_file_details_pipe_reader_type_name = 0x001000DA,
    k_online_file_details_pipe_writer_type_name = 0x001000DB,
    k_online_file_details_pipe_category = 9,

    k_property_file_manager = 0x000E0215,
    k_property_item_index = 0x000E034B,
    k_property_is_my_file_share = 0x000E030E,
    k_property_tag_count = 0x000E0619,
    k_property_tag_string = 0x000E061D,
    k_property_tag_short_string = 0x000E061C,
    k_property_tag_long_string = 0x000E061A,

    k_string_appended_tag_spacer = 0x00020227,
    k_string_appended_tag_continues = 0x00020228,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_online_file_details_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_file_details_pipe_component>::get()),
    k_online_file_details_pipe_type_name,
    k_online_file_details_pipe_category,
    cui_component_create<c_online_file_details_pipe_component>,
    cui_component_clone<c_online_file_details_pipe_component>,
    cui_component_destroy,
};

template<>
s_cui_component_description const c_cui_class_component_description<c_online_file_details_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_file_details_pipe_writer_component>::get()),
    k_online_file_details_pipe_writer_type_name,
    k_online_file_details_pipe_category,
    cui_component_create<c_online_file_details_pipe_writer_component>,
    cui_component_clone<c_online_file_details_pipe_writer_component>,
    cui_component_destroy,
};

template<>
s_cui_component_description const c_cui_class_component_description<c_online_file_details_pipe_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_file_details_pipe_reader_component>::get()),
    k_online_file_details_pipe_reader_type_name,
    k_online_file_details_pipe_category,
    cui_component_create<c_online_file_details_pipe_reader_component>,
    cui_component_clone<c_online_file_details_pipe_reader_component>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_online_file_details_pipe_writer_component_properties[] =
{
    {
        { k_property_file_manager, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_online_file_details_pipe_writer_component,
            c_cui_component *,
            &c_online_file_details_pipe_writer_component::get_file_manager_component>,
        cui_set_scalar_property_by_value<
            c_online_file_details_pipe_writer_component,
            c_cui_component *,
            &c_online_file_details_pipe_writer_component::set_file_manager_component>,
    },
    {
        { k_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_online_file_details_pipe_writer_component,
            long,
            &c_online_file_details_pipe_writer_component::get_item_index>,
        cui_set_scalar_property_by_value<
            c_online_file_details_pipe_writer_component,
            long,
            &c_online_file_details_pipe_writer_component::set_item_index>,
    },
    {
        { k_property_is_my_file_share, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_online_file_details_pipe_writer_component,
            bool,
            &c_online_file_details_pipe_writer_component::is_my_file_share>,
        cui_try_set_scalar_property_by_value<
            c_online_file_details_pipe_writer_component,
            bool,
            &c_online_file_details_pipe_writer_component::set_is_my_file_share>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_online_file_details_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_file_details_pipe_writer_component>::get_instance(),
    g_online_file_details_pipe_writer_component_properties,
    NUMBEROF(g_online_file_details_pipe_writer_component_properties));

static s_cui_object_property_table_entry g_online_file_details_pipe_reader_component_properties[] =
{
    {
        { k_property_tag_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_online_file_details_pipe_reader_component,
            long,
            &c_online_file_details_pipe_reader_component::get_tag_count>,
        NULL,
    },
    {
        { k_property_tag_string, _cui_property_type_const_char_ptr, 2, NULL },
        cui_object_component_get_property_element_count<
            c_online_file_details_pipe_reader_component,
            &c_online_file_details_pipe_reader_component::get_tag_count>,
        cui_get_array_property_element_by_return_value<
            c_online_file_details_pipe_reader_component,
            char const *,
            &c_online_file_details_pipe_reader_component::get_tag_count,
            &c_online_file_details_pipe_reader_component::get_tag_string>,
        NULL,
    },
    {
        { k_property_tag_short_string, _cui_property_type_const_char_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_online_file_details_pipe_reader_component,
            char const *,
            &c_online_file_details_pipe_reader_component::get_tag_short_string>,
        NULL,
    },
    {
        { k_property_tag_long_string, _cui_property_type_const_char_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_online_file_details_pipe_reader_component,
            char const *,
            &c_online_file_details_pipe_reader_component::get_tag_long_string>,
        NULL,
    },
    {
        { k_property_is_my_file_share, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_online_file_details_pipe_reader_component,
            bool,
            &c_online_file_details_pipe_reader_component::is_my_file_share>,
        NULL,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_online_file_details_pipe_reader_component>::g_instance(
    c_cui_class_property_table<c_file_details_pipe_reader_component>::get_instance(),
    g_online_file_details_pipe_reader_component_properties,
    NUMBEROF(g_online_file_details_pipe_reader_component_properties));

/* ---------- public code */

c_online_file_tag::c_online_file_tag(s_online_file_tag const & tag) :
    s_online_file_tag(tag)
{
}

c_online_file_details_pipe::c_online_file_details_pipe(s_content_item_metadata const & metadata) :
    c_file_details_pipe(metadata),
    m_xuid(0),
    m_share_id(0),
    m_file_id(0),
    m_tags(),
    m_is_my_file_share(false)
{
}

c_online_file_details_pipe::c_online_file_details_pipe(void) :
    c_file_details_pipe(),
    m_tags()
{
}

void c_online_file_details_pipe::set_xuid(unsigned __int64 xuid)
{
    m_xuid = xuid;
}

void c_online_file_details_pipe::set_share_id(unsigned __int64 share_id)
{
    m_share_id = share_id;
}

void c_online_file_details_pipe::set_file_id(unsigned __int64 file_id)
{
    m_file_id = file_id;
}

void c_online_file_details_pipe::clear_tags(void)
{
    m_tags.clear();
}

long c_online_file_details_pipe::get_tag_count(void) const
{
    return m_tags.size();
}

s_online_file_tag const * c_online_file_details_pipe::get_tag(long index) const
{
    return &m_tags[index];
}

c_online_file_details_pipe_component::c_online_file_details_pipe_component(void) :
    c_file_details_pipe_component(
        c_cui_class_component_description<c_online_file_details_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance())
{
}

c_online_file_details_pipe * c_online_file_details_pipe_component::get_pipe(void) const
{
    return static_cast<c_online_file_details_pipe *>(c_file_details_pipe_component::get_pipe());
}

c_cui_screen_pipe * c_online_file_details_pipe_component::do_create_pipe(void)
{
    return new ("C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\online_file_details_pipe_component.cpp", 195, _ui_allocation_marker) c_online_file_details_pipe();
}

c_online_file_details_pipe_writer_component::c_online_file_details_pipe_writer_component(void) :
    c_file_details_pipe_writer_component(
        c_cui_class_component_description<c_online_file_details_pipe_writer_component>::get(),
        c_cui_class_property_table<c_online_file_details_pipe_writer_component>::get_instance()),
    m_file_manager_component(NULL),
    m_item_index(0)
{
}

c_cui_component * c_online_file_details_pipe_writer_component::get_file_manager_component(void) const
{
    c_cui_component * result = NULL;
    if (m_file_manager_component != NULL)
    {
        result = m_file_manager_component;
    }
    return result;
}

void c_online_file_details_pipe_writer_component::set_file_manager_component(c_cui_component * component)
{
    if (get_mode() == _cui_component_mode_running)
    {
        m_file_manager_component = cui_dynamic_cast<c_file_manager_listing_component *>(component);
    }
}

c_online_file_details_pipe * c_online_file_details_pipe_writer_component::get_pipe(void) const
{
    c_online_file_details_pipe_component * pipe_component = cui_dynamic_cast<c_online_file_details_pipe_component *>(get_pipe_component());
    return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
}

void c_online_file_details_pipe_writer_component::do_update(c_cui_update_context * update_context)
{
    c_file_details_pipe_writer_component::do_update(update_context);
    c_online_file_details_pipe * pipe = get_pipe();
    if (pipe != NULL && m_file_manager_component != NULL)
    {
        bool found_item = false;
        long absolute_index = m_file_manager_component->relative_index_to_absolute_index(m_item_index);
        pipe->set_file_count(m_file_manager_component->get_item_count());
        pipe->set_file_index(absolute_index);
        if (m_file_manager_component->is_valid_absolute_index(absolute_index))
        {
            s_online_file_metadata const * online_metadata = m_file_manager_component->get_item_metadata(absolute_index);
            if (online_metadata != NULL)
            {
                bool is_tag_busy = m_file_manager_component->is_item_tag_busy(absolute_index);
                unsigned __int64 xuid = 0;
                unsigned __int64 share_id = 0;
                pipe->set_file_index(absolute_index);
                {
                    s_content_item_metadata metadata;
                    online_file_metadata_to_content_item_metadata(online_metadata, &metadata);
                    pipe->set_metadata(&metadata);
                }
                pipe->set_busy(false);
                pipe->set_corrupt(false);
                file_manager_listing_get_xuid_and_share_id(m_file_manager_component, &xuid, &share_id);
                pipe->set_xuid(xuid);
                pipe->set_share_id(share_id);
                pipe->set_file_id(online_metadata->general.unique_id);
                pipe->clear_tags();
                if (!is_tag_busy)
                {
                    long tag_count = m_file_manager_component->get_item_tag_count(absolute_index);
                    for (long i = 0; i < tag_count; ++i)
                    {
                        s_online_file_tag const * tag = m_file_manager_component->get_item_tag(absolute_index, i);
                        if (tag != NULL)
                        {
                            pipe->add_tag(tag);
                        }
                    }
                }
                found_item = true;
            }
        }
        if (!found_item)
        {
            c_content_item_metadata empty_metadata;
            pipe->set_metadata(&empty_metadata);
            pipe->set_busy(false);
            pipe->set_corrupt(false);
            pipe->set_xuid(0);
            pipe->set_share_id(0);
            pipe->set_file_id(0);
            pipe->clear_tags();
        }
    }
}

c_online_file_details_pipe_reader_component::c_online_file_details_pipe_reader_component(void) :
    c_file_details_pipe_reader_component(
        c_cui_class_component_description<c_online_file_details_pipe_reader_component>::get(),
        c_cui_class_property_table<c_online_file_details_pipe_reader_component>::get_instance()),
    m_tag_short_string(),
    m_tag_long_string()
{
}

c_online_file_details_pipe * c_online_file_details_pipe_reader_component::get_pipe(void) const
{
    c_online_file_details_pipe_component * pipe_component = cui_dynamic_cast<c_online_file_details_pipe_component *>(get_pipe_component());
    return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
}

void c_online_file_details_pipe_reader_component::do_update(c_cui_update_context * update_context)
{
    c_file_details_pipe_reader_component::do_update(update_context);
    c_online_file_details_pipe * pipe = get_pipe();
    if (pipe != NULL)
    {
        long tag_count = pipe->get_tag_count();
        m_tag_short_string.clear();
        m_tag_long_string.clear();
        for (long i = 0; i < tag_count; ++i)
        {
            s_online_file_tag const * tag = pipe->get_tag(i);
            if (tag != NULL)
            {
                m_tag_short_string.append(build_append_string(tag, update_context, i, k_max_short_tag_string_count).get_string());
                m_tag_long_string.append(build_append_string(tag, update_context, i, k_max_long_tag_string_count).get_string());
            }
        }
    }
}

c_static_string<256> c_online_file_details_pipe_reader_component::build_append_string(
    s_online_file_tag const * tag,
    c_cui_update_context * update_context,
    long tag_index,
    long max_tag_count)
{
    c_static_string<256> result;
    if (tag_index < max_tag_count)
    {
        if (tag_index > 0)
        {
            c_static_wchar_string<48> spacer_string;
            if (update_context->evaluate_string(this, k_string_appended_tag_spacer, spacer_string.get_buffer(), NUMBEROF(spacer_string.get_buffer())))
            {
                result.append_print("%ls", spacer_string.get_string());
            }
        }
        result.append(tag->value);
    }
    else if (tag_index == max_tag_count)
    {
        c_static_wchar_string<48> more_tags_string;
        if (update_context->evaluate_string(this, k_string_appended_tag_continues, more_tags_string.get_buffer(), NUMBEROF(more_tags_string.get_buffer())))
        {
            result.append_print("%ls", more_tags_string.get_string());
        }
    }
    return result;
}

/* ---------- private code */
