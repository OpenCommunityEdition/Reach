/* ---------- headers */

#include "blamlib\spring_acceleration.h"

#include <math.h>
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"

/* ---------- prototypes */

extern void * tag_get(unsigned long group_tag, long tag_index);
extern void * tag_block_get_element_with_size(s_tag_block const * block, long index, long element_size);
extern long game_tick_rate(void);
extern float game_tick_length(void);

/* ---------- public code */

void spring_acceleration_state_update(
    s_spring_acceleration_state * state,
    long definition_index,
    vector3d const * position,
    bool reset)
{
    s_spring_acceleration_definition * definition = static_cast<s_spring_acceleration_definition *>(tag_get('sadt', definition_index));

    if (reset)
    {
        state->previous_position = *position;
    }

    vector3d acceleration;
    subtract_vectors3d(position, &state->previous_position, &acceleration);
    scale_vector3d(&acceleration, static_cast<float>(game_tick_rate()), &acceleration);
    state->previous_position = *position;

    for (long axis = 0; axis < 3; ++axis)
    {
        if (definition->axis_indices[axis] != NONE)
        {
            s_spring_acceleration_linear_definition * linear = static_cast<s_spring_acceleration_linear_definition *>(
                tag_block_get_element_with_size(&definition->linear_accelerations, definition->axis_indices[axis], sizeof(s_spring_acceleration_linear_definition)));

            if (!realcmp(linear->velocity_domain, 0.0f))
            {
                real max_displacement = fabs(linear->acceleration_range);
                real displacement_fraction = fabs(state->displacement.n[axis] * linear->inverse_acceleration_range);
                displacement_fraction = CEILING(displacement_fraction, 1.0f);
                real spring_acceleration = static_cast<real>(-SIGN(state->displacement.n[axis]))
                    * linear->spring_acceleration.get_const()->evaluate_scalar(displacement_fraction, 0.0f);

                acceleration.n[axis] *= -linear->world_acceleration_scale;
                acceleration.n[axis] += spring_acceleration;
                state->velocity.n[axis] += acceleration.n[axis] * game_tick_length();

                real normalized_velocity = state->velocity.n[axis] / linear->velocity_domain;
                normalized_velocity = PIN(fabs(normalized_velocity), 0.0f, 1.0f);
                real damping = linear->spring_damping.get_const()->evaluate_scalar(normalized_velocity, 0.0f);
                state->velocity.n[axis] *= PIN(1.0f - damping, 0.0f, 1.0f);
                state->velocity.n[axis] = PIN(state->velocity.n[axis], -linear->velocity_domain, linear->velocity_domain);

                state->displacement.n[axis] += state->velocity.n[axis] * game_tick_length();
                state->displacement.n[axis] = PIN(state->displacement.n[axis], -max_displacement, max_displacement);
                state->output.n[axis] = state->displacement.n[axis] * linear->inverse_acceleration_range;
            }
        }
    }
}
