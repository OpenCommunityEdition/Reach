/* ---------- headers */

#include "omaha\render\render_tessellation.h"
#include "omaha\render\render_mesh.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_tessellation.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_static_array<s_tessellated_part_info, k_maximum_tessellated_parts> c_tessellation_renderer::m_tessellated_parts;
c_tessellation_renderer g_tessellation_renderer;
bool c_tessellation_renderer::m_is_queue_activated;
long c_tessellation_renderer::m_total_part_count;

/* ---------- public code */

void c_tessellation_renderer::reset(void)
{
    m_total_part_count = 0;
    m_is_queue_activated = false;
}

void c_tessellation_renderer::unlock(void)
{
    m_is_queue_activated = true;
}

void c_tessellation_renderer::lock(void)
{
    m_is_queue_activated = false;
}

bool c_tessellation_renderer::is_unlocked(void)
{
    return m_is_queue_activated;
}

bool c_tessellation_renderer::add_element(
    void (*render_callback)(void const *, long, short, short *, long, long),
    void const * geometry_data,
    long mesh_index,
    short material_index,
    short part_index,
    long render_flags)
{
    bool added = false;

    if (!m_is_queue_activated)
    {
        goto done;
    }

    if (m_total_part_count < k_maximum_tessellated_parts)
    {
        s_tessellated_part_info & part = m_tessellated_parts[m_total_part_count];
        part.render_flags = render_flags;
        part.render_callback = render_callback;
        part.geometry_data = geometry_data;
        part.mesh_index = mesh_index;
        part.material_index = material_index;
        part.part_index = part_index;
        m_total_part_count++;
        added = true;
    }

done:
    return added;
}

void c_tessellation_renderer::render(long pass)
{
    if (!render_tessellated_mesh_enabled)
    {
        return;
    }

    if (m_total_part_count == 0)
    {
        return;
    }

    assert_tag_debug_untracked_jul_11_2011(94, m_total_part_count > 0);

    short connected_parts[MAXIMUM_MATERIALS_PER_MODEL];
    long connected_part_count = 0;
    t_tessellation_render_callback render_handler = 0;
    void const * render_data = 0;
    long group_index = -1;
    short material = -1;
    long render_flags = -1;

    for (long index = 0; index < m_total_part_count; index++)
    {
        s_tessellated_part_info & part = m_tessellated_parts[index];

        if (part.render_callback == render_handler &&
            part.geometry_data == render_data &&
            part.mesh_index == group_index &&
            part.material_index == material &&
            part.render_flags == render_flags)
        {
            assert_tag_debug_untracked_jul_11_2011(123, connected_part_count<MAXIMUM_MATERIALS_PER_MODEL);
            connected_parts[connected_part_count] = part.part_index;
            connected_part_count++;
        }
        else
        {
            if (connected_part_count > 0 && render_handler != 0)
            {
                render_handler(
                    render_data,
                    group_index,
                    material,
                    connected_parts,
                    connected_part_count,
                    render_flags);
                connected_part_count = 0;
            }

            assert_tag_debug_untracked_jul_11_2011(142, 0 == connected_part_count);
            render_handler = part.render_callback;
            render_data = part.geometry_data;
            group_index = part.mesh_index;
            material = part.material_index;
            render_flags = part.render_flags;
            connected_parts[connected_part_count] = part.part_index;
            connected_part_count++;
        }
    }

    if (connected_part_count > 0 && render_handler != 0)
    {
        render_handler(
            render_data,
            group_index,
            material,
            connected_parts,
            connected_part_count,
            render_flags);
        connected_part_count = 0;
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
