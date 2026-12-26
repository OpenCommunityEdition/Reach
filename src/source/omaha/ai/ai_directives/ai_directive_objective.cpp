/* ---------- headers */

#include "omaha\ai\ai_directives\ai_directive_objective.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\fire_teams.h"
#include "omaha\objects\objects.h"

/* ---------- constants */

#define k_ai_directive_objective_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_objective.cpp"

/* ---------- globals */

s_ai_directive_program g_ai_directive_objective =
{
    _ai_directive_objective,
    ai_directive_objective_evaluate,
    ai_directive_objective_activate,
    ai_directive_objective_deactivate,
    NULL,
    ai_directive_objective_handle_object_deletion,
    NULL,
    NULL,
};

/* ---------- public code */

void ai_directive_objective_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_objective_file, 11);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_objective * data = ai_directive_get_data<ai_directive_objective>(directive);

    data->object_index = directive_data->target_object_index;
}

void ai_directive_objective_activate(long ai_directive_index)
{
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_objective_file, 21);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_objective * objective_data = ai_directive_get_data<ai_directive_objective>(directive);

    if (objective_data->object_index)
    {
        object_datum * object = static_cast<object_datum *>(object_get(objective_data->object_index));
        object->object.ai_flags.set(_object_ai_flag_reserved_bit, true);
    }
}

void ai_directive_objective_deactivate(long ai_directive_index, e_ai_directive_types new_directive_type)
{
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_objective_file, 37);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_objective * objective_data = ai_directive_get_data<ai_directive_objective>(directive);

    if (objective_data->object_index)
    {
        object_datum * object = static_cast<object_datum *>(object_get(objective_data->object_index));
        object->object.ai_flags.set(_object_ai_flag_reserved_bit, false);
    }
}

void ai_directive_objective_handle_object_deletion(long ai_directive_index, long object_index)
{
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_objective_file, 53);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_objective * objective_data = ai_directive_get_data<ai_directive_objective>(directive);

    if (objective_data->object_index == object_index)
    {
        object_datum * object = static_cast<object_datum *>(object_get(object_index));
        object->object.ai_flags.set(_object_ai_flag_reserved_bit, false);
        objective_data->object_index = NONE;
    }
}
