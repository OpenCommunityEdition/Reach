/* ---------- headers */

#include "omaha\interface\user_interface_objectives.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\scenario\scenario.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_objectives.cpp"

/* ---------- constants */

enum { k_maximum_number_of_objectives = k_maximum_objectives };

enum
{
    _unicode_character_ballot_box = 0x2610,
    _unicode_character_ballot_box_with_check = 0x2611,
    _unicode_character_ballot_x = 0x2717,
};

/* ---------- definitions */

/* ---------- prototypes */

static e_objective_state user_interface_primary_objectives_get_state(long objective_index);
static e_objective_state user_interface_secondary_objectives_get_state(long objective_index);
static long primary_objectives_string_id_from_index(long index);
static long secondary_objectives_string_id_from_index(long index);
static long primary_objectives_index_from_string_id(long string_id);
static long secondary_objectives_index_from_string_id(long string_id);

/* ---------- globals */

t_restricted_allocation_manager<1, NULL, NULL, &__tls_set_g_objectives_allocator> g_objectives_allocator;
__declspec(thread) s_current_objective_state * g_objectives;

/* ---------- public code */

void __tls_set_g_objectives_allocator(void * new_address)
{
    g_objectives = static_cast<s_current_objective_state *>(new_address);
}

void user_interface_objectives_initialize(void)
{
    g_objectives = static_cast<s_current_objective_state *>(
        g_objectives_allocator.reserve_memory("campaign objectives", NULL, sizeof(s_current_objective_state), 0));
#line 42
    assert_tag_debug_untracked_jul_11_2011(42, g_objectives!=NULL);
}

void user_interface_objectives_initialize_for_new_map(void)
{
    user_interface_objectives_clear();
}

void user_interface_objectives_dispose_from_old_map(void)
{
}

void user_interface_objectives_dispose(void)
{
}

void user_interface_objectives_clear(void)
{
    long objective_index;
    for (objective_index = 0; objective_index < g_objectives->primary_objective_states.get_count(); objective_index++)
    {
        g_objectives->primary_objective_states[objective_index].string_id = 0;
        g_objectives->primary_objective_states[objective_index].state = _objective_state_unavailable;
    }

    for (objective_index = 0; objective_index < g_objectives->secondary_objective_states.get_count(); objective_index++)
    {
        g_objectives->secondary_objective_states[objective_index].string_id = 0;
        g_objectives->secondary_objective_states[objective_index].state = _objective_state_unavailable;
    }
}

void user_interface_primary_objectives_show_up_to(long objective_index)
{
    if (VALID_INDEX(objective_index, g_objectives->primary_objective_states.get_count()))
    {
        for (long i = 0; i <= objective_index; i++)
        {
            if (g_objectives->primary_objective_states[i].state == _objective_state_unavailable)
            {
                g_objectives->primary_objective_states[i].state = _objective_state_complete;
            }
        }
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_primary_objectives_show_up_to(): index out of range.");
    }
}

void user_interface_primary_objectives_finish_up_to(long objective_index)
{
    if (VALID_INDEX(objective_index, g_objectives->primary_objective_states.get_count()))
    {
        for (long i = 0; i <= objective_index; i++)
        {
            g_objectives->primary_objective_states[i].state = _objective_state_failed;
        }
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_primary_objectives_finish_up_to(): index out of range.");
    }
}

void user_interface_primary_objective_show(long objective_index)
{
    if (VALID_INDEX(objective_index, g_objectives->primary_objective_states.get_count()))
    {
        g_objectives->primary_objective_states[objective_index].state = _objective_state_complete;
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_primary_objective_show(): index out of range.");
    }
}

void user_interface_primary_objective_finish(long objective_index)
{
    if (VALID_INDEX(objective_index, g_objectives->primary_objective_states.get_count()))
    {
        g_objectives->primary_objective_states[objective_index].state = _objective_state_failed;
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_primary_objective_finish(): index out of range.");
    }
}

void user_interface_primary_objective_make_unavailable(long objective_index)
{
    if (VALID_INDEX(objective_index, g_objectives->primary_objective_states.get_count()))
    {
        g_objectives->primary_objective_states[objective_index].state = _objective_state_available;
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_primary_objective_make_unavailable(): index out of range.");
    }
}

void user_interface_secondary_objective_show(long objective_index)
{
    if (VALID_INDEX(objective_index, g_objectives->secondary_objective_states.get_count()))
    {
        g_objectives->secondary_objective_states[objective_index].state = _objective_state_complete;
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_secondary_objective_show(): index out of range.");
    }
}

void user_interface_secondary_objective_finish(long objective_index)
{
    if (VALID_INDEX(objective_index, g_objectives->secondary_objective_states.get_count()))
    {
        g_objectives->secondary_objective_states[objective_index].state = _objective_state_failed;
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_secondary_objective_finish(): index out of range.");
    }
}

void user_interface_secondary_objective_make_unavailable(long objective_index)
{
    if (VALID_INDEX(objective_index, g_objectives->secondary_objective_states.get_count()))
    {
        g_objectives->secondary_objective_states[objective_index].state = _objective_state_available;
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_secondary_objective_make_unavailable(): index out of range.");
    }
}

void user_interface_primary_objective_set_string(long objective_index, long string_id)
{
    if (VALID_INDEX(objective_index, k_maximum_objectives))
    {
        g_objectives->primary_objective_states[objective_index].string_id = string_id;
    }
}

void user_interface_secondary_objective_set_string(long objective_index, long string_id)
{
    if (VALID_INDEX(objective_index, k_maximum_objectives))
    {
        g_objectives->secondary_objective_states[objective_index].string_id = string_id;
    }
}

void user_interface_primary_objective_show_string(long string_id)
{
    user_interface_primary_objective_show(primary_objectives_index_from_string_id(string_id));
}

void user_interface_primary_objective_finish_string(long string_id)
{
    user_interface_primary_objective_finish(primary_objectives_index_from_string_id(string_id));
}

void user_interface_primary_objective_make_unavailable_string(long string_id)
{
    user_interface_primary_objective_make_unavailable(primary_objectives_index_from_string_id(string_id));
}

void user_interface_secondary_objective_show_string(long string_id)
{
    user_interface_secondary_objective_show(secondary_objectives_index_from_string_id(string_id));
}

void user_interface_secondary_objective_finish_string(long string_id)
{
    user_interface_secondary_objective_finish(secondary_objectives_index_from_string_id(string_id));
}

void user_interface_secondary_objective_make_unavailable_string(long string_id)
{
    user_interface_secondary_objective_make_unavailable(secondary_objectives_index_from_string_id(string_id));
}

void user_interface_build_primary_objectives_text(c_static_wchar_string<1024> * objective_text)
{
    long string_list_index = global_scenario_get()->objectives_reference.index;

#line 297
    assert_tag_debug_untracked_jul_11_2011(297, objective_text!=NULL);
    objective_text->clear();

    if (string_list_index != NONE)
    {
        for (long objective_index = 0; objective_index < g_objectives->primary_objective_states.get_count(); objective_index++)
        {
            e_objective_state objective_state = user_interface_primary_objectives_get_state(objective_index);
            if (objective_state != _objective_state_unavailable)
            {
                c_static_wchar_string<256> objective;

                if (objective_state == _objective_state_complete)
                {
                    wchar_t const temp[3] = { _unicode_character_ballot_box, ' ', '\0' };
                    objective_text->append(temp);
                }
                else if (objective_state == _objective_state_available)
                {
                    wchar_t const temp[3] = { _unicode_character_ballot_x, ' ', '\0' };
                    objective_text->append(temp);
                }
                else
                {
                    wchar_t const temp[3] = { _unicode_character_ballot_box_with_check, ' ', '\0' };
                    objective_text->append(temp);
                }

                string_list_get_normal_string(string_list_index, primary_objectives_string_id_from_index(objective_index), &objective);
                objective_text->append(objective);
                objective_text->append(L"\r\n");
            }
        }
    }
    else
    {
        generate_event(_event_warning, "ui: failed to locate campaign objectives string list");
    }
}

void user_interface_build_secondary_objectives_text(c_static_wchar_string<1024> * objective_text)
{
    long string_list_index = global_scenario_get()->objectives_reference.index;

#line 347
    assert_tag_debug_untracked_jul_11_2011(347, objective_text!=NULL);
    objective_text->clear();

    if (string_list_index != NONE)
    {
        for (long objective_index = 0; objective_index < g_objectives->secondary_objective_states.get_count(); objective_index++)
        {
            e_objective_state objective_state = user_interface_secondary_objectives_get_state(objective_index);
            if (objective_state != _objective_state_unavailable)
            {
                c_static_wchar_string<256> objective;

                if (objective_state == _objective_state_complete)
                {
                    wchar_t const temp[3] = { _unicode_character_ballot_box, ' ', '\0' };
                    objective_text->append(temp);
                }
                else if (objective_state == _objective_state_available)
                {
                    wchar_t const temp[3] = { _unicode_character_ballot_x, ' ', '\0' };
                    objective_text->append(temp);
                }
                else
                {
                    wchar_t const temp[3] = { _unicode_character_ballot_box_with_check, ' ', '\0' };
                    objective_text->append(temp);
                }

                string_list_get_normal_string(string_list_index, secondary_objectives_string_id_from_index(objective_index), &objective);
                objective_text->append(objective);
                objective_text->append(L"\r\n");
            }
        }
    }
    else
    {
        generate_event(_event_warning, "ui: failed to locate campaign objectives string list");
    }
}

/* ---------- private code */

static e_objective_state user_interface_primary_objectives_get_state(long objective_index)
{
    e_objective_state state = _objective_state_unavailable;
    if (VALID_INDEX(objective_index, g_objectives->primary_objective_states.get_count()))
    {
        state = g_objectives->primary_objective_states[objective_index].state;
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_primary_objectives_get_state(): index out of range.");
    }
    return state;
}

static e_objective_state user_interface_secondary_objectives_get_state(long objective_index)
{
    e_objective_state state = _objective_state_unavailable;
    if (VALID_INDEX(objective_index, g_objectives->secondary_objective_states.get_count()))
    {
        state = g_objectives->secondary_objective_states[objective_index].state;
    }
    else
    {
        generate_event(_event_warning, "ui: user_interface_secondary_objectives_get_state(): index out of range.");
    }
    return state;
}

static long primary_objectives_string_id_from_index(long index)
{
#line 431
    assert_tag_debug_untracked_jul_11_2011(431, VALID_INDEX(index, k_maximum_number_of_objectives));
    return g_objectives->primary_objective_states[index].string_id;
}

static long secondary_objectives_string_id_from_index(long index)
{
#line 439
    assert_tag_debug_untracked_jul_11_2011(439, VALID_INDEX(index, k_maximum_number_of_objectives));
    return g_objectives->secondary_objective_states[index].string_id;
}

static long primary_objectives_index_from_string_id(long string_id)
{
    long result = NONE;
    for (long index = 0; index < k_maximum_objectives; index++)
    {
        if (g_objectives->primary_objective_states[index].string_id == string_id)
        {
            result = index;
        }
    }
    return result;
}

static long secondary_objectives_index_from_string_id(long string_id)
{
    long result = NONE;
    for (long index = 0; index < k_maximum_objectives; index++)
    {
        if (g_objectives->secondary_objective_states[index].string_id == string_id)
        {
            result = index;
        }
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
