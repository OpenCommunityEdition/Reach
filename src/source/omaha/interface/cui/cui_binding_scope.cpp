/* ---------- headers */

#include "omaha\interface\cui\cui_binding_scope.h"
#include "omaha\interface\cui\cui_binding_context.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\cui\cui_component.h"
#include <string.h>

/* ---------- public code */

c_cui_binding_scope::c_cui_binding_scope(void) :
    m_replicator(NULL),
    m_root(NULL),
    m_binding_context(NULL),
    m_component_index(NONE)
{
}

c_cui_binding_scope::c_cui_binding_scope(c_cui_binding_scope const & other) :
    m_replicator(other.m_replicator),
    m_root(NULL),
    m_binding_context(NULL),
    m_component_index(other.m_component_index)
{
}

c_cui_binding_scope::~c_cui_binding_scope(void)
{
    if (m_binding_context)
    {
        ui_track_delete(m_binding_context);
    }
}

void c_cui_binding_scope::begin_update(void)
{
    if (m_binding_context)
    {
        m_binding_context->clear_updated_components();
        if (m_component_index != NONE)
        {
            m_binding_context->set_component_updated(m_component_index, true);
        }
    }
}

void c_cui_binding_context::clear_updated_components(void)
{
    memset(m_updated_components, 0, ((m_components.size() + 31) >> 5) * sizeof(unsigned long));
}

void c_cui_binding_scope::end_update(c_cui_update_context * update_context)
{
    if (m_binding_context)
    {
        m_binding_context->update(update_context, NULL);
    }
}

long cui_binding_scope_compare(c_cui_binding_scope const * left, c_cui_binding_scope const * right)
{
    assert_decomp(left, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_binding_scope.cpp", 67);
    assert_decomp(right, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_binding_scope.cpp", 68);

    long result = left->get_replicator() - right->get_replicator();
    if (!result)
    {
        result = left->get_root() - right->get_root();
    }
    return result;
}

bool cui_binding_scope_compare_sort(c_cui_binding_scope const * left, c_cui_binding_scope const * right)
{
    return cui_binding_scope_compare(left, right) > 0;
}
