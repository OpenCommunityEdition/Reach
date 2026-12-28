#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_collision_filter.cpp"

/* ---------- headers */

#include "omaha\physics\havok_collision_filter.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\math\integer_math.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok_collision_filter_definitions.h"
#include "omaha\physics\havok_component.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_environment_surface_shape_user_data = 123456789,
    k_environment_mopp_bv_tree_shape_user_data = 0xCABCABB0,
    k_collidable_type_entity = 2,
    k_havok_filter_group_mask = 0x1F,
    k_non_everything_group_mask = FLAG_RANGE(1, k_havok_group_count - 1),
    k_maximum_signed_long = 0x7FFFFFFF,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpGroupFilter * havok_initialize_collision_filter(void)
{
    s_game_globals * game_globals = scenario_get_game_globals();
    vassert_tag_debug_untracked_jul_11_2011(486, game_globals != NULL, "game_globals!=NULL");
    vassert_tag_debug_untracked_jul_11_2011(
        487,
        game_globals->havok_collision_filter.index != NONE,
        "game_globals->havok_collision_filter_reference.index!=NONE");
    s_havok_collision_filter_definition * collision_filter_def = static_cast<s_havok_collision_filter_definition *>(
        tag_get(HAVOK_COLLISION_FILTER_DEFINITION_TAG, game_globals->havok_collision_filter.index));
    hkpGroupFilter * filter = reinterpret_cast<hkpGroupFilter *>(collision_filter_def->group_filter);
    return filter;
}

void havok_collision_filter_build(s_havok_collision_filter_definition * definition)
{
    unsigned long valid_groups_mask = k_non_everything_group_mask;
    c_group_filter * filter = new (&definition->group_filter) c_group_filter();
    filter->disableCollisionsUsingBitfield(valid_groups_mask, valid_groups_mask);

    for (long group_index = 1; group_index < k_havok_group_count; group_index++)
    {
        s_havok_collision_filter_group * group = static_cast<s_havok_collision_filter_group *>(
            tag_block_get_element_with_size(&definition->groups, group_index, sizeof(s_havok_collision_filter_group)));
        filter->enableCollisionsUsingBitfield(FLAG(group_index), group->flags & valid_groups_mask);
    }
}

c_group_filter::c_group_filter(void)
    : hkpGroupFilter()
{
    update_referenced_object_definition_reference_count_and_user_data(this);
}

int hkpGroupFilter::dummyUnused(void)
{
    return 0;
}

hkBool c_group_filter::isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const
{
    bool is_collision_enabled = false;
    if (is_mopp_vs_mopp_collision(a, b) ||
        is_phantom_shape_versus_phantom_collision(&a, &b, &is_collision_enabled) ||
        collidable_b_evalulate_primitive_collision_group(
            reinterpret_cast<hkpCdBody const &>(a),
            reinterpret_cast<hkpCdBody const &>(b),
            a.getShape(),
            b.getShape(),
            &is_collision_enabled))
    {
    }
    else
    {
        is_collision_enabled = hkpGroupFilter::isCollisionEnabled(a, b);
    }
    return is_collision_enabled;
}

hkBool c_group_filter::isCollisionEnabled(
    hkpCollisionInput const & input,
    hkpCdBody const & collectionBodyA,
    hkpCdBody const & collectionBodyB,
    hkpShapeContainer const & containerShapeA,
    hkpShapeContainer const & containerShapeB,
    hkpShapeKey keyA,
    hkpShapeKey keyB) const
{
    hkpCollidable const * collidable_a = collectionBodyA.getRootCollidable();
    hkpCollidable const * collidable_b = collectionBodyB.getRootCollidable();
    hkpShapeContainer::ShapeBuffer child_shape_buffer_a;
    hkpShapeContainer::ShapeBuffer child_shape_buffer_b;
    hkpShape const * shape_a = containerShapeA.getChildShape(keyA, child_shape_buffer_a);
    hkpShape const * shape_b = containerShapeB.getChildShape(keyB, child_shape_buffer_b);
    bool is_collision_enabled = false;

    if (is_phantom_shape_versus_phantom_collision(collidable_a, collidable_b, &is_collision_enabled) ||
        colllision_early_out_asymetrical(collidable_a, collidable_b, collectionBodyA, collectionBodyB, containerShapeB, keyB) ||
        colllision_early_out_asymetrical(collidable_b, collidable_a, collectionBodyB, collectionBodyA, containerShapeA, keyA) ||
        collidable_b_evalulate_primitive_collision_group(collectionBodyA, collectionBodyB, shape_a, shape_b, &is_collision_enabled))
    {
    }
    else
    {
        is_collision_enabled = hkpGroupFilter::isCollisionEnabled(
            input, collectionBodyA, collectionBodyB, containerShapeA, containerShapeB, keyA, keyB);
    }
    return is_collision_enabled;
}

hkBool c_group_filter::isCollisionEnabled(
    hkpCollisionInput const & input,
    hkpCdBody const & bodyA,
    hkpCdBody const & bodyB,
    hkpShapeContainer const & containerB,
    hkpShapeKey keyB) const
{
    hkpCollidable const * collidable_a = bodyA.getRootCollidable();
    hkpCollidable const * collidable_b = bodyB.getRootCollidable();
    bool is_collision_enabled = false;

    vassert_tag_debug_untracked_jul_11_2011(98, collidable_a != NULL, "collidable_a!=NULL");
    vassert_tag_debug_untracked_jul_11_2011(99, collidable_b != NULL, "collidable_b!=NULL");

    if (is_phantom_shape_versus_phantom_collision(collidable_a, collidable_b, &is_collision_enabled) ||
        colllision_early_out_asymetrical(collidable_a, collidable_b, bodyA, bodyB, containerB, keyB) ||
        collidable_b_evalulate_primitive_collision_group(bodyA, bodyB, containerB, keyB, &is_collision_enabled))
    {
    }
    else
    {
        is_collision_enabled = hkpGroupFilter::isCollisionEnabled(
            collidable_a->getCollisionFilterInfo(),
            collidable_b->getCollisionFilterInfo());
    }
    return is_collision_enabled;
}

hkBool c_group_filter::isCollisionEnabled(
    hkpShapeRayCastInput const & aInput,
    hkpShape const & bShape,
    hkpShapeContainer const & bContainer,
    hkpShapeKey bKey) const
{
    bool is_collision_enabled = false;
    if (is_dead_sink_surface(static_cast<e_havok_group>(aInput.m_filterInfo & k_havok_filter_group_mask), bShape, bKey))
    {
        is_collision_enabled = false;
    }
    else if (bShape.getType() == HK_SHAPE_COLLISION_SURFACE_COLLECTION &&
        static_cast<c_collision_surface_shape const &>(bShape).is_dead())
    {
        is_collision_enabled = false;
    }
    else
    {
        is_collision_enabled = hkpGroupFilter::isCollisionEnabled(aInput, bShape, bContainer, bKey);
    }
    return is_collision_enabled;
}

hkBool c_group_filter::isCollisionEnabled(hkpWorldRayCastInput const & aInput, hkpCollidable const & collidableB) const
{
    return hkpGroupFilter::isCollisionEnabled(aInput, collidableB);
}

bool c_group_filter::colllision_early_out_asymetrical(
    hkpCollidable const * collidable_a,
    hkpCollidable const * collidable_b,
    hkpCdBody const & body_a,
    hkpCdBody const & body_b,
    hkpShapeContainer const & container_b,
    unsigned int shape_key_b) const
{
    return is_dead_environment_shape_key(
               static_cast<e_havok_group>(collidable_a->getCollisionFilterInfo() & k_havok_filter_group_mask),
               *body_b.getShape(),
               shape_key_b) ||
           is_phantom_shape_versus_environment_collision(body_a, body_b, container_b, shape_key_b) ||
           is_disabled_shape_vs_phantom_collision(collidable_a, collidable_b, body_a, body_b, container_b, shape_key_b) ||
           is_mopp_vs_mopp_collision(body_a, body_b, container_b, shape_key_b);
}

bool c_group_filter::is_mopp_vs_mopp_collision(
    hkpCdBody const & body_a,
    hkpCdBody const & body_b,
    hkpShapeContainer const & container_b,
    unsigned int shape_key_b) const
{
    bool is_mopp_vs_mopp = false;
    if (body_a.getShape()->getType() == HK_SHAPE_MOPP_CODE)
    {
        hkpCollidable const * collidable_a = body_a.getRootCollidable();
        hkpRigidBody * rigid_body_a = hkGetRigidBody(collidable_a);
        if (rigid_body_a != NULL && havok_entity_get_havok_component_index(rigid_body_a) == NONE)
        {
            hkpShapeContainer::ShapeBuffer buffer_b;
            hkpShape const * shape_b = container_b.getChildShape(shape_key_b, buffer_b);
            is_mopp_vs_mopp = (shape_b != NULL && shape_b->getType() == HK_SHAPE_MOPP_CODE);
        }
    }
    return is_mopp_vs_mopp;
}

bool c_group_filter::is_mopp_vs_mopp_collision(hkpCollidable const & collidable_a, hkpCollidable const & collidable_b) const
{
    bool is_mopp_vs_mopp =
        collidable_a.getShape() != NULL &&
        collidable_a.getShape()->getType() == HK_SHAPE_MOPP_CODE &&
        collidable_b.getShape() != NULL &&
        collidable_b.getShape()->getType() == HK_SHAPE_MOPP_CODE;
    return is_mopp_vs_mopp;
}

bool c_group_filter::is_dead_sink_surface(e_havok_group group, hkpShape const & shape, unsigned int shape_key)
{
    bool is_dead_sink = false;
    if (shape.getType() == HK_SHAPE_COLLISION_SURFACE_COLLECTION &&
        static_cast<c_collision_surface_shape const &>(shape).is_structure_bsp_surface())
    {
        long index;
        long sub_index;
        long identifier;
        values_from_shape_key(&index, &sub_index, &identifier, shape_key);
        if (identifier == c_environment_surface_shape::_identifier_key_instanced_geometry &&
            sub_index != _soft_surface_sink_class_none &&
            havok_group_soft_surface_sink_class_get(group) != sub_index)
        {
            is_dead_sink = true;
        }
    }
    return is_dead_sink;
}

bool c_group_filter::is_dead_environment_shape_key(e_havok_group group, hkpShape const & shape, unsigned int shape_key)
{
    bool is_dead_key = false;
    unsigned long user_data = shape.getUserData();
    c_environment_surface_shape const * environment_surface_shape = NULL;

    switch (user_data)
    {
    case k_environment_surface_shape_user_data:
        environment_surface_shape = static_cast<c_environment_surface_shape const *>(&shape);
        break;
    case k_environment_mopp_bv_tree_shape_user_data:
        {
            c_environment_mopp_bv_tree_shape const * mopp_shape =
                static_cast<c_environment_mopp_bv_tree_shape const *>(&shape);
            environment_surface_shape = mopp_shape->get_environment_surface_shape();
        }
        break;
    }

    if (environment_surface_shape != NULL)
    {
        long identifier;
        long index;
        long sub_index;
        values_from_shape_key(&index, &sub_index, &identifier, shape_key);
        if (identifier == c_environment_surface_shape::_identifier_key_instanced_geometry &&
            sub_index != _soft_surface_sink_class_none &&
            havok_group_soft_surface_sink_class_get(group) != sub_index)
        {
            is_dead_key = true;
        }
        else
        {
            is_dead_key = !environment_surface_shape->is_key_alive(shape_key);
        }
    }
    return is_dead_key;
}

bool c_group_filter::collidable_b_evalulate_primitive_collision_group(
    hkpCdBody const & body_a,
    hkpCdBody const & body_b,
    hkpShapeContainer const & container_b,
    unsigned int shape_key_b,
    bool * is_collision_enabled) const
{
    hkpShapeContainer::ShapeBuffer buffer_b;
    hkpShape const * shape_b = (shape_key_b != HK_INVALID_SHAPE_KEY)
        ? container_b.getChildShape(shape_key_b, buffer_b)
        : body_b.getShape();
    return collidable_b_evalulate_primitive_collision_group(body_a, body_b, body_a.getShape(), shape_b, is_collision_enabled);
}

bool c_group_filter::collidable_b_evalulate_primitive_collision_group(
    hkpCdBody const & body_a,
    hkpCdBody const & body_b,
    hkpShape const * shape_a,
    hkpShape const * shape_b,
    bool * is_collision_enabled) const
{
    s_physics_model_primitive const * primitive_a = physics_model_primitive_get(shape_a);
    s_physics_model_primitive const * primitive_b = physics_model_primitive_get(shape_b);
    e_havok_group filter_group_a = static_cast<e_havok_group>(NONE);
    e_havok_group filter_group_b = static_cast<e_havok_group>(NONE);
    bool result = false;

    if (primitive_a != NULL)
    {
        filter_group_a = (primitive_a->havok_group != NONE)
            ? static_cast<e_havok_group>(primitive_a->havok_group)
            : havok_entity_get_default_group_safe(hkGetRigidBody(body_a.getRootCollidable()));
    }

    if (primitive_b != NULL)
    {
        filter_group_b = (primitive_b->havok_group != NONE)
            ? static_cast<e_havok_group>(primitive_b->havok_group)
            : havok_entity_get_default_group_safe(hkGetRigidBody(body_b.getRootCollidable()));
    }

    if (filter_group_a != static_cast<e_havok_group>(NONE) || filter_group_b != static_cast<e_havok_group>(NONE))
    {
        unsigned int filter_info_a = body_a.getRootCollidable()->getCollisionFilterInfo();
        unsigned int filter_info_b = body_b.getRootCollidable()->getCollisionFilterInfo();

        if (filter_group_a != static_cast<e_havok_group>(NONE))
        {
            int system_group_a = hkpGroupFilter::getSystemGroupFromFilterInfo(filter_info_a);
            filter_info_a = hkpGroupFilter::calcFilterInfo(filter_group_a, system_group_a, 0, 0);
        }

        if (filter_group_b != static_cast<e_havok_group>(NONE))
        {
            int system_group_b = hkpGroupFilter::getSystemGroupFromFilterInfo(filter_info_b);
            filter_info_b = hkpGroupFilter::calcFilterInfo(filter_group_b, system_group_b, 0, 0);
        }

        *is_collision_enabled = hkpGroupFilter::isCollisionEnabled(filter_info_b, filter_info_a);
        result = true;
    }

    return result;
}

int hkpGroupFilter::getSystemGroupFromFilterInfo(unsigned int filterInfo)
{
    return static_cast<int>(filterInfo >> 16);
}

bool c_group_filter::is_phantom_shape_versus_environment_collision(
    hkpCdBody const & body_a,
    hkpCdBody const & body_b,
    hkpShapeContainer const & container_b,
    unsigned int shape_key_b)
{
    hkpCollidable const * collidable_a = body_a.getRootCollidable();
    hkpCollidable const * collidable_b = body_b.getRootCollidable();
    bool result = false;

    if (is_havok_environment_rigid_body(hkGetRigidBody(collidable_b)) &&
        body_a.getShape()->getType() == HK_SHAPE_BV)
    {
        result = true;
    }
    else if (is_havok_environment_rigid_body(hkGetRigidBody(collidable_a)))
    {
        hkpShapeContainer::ShapeBuffer buffer_b;
        hkpShape const * shape_b = container_b.getChildShape(shape_key_b, buffer_b);
        result = (shape_b != NULL && shape_b->getType() == HK_SHAPE_BV);
    }

    return result;
}

bool c_group_filter::is_phantom_shape_versus_phantom_collision(
    hkpCollidable const * collidable_a,
    hkpCollidable const * collidable_b,
    bool * is_collision_enabled) const
{
    if (collidable_b->getType() == k_collidable_type_entity ||
        collidable_a->getType() == k_collidable_type_entity)
    {
        return is_phantom_shape_a_versus_phantom_b_collision(collidable_a, collidable_b, is_collision_enabled) ||
               is_phantom_shape_a_versus_phantom_b_collision(collidable_b, collidable_a, is_collision_enabled);
    }
    else
    {
        return false;
    }
}

bool c_group_filter::is_phantom_shape_a_versus_phantom_b_collision(
    hkpCollidable const * collidable_a,
    hkpCollidable const * collidable_b,
    bool * is_collision_enabled)
{
    bool handled = false;

    vassert_tag_debug_untracked_jul_11_2011(342, is_collision_enabled != NULL, "is_collision_enabled!=NULL");
    vassert_tag_debug_untracked_jul_11_2011(343, collidable_a != NULL, "collidable_a!=NULL");
    vassert_tag_debug_untracked_jul_11_2011(344, collidable_b != NULL, "collidable_b!=NULL");
    vassert_tag_debug_untracked_jul_11_2011(345, collidable_a != collidable_b, "collidable_a!=collidable_b");

    if (collidable_b->getType() == k_collidable_type_entity)
    {
        long phantom_component_index = havok_entity_get_havok_component_index(hkGetWorldObject(collidable_b));
        if (phantom_component_index != NONE)
        {
            e_object_type object_type = object_get_type(get_havok_component(phantom_component_index)->get_object_index());
            if (!TEST_BIT(_object_type_mask_physically_simulated, object_type))
            {
                long other_component_index = havok_entity_get_havok_component_index(hkGetWorldObject(collidable_a));
                if (other_component_index != NONE)
                {
                    c_havok_component * other_component = get_havok_component(other_component_index);
                    *is_collision_enabled = other_component->has_phantom_shape_in_at_least_one_rigid_body();
                    handled = true;
                }
            }
        }
    }

    return handled;
}

bool c_group_filter::is_disabled_shape_vs_phantom_collision(
    hkpCollidable const * collidable_a,
    hkpCollidable const * collidable_b,
    hkpCdBody const & body_a,
    hkpCdBody const & body_b,
    hkpShapeContainer const & container_b,
    unsigned int shape_key_b)
{
    hkpRigidBody * rigid_body_b = hkGetRigidBody(collidable_b);
    bool is_disabled = false;

    if (rigid_body_b != NULL && !is_havok_environment_rigid_body(rigid_body_b))
    {
        hkpShapeContainer::ShapeBuffer buffer_b;
        hkpShape const * shape_b = container_b.getChildShape(shape_key_b, buffer_b);
        if (shape_b->getType() == HK_SHAPE_BV)
        {
            long phantom_component_index = havok_entity_get_havok_component_index(rigid_body_b);
            if (phantom_component_index != NONE)
            {
                hkpRigidBody * rigid_body_a = hkGetRigidBody(collidable_a);
                if (rigid_body_a->getMotionType() == hkpMotion::MOTION_FIXED ||
                    rigid_body_a->getMotionType() == hkpMotion::MOTION_KEYFRAMED)
                {
                    is_disabled = true;
                }
                else
                {
                    long entity_component_index = havok_entity_get_havok_component_index(rigid_body_a);
                    long entity_rigid_body_index = havok_entity_get_havok_component_rigid_body_index(rigid_body_a);
                    if (entity_component_index != NONE && entity_component_index != phantom_component_index)
                    {
                        long phantom_material_index = static_cast<c_phantom_shape const *>(
                            static_cast<hkpBvShape const *>(shape_b)->getChildShape())->get_phantom_material_index();
                        if (!entity_belongs_in_phantom(
                                phantom_component_index,
                                entity_component_index,
                                entity_rigid_body_index,
                                phantom_material_index))
                        {
                            is_disabled = true;
                        }
                    }
                }
            }
        }
    }

    return is_disabled;
}

e_havok_group havok_entity_get_default_group_safe(hkpRigidBody const * rigid_body)
{
    return (rigid_body != NULL)
        ? havok_entity_get_default_group(rigid_body)
        : static_cast<e_havok_group>(NONE);
}

void havok_collision_filter_fixup(s_havok_collision_filter_definition * definition)
{
    new (&definition->group_filter) c_group_filter(hkFinishLoadedObjectFlag());
}

c_group_filter::c_group_filter(hkFinishLoadedObjectFlag flag)
    : hkpGroupFilter(flag)
{
    update_referenced_object_definition_reference_count_and_user_data(this);
}

hkpGroupFilter::hkpGroupFilter(hkFinishLoadedObjectFlag flag)
    : hkpCollisionFilter(flag)
{
    if (flag.m_finishing)
    {
        m_type = HK_FILTER_GROUP;
    }
}

e_havok_group havok_group_from_havok_group_mask_build(unsigned long havok_group_mask)
{
    e_havok_group havok_group;
    long bit_count = count_bits(havok_group_mask);
    vassert_tag_debug_untracked_jul_11_2011(
        536,
        count_bits(havok_group_mask) != 0,
        "COUNT_BITS(havok_group_mask)!=0");

    if (bit_count == 1)
    {
        havok_group = static_cast<e_havok_group>(lowest_bit_set(havok_group_mask));
    }
    else
    {
        s_game_globals * game_globals = scenario_get_game_globals();
        havok_group = static_cast<e_havok_group>(0);

        if (game_globals != NULL && game_globals->havok_collision_filter.index != NONE)
        {
            s_havok_collision_filter_definition * collision_filter_definition = static_cast<s_havok_collision_filter_definition *>(
                tag_get(HAVOK_COLLISION_FILTER_DEFINITION_TAG, game_globals->havok_collision_filter.index));
            long best_bit_count = k_maximum_signed_long;
            unsigned long combined_mask = 0;

            for (long group_index = 0; group_index < collision_filter_definition->groups.count; group_index++)
            {
                if (TEST_BIT(havok_group_mask, group_index))
                {
                    s_havok_collision_filter_group * group = static_cast<s_havok_collision_filter_group *>(
                        tag_block_get_element_with_size(&collision_filter_definition->groups, group_index, sizeof(s_havok_collision_filter_group)));
                    combined_mask |= group->flags;
                }
            }

            for (long candidate_index = 0; candidate_index < collision_filter_definition->groups.count; candidate_index++)
            {
                s_havok_collision_filter_group * group = static_cast<s_havok_collision_filter_group *>(
                    tag_block_get_element_with_size(&collision_filter_definition->groups, candidate_index, sizeof(s_havok_collision_filter_group)));
                long candidate_bit_count = count_bits(group->flags);
                if ((group->flags & combined_mask) == combined_mask && candidate_bit_count < best_bit_count)
                {
                    best_bit_count = candidate_bit_count;
                    havok_group = static_cast<e_havok_group>(candidate_index);
                }
            }
        }
    }

    assert_tag_debug_untracked_jul_11_2011(581, VALID_INDEX(havok_group, k_havok_group_count));
    return havok_group;
}

void hkpCollisionFilter::operator delete(void * pointer)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(pointer);
    hkMemoryRouter::getInstance().heap().blockFree(pointer, object->m_memSizeAndFlags);
}

void * hkpCollisionFilter::operator new(unsigned int size, void * address)
{
    return address;
}

hkpCollisionFilter::hkpCollisionFilter(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag)
{
}

hkpCollidableCollidableFilter::hkpCollidableCollidableFilter(void)
{
}

hkpCollidableCollidableFilter::~hkpCollidableCollidableFilter(void)
{
}

hkpShapeCollectionFilter::hkpShapeCollectionFilter(void)
{
}

hkpShapeCollectionFilter::~hkpShapeCollectionFilter(void)
{
}

hkpRayShapeCollectionFilter::hkpRayShapeCollectionFilter(void)
{
}

hkpRayShapeCollectionFilter::~hkpRayShapeCollectionFilter(void)
{
}

hkpRayCollidableFilter::hkpRayCollidableFilter(void)
{
}

hkpRayCollidableFilter::~hkpRayCollidableFilter(void)
{
}

template<typename t_enum, typename t_storage>
hkEnum<t_enum, t_storage>::hkEnum(void)
{
}

template<typename t_enum, typename t_storage>
void hkEnum<t_enum, t_storage>::operator=(t_enum e)
{
    m_storage = static_cast<t_storage>(e);
}
