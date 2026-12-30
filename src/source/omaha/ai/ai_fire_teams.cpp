/* ---------- headers */

#include "omaha\ai\ai_fire_teams.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\ai_directives\ai_directive_enter_vehicle.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\fire_teams.h"
#include "omaha\main\main.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\object_types.h"
#include "omaha\render\render_debug.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

#include <string.h>

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_fire_teams.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void __tls_set_g_ai_directive_data_allocator(void * address);
void ai_directive_clear(long ai_directive_index);
bool ai_directive_score_sort_callback(void const * item_a, void const * item_b, void const * context);
void ai_directive_debug_render(long fire_team_index);
bool ai_directive_datum_available_to_current_thread(void);

/* ---------- globals */

t_restricted_allocation_manager<k_game_state_update_region, NULL, NULL, __tls_set_g_ai_directive_data_allocator> g_ai_directive_data_allocator;
__declspec(thread) s_data_array * ai_directive_data;

/* ---------- public code */

void __tls_set_g_ai_directive_data_allocator(void * address)
{
    data_set_new_base_address(&ai_directive_data, static_cast<s_data_array *>(address));
}

void ai_fire_teams_initialize(void)
{
    ai_directive_data = data_new("ai directives", 16, 172, 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 35, &g_ai_directive_data_allocator);
    assert_tag_debug_untracked_jul_11_2011(36, ai_directive_data);
}

void ai_fire_teams_dispose(void)
{
}

void ai_fire_teams_initialize_for_new_map(void)
{
    data_make_valid(ai_directive_data);
}

void ai_fire_teams_dispose_from_old_map(void)
{
    fire_teams_reset();
    data_make_invalid(ai_directive_data);
}

long ai_directive_new(void)
{
    long ai_directive_index = datum_new(ai_directive_data);
    if (ai_directive_index != NONE)
    {
        ai_directive_clear(ai_directive_index);
    }
    return ai_directive_index;
}

void ai_directive_delete(long ai_directive_index)
{
    assert_tag_debug_untracked_jul_11_2011(75, ai_directive_index!=NONE);
    datum_delete(ai_directive_data, ai_directive_index);
}

void ai_directive_setup(long ai_directive_index, long fire_team_index, e_directive_types directive, long target_object_index)
{
    assert_tag_debug_untracked_jul_11_2011(85, ai_directive_index != NONE);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    ai_directive->fire_team_index = fire_team_index;

    switch (directive)
    {
    case _directive_acquire:
        assert_tag_debug_untracked_jul_11_2011(94, target_object_index!=NONE);
        if (TEST_BIT(FLAG(object_get_type(target_object_index)), _object_type_vehicle))
        {
            ai_directive->directive_type = _ai_directive_enter_vehicle;
        }
        else if (TEST_BIT(FLAG(object_get_type(target_object_index)), _object_type_weapon) ||
                 TEST_BIT(FLAG(object_get_type(target_object_index)), _object_type_control))
        {
            ai_directive->directive_type = _ai_directive_interact;
        }
        break;
    case _directive_target:
        ai_directive->directive_type = _ai_directive_target;
        break;
    case _directive_hold:
        ai_directive->directive_type = _ai_directive_hold_position;
        break;
    case _directive_objective:
        ai_directive->directive_type = _ai_directive_objective;
        break;
    }
}

bool ai_directive_data_match(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    assert_tag_debug_untracked_jul_11_2011(122, ai_directive_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(123, directive_data);
    return ai_directive_program_directive_match(ai_directive_index, directive_data);
}

bool ai_directive_is_finished(long ai_directive_index)
{
    assert_tag_debug_untracked_jul_11_2011(132, ai_directive_index!=NONE);
    return ai_directive_program_directive_finished(ai_directive_index);
}

void ai_directive_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    assert_tag_debug_untracked_jul_11_2011(143, ai_directive_index!=NONE);
    if (ai_directive_index != NONE)
    {
        ai_directive_program_evaluate(ai_directive_index, directive_data);
    }
}

void ai_directive_activate(long ai_directive_index)
{
    assert_tag_debug_untracked_jul_11_2011(153, ai_directive_index!=NONE);
    if (ai_directive_index != NONE)
    {
        ai_directive_program_activate(ai_directive_index);
    }
}

void ai_directive_deactivate(long ai_directive_index, long new_directive_index)
{
    assert_tag_debug_untracked_jul_11_2011(165, ai_directive_index!=NONE);
    if (ai_directive_index != NONE)
    {
        ai_directive_program_deactivate(ai_directive_index, new_directive_index);
    }
}

void ai_directive_handle_deleted_actor(long ai_directive_index, long actor_index)
{
    ai_directive_program_handle_actor_deletion(ai_directive_index, actor_index);
}

void ai_directive_handle_deleted_object(long ai_directive_index, long object_index)
{
    ai_directive_program_handle_object_deletion(ai_directive_index, object_index);
}

void ai_directive_clear(long ai_directive_index)
{
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    ai_directive->directive_type = _ai_directive_none;
    ai_directive_score empty_score;
    ai_directive->scores.set_all(empty_score);
    ai_directive->selected_score_index = NONE;
    memset(ai_directive->pad_8C, 0, 32);
}

ai_directive_score::ai_directive_score(void) :
    actor_index(NONE),
    score(k_real_min)
{
}

bool ai_directive_has_been_scored(long ai_directive_index)
{
    bool scored = false;
    assert_tag_debug_untracked_jul_11_2011(212, ai_directive_index!=NONE);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    if (ai_directive->scores[0].actor_index != NONE)
    {
        scored = true;
    }
    return scored;
}

void ai_directive_scoring_begin(long ai_directive_index)
{
    assert_tag_debug_untracked_jul_11_2011(226, ai_directive_index!=NONE);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    ai_directive_score empty_score;
    ai_directive->scores.set_all(empty_score);
    ai_directive->selected_score_index = NONE;
}

void ai_directive_scoring_end(long ai_directive_index)
{
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    if (ai_directive_has_been_scored(ai_directive_index))
    {
        ai_directive_datum * scored_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
        scored_directive->scores.sort(ai_directive_score_sort_callback, NULL);
    }
    ai_directive->selected_score_index = NONE;
}

bool ai_directive_score_sort_callback(void const * item_a, void const * item_b, void const * context)
{
    ai_directive_score const * score_a = static_cast<ai_directive_score const *>(item_a);
    ai_directive_score const * score_b = static_cast<ai_directive_score const *>(item_b);
    if (score_a->score > score_b->score)
    {
        return false;
    }
    else if (score_a->score < score_b->score)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void ai_directive_score_actor(long ai_directive_index, long actor_index, float score)
{
    assert_tag_debug_untracked_jul_11_2011(276, ai_directive_index!=NONE);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    assert_tag_debug_untracked_jul_11_2011(281, actor_get_fireteam_index(actor_index)==ai_directive->fire_team_index);

    ai_directive_score score_entry;
    score_entry.actor_index = actor_index;
    score_entry.score = score;

    long index = 0;
    while (ai_directive->scores[index].actor_index != NONE && index < 16)
    {
        index++;
    }
    if (index < 16)
    {
        ai_directive->scores[index] = score_entry;
    }
}

long ai_directive_get_next_scored_actor(long ai_directive_index)
{
    long actor_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(309, ai_directive_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(310, ai_directive_has_been_scored(ai_directive_index));

    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    long next_index = (ai_directive->selected_score_index == NONE) ? 0 : (ai_directive->selected_score_index + 1);
    if (next_index >= 0 && next_index < 16 &&
        ai_directive->scores[next_index].score > 0.0f &&
        ai_directive->scores[next_index].actor_index != NONE)
    {
        ai_directive->selected_score_index = next_index;
        actor_index = ai_directive->scores[next_index].actor_index;
    }
    else if (ai_directive->scores[0].score > 0.0f)
    {
        ai_directive->selected_score_index = 0;
        actor_index = ai_directive->scores[0].actor_index;
    }
    else
    {
        ai_directive->selected_score_index = NONE;
        actor_index = NONE;
    }

    return actor_index;
}

void ai_fire_team_debug_render(long fire_team_index)
{
    main_set_single_thread_request_flag(static_cast<e_single_threaded_request_flags>(3), true);
    if (fire_team_datum_available_to_current_thread())
    {
        fire_team_datum * fire_team = DATUM_GET(fire_team_data, fire_team_datum, fire_team_index);
        if (fire_team->directive.ai_directive_index != NONE)
        {
            ai_directive_debug_render(fire_team_index);
        }
    }
}

void ai_directive_debug_render(long fire_team_index)
{
    fire_team_datum * fire_team = DATUM_GET(fire_team_data, fire_team_datum, fire_team_index);
    assert_tag_debug_untracked_jul_11_2011(366, fire_team->directive.ai_directive_index!=NONE);
    if (ai_directive_datum_available_to_current_thread())
    {
        ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, fire_team->directive.ai_directive_index);
        switch (ai_directive->directive_type)
        {
        case _ai_directive_enter_vehicle:
            {
                ai_directive_vehicle * vehicle_directive = ai_directive_get_data<ai_directive_vehicle>(ai_directive);
                if (vehicle_directive->seat_index != NONE)
                {
                    real_point3d seat_position;
                    vehicle_get_seat_position(vehicle_directive->unit_index, vehicle_directive->seat_index, &seat_position);
                    if (vehicle_directive->actor_index == NONE)
                    {
                        render_debug_sphere(true, &seat_position, 0.2f, global_real_argb_red);
                        render_debug_string_at_point(&seat_position, "NO ACTOR", global_real_argb_red);
                    }
                    else
                    {
                        actor_datum * actor = DATUM_GET(actor_data, actor_datum, vehicle_directive->actor_index);
                        render_debug_sphere(true, &seat_position, 0.2f, global_real_argb_yellow);
                        render_debug_string_at_point(&seat_position, "SEAT ENTRY", global_real_argb_yellow);
                        real_point3d head_position;
                        unit_get_head_position(actor->unit_index, &head_position);
                        render_debug_line(true, &seat_position, &head_position, global_real_argb_yellow);
                    }
                }
            }
            break;
        }
    }
}

bool ai_directive_datum_available_to_current_thread(void)
{
    return ai_directive_data != NULL;
}

/* ---------- private code */
