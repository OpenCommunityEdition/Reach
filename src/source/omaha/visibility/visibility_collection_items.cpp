/* ---------- headers */

#include "omaha\visibility\visibility_collection_items.h"
#include "omaha\render\render_transparents.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\visibility\\visibility_collection_items.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_visible_items c_visible_items::m_items;
static c_visibility_items_globals_keeper g_visibility_items_globals_keeper;

/* ---------- public code */

c_visibility_items_globals_keeper::c_visibility_items_globals_keeper(void) :
    m_initialized(false)
{
}

c_visibility_items_globals_keeper::~c_visibility_items_globals_keeper(void)
{
}

c_visible_items * c_visibility_items_globals_keeper::get_items(void)
{
    return &m_items;
}

void c_visibility_items_globals_keeper::initialize(void)
{
#line 24
    assert_tag_debug_untracked_jul_11_2011(24, !m_initialized);
    m_initialized = true;
    memset(&m_items, 0, sizeof(m_items));
}

s_visible_items & c_visible_items::get_global_items(void)
{
    g_visibility_items_globals_keeper.get_items();
    return m_items;
}

void c_visible_items::initialize(void)
{
    g_visibility_items_globals_keeper.initialize();
}

void c_visible_items::clear_all(void)
{
    m_items.root_objects.clear();
    m_items.objects.clear();
    m_items.instance_list.clear();
    m_items.instances.clear();
    m_items.clusters.clear();
    m_items.lights.clear();
    m_items.skies.clear();
    m_items.imposters.clear();
    m_items.imposter_groups.clear();
    m_items.first_person_objects.clear();
    m_items.rendered_objects.clear();
    c_transparency_renderer::reset();
}

void c_visible_items::push_marker(void)
{
    m_items.clusters.m_marker.push();
    m_items.instance_list.m_marker.push();
    m_items.instances.m_marker.push();
    m_items.lights.m_marker.push();
    m_items.objects.m_marker.push();
    m_items.root_objects.m_marker.push();
    m_items.skies.m_marker.push();
    m_items.imposters.m_marker.push();
    m_items.imposter_groups.m_marker.push();
    m_items.first_person_objects.m_marker.push();
    m_items.rendered_objects.m_marker.push();
    c_transparency_renderer::push_marker();
}

void c_visible_items::pop_marker(void)
{
    m_items.clusters.m_marker.pop();
    m_items.instance_list.m_marker.pop();
    m_items.instances.m_marker.pop();
    m_items.lights.m_marker.pop();
    m_items.objects.m_marker.pop();
    m_items.root_objects.m_marker.pop();
    m_items.skies.m_marker.pop();
    m_items.imposters.m_marker.pop();
    m_items.imposter_groups.m_marker.pop();
    m_items.first_person_objects.m_marker.pop();
    m_items.rendered_objects.m_marker.pop();
    c_transparency_renderer::pop_marker();
}

s_visible_items::s_visible_items(void) :
    instance_list(),
    instances(),
    clusters(),
    imposter_groups(),
    imposters()
{
}

s_visible_object_hierarchy::s_visible_object_hierarchy(void)
{
}

s_visible_object_render_visibility::s_visible_object_render_visibility(void)
{
}

s_render_object_info::s_render_object_info(void) :
    object_values(),
    lod_alphas()
{
}

s_visibility_object_values::s_visibility_object_values(void)
{
}

s_lod_alphas::s_lod_alphas(void)
{
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
