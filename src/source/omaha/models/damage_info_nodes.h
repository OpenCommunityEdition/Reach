#pragma once
#ifndef __DAMAGE_INFO_NODES_H__
#define __DAMAGE_INFO_NODES_H__

#include "omaha\animations\animation_graph.h"
#include "omaha\cseries\cseries.h"
#include "omaha\models\models.h"
#include "omaha\models\render_model_definitions.h"
#include <string.h>

enum e_damage_part
{
    _damage_part_gut,
    _damage_part_chest,
    _damage_part_head,
    _damage_part_left_shoulder,
    _damage_part_left_arm,
    _damage_part_left_leg,
    _damage_part_left_foot,
    _damage_part_right_shoulder,
    _damage_part_right_arm,
    _damage_part_right_leg,
    _damage_part_right_foot,
    k_damage_part_count
};

struct s_damage_node
{
    short runtime_damage_part;
    unsigned char reserved[14];
};

extern short get_damage_part_for_node_usage_flag(e_animation_node_usage usage);

inline void build_damage_root_node_map(
    s_model_definition const * model,
    short damage_parts[MAXIMUM_NODES_PER_MODEL])
{
    memset(damage_parts, -1, sizeof(short) * MAXIMUM_NODES_PER_MODEL);
    if (model->animation.index != NONE)
    {
        c_model_animation_graph const * animation_graph = c_model_animation_graph::get(model->animation.index);
        for (short usage_index = _animation_node_usage_damage_root_gut; usage_index <= _animation_node_usage_damage_root_right_foot; ++usage_index)
        {
            e_animation_node_usage node_usage = static_cast<e_animation_node_usage>(usage_index);
            short damage_part = get_damage_part_for_node_usage_flag(node_usage);
            long node_index = animation_graph->find_node_by_usage(node_usage);
            if (node_index != NONE)
            {
                damage_parts[node_index] = damage_part;
            }
        }

        struct build_map_helper
        {
            static long fixup_damage_parts_for_chain(short index, short parts[MAXIMUM_NODES_PER_MODEL], s_model_definition const * model)
            {
                short part = NONE;
                if (index != NONE)
                {
                    part = parts[index];
                    if (part == NONE)
                    {
                        s_model_node const * node = static_cast<s_model_node const *>(
                            tag_block_get_element_with_size(&model->runtime_nodes, index, sizeof(s_model_node)));
                        part = static_cast<short>(fixup_damage_parts_for_chain(node->parent_node_index, parts, model));
                        parts[index] = part;
                    }
                }

                return part;
            }
        };

        for (short node_index = static_cast<short>(model->runtime_nodes.count - 1); node_index >= 0; --node_index)
        {
            if (damage_parts[node_index] == NONE)
            {
                build_map_helper::fixup_damage_parts_for_chain(node_index, damage_parts, model);
            }
        }
    }
}

#endif // __DAMAGE_INFO_NODES_H__
