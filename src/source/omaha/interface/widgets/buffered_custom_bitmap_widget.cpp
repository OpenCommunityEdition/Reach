#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\buffered_custom_bitmap_widget.cpp"

/* ---------- headers */

#include "omaha\interface\widgets\buffered_custom_bitmap_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_buffered_custom_bitmap_widget::c_buffered_custom_bitmap_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_custom_bitmap_widget(description, property_table, flags),
    m_cancel(),
    m_loader(),
    m_task()
{
}

c_buffered_custom_bitmap_widget::c_buffered_custom_bitmap_widget(c_buffered_custom_bitmap_widget const & other) :
    c_custom_bitmap_widget(other),
    m_cancel(),
    m_loader(),
    m_task()
{
}

c_buffered_custom_bitmap_widget::~c_buffered_custom_bitmap_widget(void)
{
    if (m_task.is_busy())
    {
        m_cancel.set(1);
        m_task.yield_until_done();
    }
}

bool c_buffered_custom_bitmap_widget::load(void const * buffer, unsigned int buffer_size, c_custom_bitmap_key const & key)
{
    assert_decomp(buffer, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\buffered_custom_bitmap_widget.cpp", 40);
    assert_decomp(buffer_size, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\buffered_custom_bitmap_widget.cpp", 41);

    bool result = false;
    if (!m_task.is_valid())
    {
        m_loader.construct(buffer, buffer_size, key);
        if (c_load_jpeg_from_buffer_async::submit(m_loader.get(), &m_cancel, &m_task))
        {
            result = true;
        }
        else
        {
            m_loader.destruct();
            generate_event(_event_error, "cui:buffered_custom_bitmap_widget: failed to submit load task");
        }
    }
    else
    {
        m_cancel.set(1);
    }
    return result;
}

void c_buffered_custom_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running && m_task.is_complete())
    {
        if (m_task.get_result() && !m_cancel.peek())
        {
            set_bitmap(m_loader.get_const()->get_bitmap());
            generate_event(_event_message, "cui:buffered_custom_bitmap_widget: load successful");
        }
        else
        {
            generate_event(_event_message, "cui:buffered_custom_bitmap_widget: load failed or canceled");
        }
        m_task.reset();
        m_loader.destruct();
    }
    c_custom_bitmap_widget::do_update(update_context);
}

/* ---------- private code */
