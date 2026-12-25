/* ---------- headers */

#include "omaha\networking\replication\replication_entity.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\integer_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\simulation\simulation_entity_database.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_entity.cpp"

/* ---------- constants */

static s_allocation_bucket_configuration const k_non_object_bucket_config = { 0, 128 };
static s_allocation_bucket_configuration const k_biped_bucket_config = { k_non_object_bucket_config.first_absolute_index + k_non_object_bucket_config.entity_count, 64 };
static s_allocation_bucket_configuration const k_vehicle_bucket_config = { k_biped_bucket_config.first_absolute_index + k_biped_bucket_config.entity_count, 64 };
static s_allocation_bucket_configuration const k_projectile_bucket_config = { k_vehicle_bucket_config.first_absolute_index + k_vehicle_bucket_config.entity_count, 128 };
static s_allocation_bucket_configuration const k_misc_object_bucket_config = { k_projectile_bucket_config.first_absolute_index + k_projectile_bucket_config.entity_count, 640 };

static s_allocation_bucket_configuration const bucket_configurations[k_replication_entity_allocation_bucket_count] =
{
    k_non_object_bucket_config,
    k_biped_bucket_config,
    k_vehicle_bucket_config,
    k_projectile_bucket_config,
    k_misc_object_bucket_config,
};

static long const k_total_size_of_all_buckets = k_misc_object_bucket_config.first_absolute_index + k_misc_object_bucket_config.entity_count;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static bool g_bucket_encoding_enabled = true;
static long g_bucket_encoding_override_stack_depth = 0;
static s_static_array<s_allocation_bucket_configuration, k_replication_entity_encoding_type_count> g_bucket_configs_by_encoding_type;

/* ---------- public code */

c_replication_entity_bucket_encoding_scope_controller::c_replication_entity_bucket_encoding_scope_controller(bool enabled)
{
    m_previous_bucket_encoding_enabled = g_bucket_encoding_enabled;
    g_bucket_encoding_enabled = enabled;
    assert_tag_debug_untracked_jul_11_2011(84, g_bucket_encoding_override_stack_depth>=0);
    g_bucket_encoding_override_stack_depth++;
}

c_replication_entity_bucket_encoding_scope_controller::~c_replication_entity_bucket_encoding_scope_controller(void)
{
    g_bucket_encoding_enabled = m_previous_bucket_encoding_enabled;
    g_bucket_encoding_override_stack_depth--;
    assert_tag_debug_untracked_jul_11_2011(94, g_bucket_encoding_override_stack_depth>=0);
}

void replication_entity_get_allocation_range_for_type(
    e_simulation_entity_type entity_type,
    long * first_absolute_index,
    long * entity_count,
    long * out_bucket_index)
{
    long bucket_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(111, k_total_size_of_all_buckets<=k_replication_entity_table_length);

    *first_absolute_index = 0;
    *entity_count = 0;
    *out_bucket_index = 0;

    switch (entity_type)
    {
    case _simulation_entity_type_sandbox_engine:
    case _simulation_entity_type_custom_engine:
    case _simulation_entity_type_game_engine_player:
    case _simulation_entity_type_game_engine_megalo_team:
    case _simulation_entity_type_game_statborg:
    case _simulation_entity_type_breakable_surface_group:
    case _simulation_entity_type_map_variant:
    case _simulation_entity_type_debug_globals:
        assert_tag_debug_untracked_jul_11_2011(128, !simulation_entity_type_is_object(entity_type));
        bucket_index = _replication_entity_allocation_bucket_non_object;
        break;
    case _simulation_entity_type_biped:
        bucket_index = _replication_entity_allocation_bucket_biped;
        break;
    case _simulation_entity_type_vehicle:
        bucket_index = _replication_entity_allocation_bucket_vehicle;
        break;
    case _simulation_entity_type_projectile:
        bucket_index = _replication_entity_allocation_bucket_projectile;
        break;
    case _simulation_entity_type_item:
    case _simulation_entity_type_generic:
    case _simulation_entity_type_generic_garbage:
    case _simulation_entity_type_weapon:
    case _simulation_entity_type_device:
        bucket_index = _replication_entity_allocation_bucket_misc_object;
        break;
    default:
        generate_event(_event_critical, "Unknown simulation entity type - cannot encode/decode!");
        halt_tag_debug_untracked_jul_11_2011(151, "0");
        break;
    }

    if (bucket_index != -1)
    {
        *first_absolute_index = bucket_configurations[bucket_index].first_absolute_index;
        *entity_count = bucket_configurations[bucket_index].entity_count;
        *out_bucket_index = bucket_index;
    }

    if (!g_bucket_encoding_enabled)
    {
        *first_absolute_index = 0;
        *entity_count = k_replication_entity_table_length;
        *out_bucket_index = NONE;
    }
}

void replication_entity_set_bucket_encoding_enabled(bool enabled)
{
    if (!enabled && g_bucket_encoding_enabled)
    {
        generate_event(
            _event_error,
            "networking:replication: Forced to disable entity index bucket encoding.  This should continue to work, but will be a less efficient user of bandwidth.\tThis should not happen in standard gametypes and maps!  See daldridge if it does.");
    }
    g_bucket_encoding_enabled = enabled;
}

bool replication_entity_get_bucket_encoding_enabled(void)
{
    return g_bucket_encoding_enabled;
}

bool replication_entity_bucket_encoding_setting_is_overridden(void)
{
    return g_bucket_encoding_override_stack_depth > 0;
}

void replication_entity_reset_on_entity_manager_reset(void)
{
    replication_entity_set_bucket_encoding_enabled(true);

    for (e_replication_entity_encoding_type encoding_type = _replication_entity_encoding_type_object;
        encoding_type < k_replication_entity_encoding_type_count;
        encoding_type++)
    {
        switch (encoding_type)
        {
        case _replication_entity_encoding_type_object:
        case _replication_entity_encoding_type_object_prefer_biped_or_vehicle:
            g_bucket_configs_by_encoding_type[encoding_type].first_absolute_index = bucket_configurations[_replication_entity_allocation_bucket_biped].first_absolute_index;
            g_bucket_configs_by_encoding_type[encoding_type].entity_count =
                bucket_configurations[_replication_entity_allocation_bucket_biped].entity_count +
                bucket_configurations[_replication_entity_allocation_bucket_vehicle].entity_count +
                bucket_configurations[_replication_entity_allocation_bucket_projectile].entity_count +
                bucket_configurations[_replication_entity_allocation_bucket_misc_object].entity_count;
            break;
        case _replication_entity_encoding_type_biped:
            g_bucket_configs_by_encoding_type[encoding_type].first_absolute_index = bucket_configurations[_replication_entity_allocation_bucket_biped].first_absolute_index;
            g_bucket_configs_by_encoding_type[encoding_type].entity_count = bucket_configurations[_replication_entity_allocation_bucket_biped].entity_count;
            break;
        case _replication_entity_encoding_type_vehicle:
            g_bucket_configs_by_encoding_type[encoding_type].first_absolute_index = bucket_configurations[_replication_entity_allocation_bucket_vehicle].first_absolute_index;
            g_bucket_configs_by_encoding_type[encoding_type].entity_count = bucket_configurations[_replication_entity_allocation_bucket_vehicle].entity_count;
            break;
        case _replication_entity_encoding_type_biped_or_vehicle:
            g_bucket_configs_by_encoding_type[encoding_type].first_absolute_index = bucket_configurations[_replication_entity_allocation_bucket_biped].first_absolute_index;
            g_bucket_configs_by_encoding_type[encoding_type].entity_count =
                bucket_configurations[_replication_entity_allocation_bucket_biped].entity_count +
                bucket_configurations[_replication_entity_allocation_bucket_vehicle].entity_count;
            break;
        case _replication_entity_encoding_type_projectile:
            g_bucket_configs_by_encoding_type[encoding_type].first_absolute_index = bucket_configurations[_replication_entity_allocation_bucket_projectile].first_absolute_index;
            g_bucket_configs_by_encoding_type[encoding_type].entity_count = bucket_configurations[_replication_entity_allocation_bucket_projectile].entity_count;
            break;
        case _replication_entity_encoding_type_non_object:
            g_bucket_configs_by_encoding_type[encoding_type].first_absolute_index = bucket_configurations[_replication_entity_allocation_bucket_non_object].first_absolute_index;
            g_bucket_configs_by_encoding_type[encoding_type].entity_count = bucket_configurations[_replication_entity_allocation_bucket_non_object].entity_count;
            break;
        case _replication_entity_encoding_type_any:
        case _replication_entity_encoding_type_none:
            g_bucket_configs_by_encoding_type[encoding_type].first_absolute_index = 0;
            g_bucket_configs_by_encoding_type[encoding_type].entity_count = k_replication_entity_table_length;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(254, "unreachable");
            break;
        }
    }
}

e_replication_entity_encoding_type operator++(e_replication_entity_encoding_type & value, int)
{
    e_replication_entity_encoding_type old_value = value;
    value = static_cast<e_replication_entity_encoding_type>(value + 1);
    return old_value;
}

bool replication_entity_index_can_be_encoded(e_replication_entity_encoding_type entity_encoding_type, long entity_index)
{
    bool result = false;
    long absolute_index = entity_index & k_replication_entity_index_mask;
    long first_absolute_index;
    long entity_count;

    replication_entity_get_encoding_range_for_encoding_type("can_be_encoded", entity_encoding_type, &first_absolute_index, &entity_count);
    result = IN_RANGE_INCLUSIVE(absolute_index, first_absolute_index, first_absolute_index + entity_count - 1);
    return result;
}

void replication_entity_get_encoding_range_for_encoding_type(
    char const * name,
    e_replication_entity_encoding_type entity_encoding_type,
    long * first_absolute_index,
    long * entity_count)
{
    if (entity_encoding_type == _replication_entity_encoding_type_none)
    {
        generate_event(_event_warning, "networking:replication: (%s) encoding an entity with _replication_entity_encoding_type_none. inefficient!", name);
    }

    assert_tag_debug_untracked_jul_11_2011(270, g_bucket_configs_by_encoding_type.valid(entity_encoding_type));

    if (g_bucket_encoding_enabled)
    {
        *first_absolute_index = g_bucket_configs_by_encoding_type[entity_encoding_type].first_absolute_index;
        *entity_count = g_bucket_configs_by_encoding_type[entity_encoding_type].entity_count;
    }
    else
    {
        *first_absolute_index = 0;
        *entity_count = k_replication_entity_table_length;
    }
}

void replication_entity_index_encode(
    char const * name,
    c_bitstream * packet,
    e_replication_entity_encoding_type entity_encoding_type,
    long entity_index)
{
    long absolute_index = entity_index & k_replication_entity_index_mask;
    unsigned char seed = static_cast<unsigned char>(static_cast<unsigned long>(entity_index) >> 30);

    assert_tag_debug_untracked_jul_11_2011(316, !replication_entity_bucket_encoding_setting_is_overridden());
    assert_tag_debug_untracked_jul_11_2011(318, packet);
    assert_tag_debug_untracked_jul_11_2011(319, entity_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(321, absolute_index>=0 && absolute_index<k_replication_entity_table_length);
    assert_tag_debug_untracked_jul_11_2011(322, seed>=0 && seed<(1<<k_replication_entity_seed_bits));

    long first_absolute_index;
    long entity_count;
    replication_entity_get_encoding_range_for_encoding_type(name, entity_encoding_type, &first_absolute_index, &entity_count);

    if (!replication_entity_index_can_be_encoded(entity_encoding_type, entity_index))
    {
        generate_event(
            _event_critical,
            "simulation entity type %d is trying to encode using incorrect entity encoding type %d.  See daldridge.",
            simulation_entity_get_type(entity_index),
            entity_encoding_type);
    }

    vassert_tag_debug_untracked_jul_11_2011(
        333,
        replication_entity_index_can_be_encoded(entity_encoding_type, entity_index),
        "Incorrect entity encoding type, see debug logs for more info.");

    if (entity_encoding_type == _replication_entity_encoding_type_object_prefer_biped_or_vehicle)
    {
        bool is_biped_or_vehicle =
            simulation_entity_get_type(entity_index) == _simulation_entity_type_biped ||
            simulation_entity_get_type(entity_index) == _simulation_entity_type_vehicle;
        packet->write_bool("is-biped-or-vehicle", is_biped_or_vehicle);
        if (is_biped_or_vehicle)
        {
            replication_entity_get_encoding_range_for_encoding_type(name, _replication_entity_encoding_type_biped_or_vehicle, &first_absolute_index, &entity_count);
        }
    }

    packet->write_integer(name, absolute_index - first_absolute_index, required_encoding_bits_for_count(entity_count));
    packet->write_integer("entity-seed", seed, k_replication_entity_seed_bits);
}

void replication_entity_index_decode(
    char const * name,
    c_bitstream * packet,
    e_replication_entity_encoding_type entity_encoding_type,
    long * out_entity_index)
{
    assert_tag_debug_untracked_jul_11_2011(369, packet);
    assert_tag_debug_untracked_jul_11_2011(370, out_entity_index);

    long first_absolute_index;
    long entity_count;
    replication_entity_get_encoding_range_for_encoding_type(name, entity_encoding_type, &first_absolute_index, &entity_count);

    if (entity_encoding_type == _replication_entity_encoding_type_object_prefer_biped_or_vehicle)
    {
        bool is_biped_or_vehicle = packet->read_bool("is-biped-or-vehicle");
        if (is_biped_or_vehicle)
        {
            replication_entity_get_encoding_range_for_encoding_type(name, _replication_entity_encoding_type_biped_or_vehicle, &first_absolute_index, &entity_count);
        }
    }

    long absolute_index = first_absolute_index + packet->read_integer(name, required_encoding_bits_for_count(entity_count));
    unsigned char seed = static_cast<unsigned char>(packet->read_integer("entity-seed", k_replication_entity_seed_bits));

    assert_tag_debug_untracked_jul_11_2011(391, IN_RANGE_INCLUSIVE(absolute_index, first_absolute_index, first_absolute_index+entity_count-1));

    *out_entity_index = absolute_index | (static_cast<long>(seed) << 30);
}

bool replication_entity_first_creation_nonce_is_newer(unsigned long first_creation_nonce, unsigned long second_creation_nonce)
{
    bool is_newer = false;
    unsigned long nonce_count = 1 << k_replication_entity_creation_nonce_bits;
    unsigned long half_nonce_modulus = nonce_count >> 1;
    unsigned long distance = 0xFFFFFFFF;

    assert_tag_debug_untracked_jul_11_2011(407, first_creation_nonce!=0);
    assert_tag_debug_untracked_jul_11_2011(408, second_creation_nonce!=0);

    if (first_creation_nonce > second_creation_nonce)
    {
        if ((first_creation_nonce - second_creation_nonce) < half_nonce_modulus)
        {
            is_newer = true;
            distance = first_creation_nonce - second_creation_nonce;
        }
        else
        {
            distance = nonce_count - (first_creation_nonce - second_creation_nonce);
        }
    }
    else if (second_creation_nonce > first_creation_nonce)
    {
        if ((second_creation_nonce - first_creation_nonce) < half_nonce_modulus)
        {
            distance = second_creation_nonce - first_creation_nonce;
        }
        else
        {
            is_newer = true;
            distance = nonce_count - (second_creation_nonce - first_creation_nonce);
        }
    }
    else
    {
        distance = 0;
    }

    if (distance > (half_nonce_modulus >> 1))
    {
        generate_event(_event_error, "networking:replication: Comparing nonces that are very far apart (> %d)", half_nonce_modulus >> 1);
    }

    return is_newer;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */

/* ---------- reverse engineering */
