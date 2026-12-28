/* ---------- headers */

#include "omaha\interface\components\content_item_file_details_pipe_component.h"

#include <string.h>

#include "omaha\interface\components\content_item_full_data_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\content_item_file_details_pipe_component.cpp"

/* ---------- constants */

unsigned long const c_content_item_file_details_pipe_writer_component::k_busy_millisecond_delay = 500;

enum
{
    k_cui_content_item_file_details_pipe_component_name = 0x0010002C,
    k_cui_content_item_file_details_pipe_writer_component_name = 0x0010002D,
    k_cui_content_item_file_details_pipe_reader_component_name = 0x0010002E,
    k_cui_component_category_pipes = 9,
};

enum
{
    k_property_content_item_data = 0x000E0126,
    k_property_item_index = 0x000E034B,
    k_property_metadata_valid = 0x000E0218,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_content_item_file_details_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_file_details_pipe_component>::get()),
    k_cui_content_item_file_details_pipe_component_name,
    k_cui_component_category_pipes,
    &cui_component_create<c_content_item_file_details_pipe_component>,
    &cui_component_clone<c_content_item_file_details_pipe_component>,
    &cui_component_destroy,
};

s_cui_component_description const c_cui_class_component_description<c_content_item_file_details_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_file_details_pipe_writer_component>::get()),
    k_cui_content_item_file_details_pipe_writer_component_name,
    k_cui_component_category_pipes,
    &cui_component_create<c_content_item_file_details_pipe_writer_component>,
    &cui_component_clone<c_content_item_file_details_pipe_writer_component>,
    &cui_component_destroy,
};

s_cui_component_description const c_cui_class_component_description<c_content_item_file_details_pipe_reader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_file_details_pipe_reader_component>::get()),
    k_cui_content_item_file_details_pipe_reader_component_name,
    k_cui_component_category_pipes,
    &cui_component_create<c_content_item_file_details_pipe_reader_component>,
    &cui_component_clone<c_content_item_file_details_pipe_reader_component>,
    &cui_component_destroy,
};

static s_cui_object_property_table_entry g_content_item_file_details_pipe_writer_component_property_entries[] =
{
    {
        { k_property_content_item_data, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_content_item_file_details_pipe_writer_component,
            c_content_item_full_data_component *,
            &c_content_item_file_details_pipe_writer_component::get_content_item_data>,
        cui_set_scalar_property_by_value<
            c_content_item_file_details_pipe_writer_component,
            c_content_item_full_data_component *,
            &c_content_item_file_details_pipe_writer_component::set_content_item_data>,
    },
    {
        { k_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_content_item_file_details_pipe_writer_component,
            long,
            &c_content_item_file_details_pipe_writer_component::get_item_index>,
        cui_set_scalar_property_by_value<
            c_content_item_file_details_pipe_writer_component,
            long,
            &c_content_item_file_details_pipe_writer_component::set_item_index>,
    },
};

static s_cui_object_property_table_entry g_content_item_file_details_pipe_reader_component_property_entries[] =
{
    {
        { k_property_metadata_valid, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_content_item_file_details_pipe_reader_component,
            bool,
            &c_content_item_file_details_pipe_reader_component::is_metadata_valid>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_content_item_file_details_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_file_details_pipe_writer_component>::get_instance(),
    g_content_item_file_details_pipe_writer_component_property_entries,
    2);

c_cui_object_property_table c_cui_class_property_table<c_content_item_file_details_pipe_reader_component>::g_instance(
    c_cui_class_property_table<c_file_details_pipe_reader_component>::get_instance(),
    g_content_item_file_details_pipe_reader_component_property_entries,
    1);

/* ---------- public code */

c_content_item_file_details_pipe_component::c_content_item_file_details_pipe_component(void) :
    c_file_details_pipe_component(
        c_cui_class_component_description<c_content_item_file_details_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance())
{
}

c_cui_screen_pipe * c_content_item_file_details_pipe_component::do_create_pipe(void)
{
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 114, _ui_allocation_marker) c_content_item_file_details_pipe();
}

c_content_item_file_details_pipe::c_content_item_file_details_pipe(void) :
    c_file_details_pipe(),
    m_platform_handle()
{
}

c_content_item_file_details_pipe_writer_component::c_content_item_file_details_pipe_writer_component(void) :
    c_file_details_pipe_writer_component(
        c_cui_class_component_description<c_content_item_file_details_pipe_writer_component>::get(),
        c_cui_class_property_table<c_content_item_file_details_pipe_writer_component>::get_instance()),
    m_content_item_data(NULL),
    m_item_index(0),
    m_waiting_for_open(false),
    m_busy_elapsed_milliseconds(0),
    m_platform_handle()
{
    memset(&m_platform_handle, 0, sizeof(m_platform_handle));
}

void c_content_item_file_details_pipe_writer_component::do_update(c_cui_update_context * update_context)
{
    c_file_details_pipe_writer_component::do_update(update_context);

    c_content_item_file_details_pipe * pipe = get_pipe();
    if (pipe != NULL && m_content_item_data != NULL)
    {
        bool item_valid = false;
        pipe->set_file_count(m_content_item_data->get_item_count());
        pipe->set_file_index(m_item_index);

        if (m_item_index >= 0 && m_item_index < m_content_item_data->get_item_count())
        {
            c_content_item_full_data_component::s_item const * item = m_content_item_data->get_item(m_item_index);
            if (item != NULL)
            {
                if (m_platform_handle == item->platform_handle && !content_item_is_open(&item->platform_handle))
                {
                    if (m_waiting_for_open && m_busy_elapsed_milliseconds < k_busy_millisecond_delay)
                    {
                        m_busy_elapsed_milliseconds += update_context->get_milliseconds();
                    }
                    else
                    {
                        m_waiting_for_open = false;
                    }
                }
                else
                {
                    m_waiting_for_open = true;
                    m_busy_elapsed_milliseconds = 0;
                    m_platform_handle = item->platform_handle;
                }

                pipe->set_metadata(&item->metadata);
                pipe->set_metadata_valid(item->metadata_valid);
                pipe->set_busy((!item->metadata_valid && !item->corrupt) || m_waiting_for_open);
                pipe->set_corrupt(item->corrupt);
                pipe->set_platform_handle(item->platform_handle);
                item_valid = true;
            }
        }

        if (!item_valid)
        {
            c_content_item_metadata empty_metadata;
            pipe->set_metadata(&empty_metadata);
            pipe->set_busy(false);
            pipe->set_corrupt(false);
            pipe->set_metadata_valid(false);
            pipe->set_platform_handle(s_content_item_platform_handle());
        }
    }
}

c_content_item_file_details_pipe_reader_component::c_content_item_file_details_pipe_reader_component(void) :
    c_file_details_pipe_reader_component(
        c_cui_class_component_description<c_content_item_file_details_pipe_reader_component>::get(),
        c_cui_class_property_table<c_content_item_file_details_pipe_reader_component>::get_instance())
{
}

c_input_event_component::c_input_event_component(c_input_event_component const & other) :
    c_event_component(other),
    m_input_event(other.m_input_event)
{
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
