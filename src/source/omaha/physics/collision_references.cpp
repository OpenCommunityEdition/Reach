#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collision_references.cpp"

/* ---------- headers */

#include "omaha\physics\collision_references.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_bsp.h"
#include "omaha\physics\collision_bsp_definitions.h"

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

enum
{
    k_collision_surface_plane_negated_flag = 0x80,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private code */

template<typename t_bsp_types>
plane3d const * surface_get_plane(typename t_bsp_types::t_bsp const * bsp, long surface_index, bool * out_plane_negated, long * out_plane_index, plane3d * out_plane)
{
    typename t_bsp_types::t_surface const * surface = t_bsp_types::collision_bsp_get_surface(bsp, surface_index);
    long plane_index = surface->plane_index;

    if (out_plane_negated)
    {
        *out_plane_negated = (surface->flags & k_collision_surface_plane_negated_flag) != 0;
    }

    if (out_plane_index)
    {
        *out_plane_index = plane_index;
    }

    if (out_plane)
    {
        bsp3d_get_plane_from_designator(bsp, surface->plane_index, (surface->flags & k_collision_surface_plane_negated_flag) != 0, out_plane);
    }

    return t_bsp_types::t_bsp3d_types::bsp3d_get_plane(bsp, plane_index);
}

/* ---------- public code */

c_collision_surface_reference::c_collision_surface_reference(void)
{
    m_surface_index = NONE;
}

c_collision_surface_reference::c_collision_surface_reference(c_collision_bsp_reference bsp_reference, long surface_index)
{
    m_bsp = bsp_reference;
    m_surface_index = surface_index;
    assert_tag_debug_untracked_jul_11_2011(31, valid());
}

plane3d const * c_collision_surface_reference::get_plane(bool * plane_negated) const
{
    assert_tag_debug_untracked_jul_11_2011(67, valid());
    return m_bsp.is_small()
        ? surface_get_plane<s_small_bsp_types>(m_bsp.get_small_bsp(), m_surface_index, plane_negated, NULL, NULL)
        : surface_get_plane<s_large_bsp_types>(m_bsp.get_large_bsp(), m_surface_index, plane_negated, NULL, NULL);
}

plane3d const * c_collision_surface_reference::get_plane(plane3d * plane) const
{
    assert_tag_debug_untracked_jul_11_2011(77, valid());
    return m_bsp.is_small()
        ? surface_get_plane<s_small_bsp_types>(m_bsp.get_small_bsp(), m_surface_index, NULL, NULL, plane)
        : surface_get_plane<s_large_bsp_types>(m_bsp.get_large_bsp(), m_surface_index, NULL, NULL, plane);
}

bool c_collision_surface_reference::is_plane_negated(void) const
{
    bool plane_negated;

    assert_tag_debug_untracked_jul_11_2011(89, valid());
    m_bsp.is_small()
        ? surface_get_plane<s_small_bsp_types>(m_bsp.get_small_bsp(), m_surface_index, &plane_negated, NULL, NULL)
        : surface_get_plane<s_large_bsp_types>(m_bsp.get_large_bsp(), m_surface_index, &plane_negated, NULL, NULL);

    return plane_negated;
}

long c_collision_surface_reference::get_plane_index(void) const
{
    long plane_index;

    assert_tag_debug_untracked_jul_11_2011(103, valid());
    m_bsp.is_small()
        ? surface_get_plane<s_small_bsp_types>(m_bsp.get_small_bsp(), m_surface_index, NULL, &plane_index, NULL)
        : surface_get_plane<s_large_bsp_types>(m_bsp.get_large_bsp(), m_surface_index, NULL, &plane_index, NULL);

    return plane_index;
}

// $todo unknown_06/unknown_0A hold the breakable surface index
long c_collision_surface_reference::get_breakable_surface_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(115, valid());
    return m_bsp.is_small()
        ? s_small_bsp_types::collision_bsp_get_surface(m_bsp.get_small_bsp(), m_surface_index)->unknown_06
        : s_large_bsp_types::collision_bsp_get_surface(m_bsp.get_large_bsp(), m_surface_index)->unknown_0A;
}

// $todo the field declared as breakable_surface_index holds the breakable surface set index
long c_collision_surface_reference::get_breakable_surface_set_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(125, valid());
    return m_bsp.is_small()
        ? static_cast<short>(s_small_bsp_types::collision_bsp_get_surface(m_bsp.get_small_bsp(), m_surface_index)->breakable_surface_index)
        : static_cast<short>(s_large_bsp_types::collision_bsp_get_surface(m_bsp.get_large_bsp(), m_surface_index)->breakable_surface_index);
}

long c_collision_surface_reference::get_material_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(135, valid());
    return m_bsp.is_small()
        ? s_small_bsp_types::collision_bsp_get_surface(m_bsp.get_small_bsp(), m_surface_index)->material_index
        : s_large_bsp_types::collision_bsp_get_surface(m_bsp.get_large_bsp(), m_surface_index)->material_index;
}

unsigned char c_collision_surface_reference::get_flags(void) const
{
    assert_tag_debug_untracked_jul_11_2011(145, valid());
    return m_bsp.is_small()
        ? s_small_bsp_types::collision_bsp_get_surface(m_bsp.get_small_bsp(), m_surface_index)->flags
        : s_large_bsp_types::collision_bsp_get_surface(m_bsp.get_large_bsp(), m_surface_index)->flags;
}

unsigned char c_collision_surface_reference::get_best_plane_calculation_vertex_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(155, valid());
    return m_bsp.is_small()
        ? s_small_bsp_types::collision_bsp_get_surface(m_bsp.get_small_bsp(), m_surface_index)->best_plane_calculation_vertex_index
        : s_large_bsp_types::collision_bsp_get_surface(m_bsp.get_large_bsp(), m_surface_index)->best_plane_calculation_vertex_index;
}

// $todo the field declared as first_leaf_index holds the first edge index (unsigned in the small bsp)
long c_collision_surface_reference::get_first_edge_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(165, valid());
    return m_bsp.is_small()
        ? static_cast<unsigned short>(s_small_bsp_types::collision_bsp_get_surface(m_bsp.get_small_bsp(), m_surface_index)->first_leaf_index)
        : s_large_bsp_types::collision_bsp_get_surface(m_bsp.get_large_bsp(), m_surface_index)->first_leaf_index;
}

long c_collision_surface_reference::get_surface_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(175, valid());
    return m_surface_index;
}

void c_collision_surface_reference::invalidate(void)
{
    m_surface_index = NONE;
    m_bsp.invalidate();
}

bool c_collision_surface_reference::valid(void) const
{
    assert_tag_debug_untracked_jul_11_2011(192, (m_surface_index!=NONE)==m_bsp.valid());
    return m_surface_index != NONE;
}

void c_collision_surface_reference::set_best_plane_calculation_vertex_index(long best_index)
{
    unsigned char * best_plane_calculation_vertex_index = const_cast<unsigned char *>(m_bsp.is_small()
        ? &s_small_bsp_types::collision_bsp_get_surface(m_bsp.get_small_bsp(), m_surface_index)->best_plane_calculation_vertex_index
        : &s_large_bsp_types::collision_bsp_get_surface(m_bsp.get_large_bsp(), m_surface_index)->best_plane_calculation_vertex_index);

    *best_plane_calculation_vertex_index = static_cast<unsigned char>(best_index);
    assert_tag_debug_untracked_jul_11_2011(207, VALID_INDEX(best_index, collision_surface_edge_count(m_bsp, m_surface_index)));
    assert_tag_debug_untracked_jul_11_2011(208, *best_plane_calculation_vertex_index==best_index);
}

c_collision_vertex_reference::c_collision_vertex_reference(void)
{
    m_vertex_index = NONE;
}

c_collision_vertex_reference::c_collision_vertex_reference(c_collision_bsp_reference bsp_reference, long vertex_index)
{
    m_bsp = bsp_reference;
    m_vertex_index = vertex_index;
    assert_tag_debug_untracked_jul_11_2011(230, valid());
}

real_point3d const * c_collision_vertex_reference::get_position(void) const
{
    assert_tag_debug_untracked_jul_11_2011(238, valid());
    return m_bsp.is_small()
        ? &s_small_bsp_types::collision_bsp_get_vertex(m_bsp.get_small_bsp(), m_vertex_index)->point
        : &s_large_bsp_types::collision_bsp_get_vertex(m_bsp.get_large_bsp(), m_vertex_index)->point;
}

long c_collision_vertex_reference::get_first_edge_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(248, valid());
    return m_bsp.is_small()
        ? s_small_bsp_types::collision_bsp_get_vertex(m_bsp.get_small_bsp(), m_vertex_index)->first_edge_index
        : s_large_bsp_types::collision_bsp_get_vertex(m_bsp.get_large_bsp(), m_vertex_index)->first_edge_index;
}

// $todo large_collision_vertex::sink is declared long, but the engine reads it as a short at the same offset
short c_collision_vertex_reference::get_sink(void) const
{
    return m_bsp.is_small()
        ? s_small_bsp_types::collision_bsp_get_vertex(m_bsp.get_small_bsp(), m_vertex_index)->sink
        : *reinterpret_cast<short const *>(&s_large_bsp_types::collision_bsp_get_vertex(m_bsp.get_large_bsp(), m_vertex_index)->sink);
}

long c_collision_vertex_reference::get_vertex_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(267, valid());
    return m_vertex_index;
}

void c_collision_vertex_reference::invalidate(void)
{
    m_bsp.invalidate();
    m_vertex_index = NONE;
}

bool c_collision_vertex_reference::valid(void) const
{
    assert_tag_debug_untracked_jul_11_2011(284, (m_vertex_index!=NONE)==m_bsp.valid());
    return m_vertex_index != NONE;
}

c_collision_edge_reference::c_collision_edge_reference(void)
{
    m_edge_index = NONE;
}

c_collision_edge_reference::c_collision_edge_reference(c_collision_bsp_reference bsp_reference, long edge_index)
{
    m_bsp = bsp_reference;
    m_edge_index = edge_index;
}

long c_collision_edge_reference::get_vertex_index(long index) const
{
    assert_tag_debug_untracked_jul_11_2011(310, valid()&&VALID_INDEX(index, 2));
    return m_bsp.is_small()
        ? s_small_bsp_types::collision_bsp_get_edge(m_bsp.get_small_bsp(), m_edge_index)->vertex_indices[index]
        : s_large_bsp_types::collision_bsp_get_edge(m_bsp.get_large_bsp(), m_edge_index)->vertex_indices[index];
}

long c_collision_edge_reference::get_edge_index(long index) const
{
    assert_tag_debug_untracked_jul_11_2011(320, valid()&&VALID_INDEX(index, 2));
    return m_bsp.is_small()
        ? s_small_bsp_types::collision_bsp_get_edge(m_bsp.get_small_bsp(), m_edge_index)->edge_indices[index]
        : s_large_bsp_types::collision_bsp_get_edge(m_bsp.get_large_bsp(), m_edge_index)->edge_indices[index];
}

long c_collision_edge_reference::get_surface_index(long index) const
{
    assert_tag_debug_untracked_jul_11_2011(330, valid()&&VALID_INDEX(index, 2));
    return m_bsp.is_small()
        ? s_small_bsp_types::collision_bsp_get_edge(m_bsp.get_small_bsp(), m_edge_index)->surface_indices[index]
        : s_large_bsp_types::collision_bsp_get_edge(m_bsp.get_large_bsp(), m_edge_index)->surface_indices[index];
}

long c_collision_edge_reference::get_edge_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(340, valid());
    return m_edge_index;
}

void c_collision_edge_reference::invalidate(void)
{
    m_edge_index = NONE;
    m_bsp.invalidate();
}

bool c_collision_edge_reference::valid(void) const
{
    assert_tag_debug_untracked_jul_11_2011(357, (m_edge_index!=NONE)==m_bsp.valid());
    return m_edge_index != NONE;
}
