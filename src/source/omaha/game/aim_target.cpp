#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\aim_target.cpp"

/* ---------- headers */

#include "omaha\game\aim_target.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_laser_designation.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\render_models.h"
#include "omaha\networking\replication\replication_entity.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\simulation\game_interface\simulation_game_objects.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view_telemetry.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_model_target_index_bits = 5
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_aim_target_base::c_aim_target_base(void) :
    m_type(_aim_target_type_none),
    m_object_model(NONE)
{
}

bool c_aim_target_base::is_object(void) const
{
    return m_type == _aim_target_type_object;
}

bool c_aim_target_base::is_laser_designation(void) const
{
    return m_type == _aim_target_type_laser_designation;
}

bool c_aim_target_base::has_model(void) const
{
    return get_object_model() != NONE;
}

long c_aim_target_base::get_object_model(void) const
{
    long object_model = NONE;

    if (is_object())
    {
        object_model = m_object_model;
    }

    return object_model;
}

void c_aim_target_base::set_object_model(long object_model)
{
    m_object_model = object_model;
}

c_aim_target_object::c_aim_target_object(void) :
    m_target_index(NONE)
{
}

void c_aim_target_object::reset(void)
{
    memset(this, 0, sizeof(*this));
    m_type = _aim_target_type_none;
    m_target_index = NONE;
    m_object_model = NONE;
}

bool c_aim_target_object::is_valid_for_encoding(void) const
{
    return m_type != _aim_target_type_none;
}

long c_aim_target_object::get(e_aim_target_type type) const
{
    long target_index = NONE;

    if (m_type == type)
    {
        target_index = m_target_index;
    }

    return target_index;
}

long c_aim_target_object::get_object_index(void) const
{
    return get(_aim_target_type_object);
}

long c_aim_target_object::get_laser_designation(void) const
{
    return get(_aim_target_type_laser_designation);
}

bool c_aim_target_object::equals(long object_index) const
{
    return get_object_index() == object_index || get_laser_designation() == object_index;
}

bool c_aim_target_object::equals(c_aim_target_object const * target) const
{
    return target->equals(m_target_index);
}

void c_aim_target_object::set(long target_index, e_aim_target_type type)
{
    reset();
    if (target_index != NONE)
    {
        m_target_index = target_index;
        m_type = type;
    }
}

void c_aim_target_object::set_object_index(long object_index)
{
    set(object_index, _aim_target_type_object);
}

void c_aim_target_object::set_laser_designation(long laser_designation)
{
    set(laser_designation, _aim_target_type_laser_designation);
}

bool c_aim_target_object::is_valid(void) const
{
    bool valid = m_type != _aim_target_type_none;

    valid = valid && object_try_and_get_and_verify_type(m_target_index, NONE);

    return valid;
}

bool c_aim_target_object::is_trackable(void) const
{
    bool trackable = true;

    if (is_object() && TEST_BIT(_object_type_mask_unit, object_get_type(get_object_index())))
    {
        trackable = !unit_desires_blocked_tracking(get_object_index());
    }

    return trackable;
}

s_model_target const * c_aim_target_object::get_model_target(void) const
{
    assert_tag_debug_untracked_jul_11_2011(168, has_model());
    assert_tag_debug_untracked_jul_11_2011(169, is_valid());

    long object_index = get_object_index();
    object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
    s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    long model_definition_index = object_definition->model_definition_index;
    s_model_target const * model_target = NULL;

    if (model_definition_index != NONE)
    {
        s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, model_definition_index));
        long model_target_index = get_object_model();

        if (model_target_index >= 0 && model_target_index < model_definition_get_target_count(model_definition))
        {
            model_target = model_definition_get_target(model_definition, model_target_index);
        }
    }

    return model_target;
}

void c_aim_target_object::get_target_point(real_point3d * target_point) const
{
    assert_tag_debug_untracked_jul_11_2011(194, target_point);
    assert_tag_debug_untracked_jul_11_2011(196, is_valid());

    if (is_object())
    {
        bool found = false;

        if (has_model())
        {
            s_model_target const * model_target = get_model_target();
            object_marker markers[2];
            long marker_count = object_get_markers_by_string_id(get_object_index(), model_target->marker_name, markers, NUMBEROF(markers));

            if (marker_count == 1)
            {
                *target_point = markers[0].matrix.position;
                found = true;
            }
            else if (marker_count == 2)
            {
                vector3d vector;

                vector_from_points3d(&markers[0].matrix.position, &markers[1].matrix.position, &vector);
                point_from_line3d(&markers[0].matrix.position, &vector, 0.5f, target_point);
                found = true;
            }
        }

        if (!found)
        {
            object_get_origin_interpolated(get_object_index(), target_point);
        }
    }
    else if (is_laser_designation())
    {
        laser_designation_get_laser_point(get_laser_designation(), target_point);
    }
}

void c_aim_target_object::encode(c_bitstream * bitstream) const
{
    assert_tag_debug_untracked_jul_11_2011(238, bitstream);

    bitstream->write_bool("target-is-valid", is_valid_for_encoding());
    if (is_valid_for_encoding())
    {
        bitstream->write_enum("target-type", m_type);
        if (is_object())
        {
            bitstream->write_integer("target-object", m_target_index, 32);
            bitstream->write_bool("target-model-exists", has_model());
            if (has_model())
            {
                bitstream->write_integer("target-model", m_object_model, k_model_target_index_bits);
            }
        }
        else if (is_laser_designation())
        {
            bitstream->write_integer("target-laser-designation", get_laser_designation(), 32);
        }
    }
}

bool c_aim_target_object::decode(c_bitstream * bitstream)
{
    assert_tag_debug_untracked_jul_11_2011(266, bitstream);

    bool success = true;

    if (bitstream->read_bool("target-is-valid"))
    {
        bitstream->read_enum("target-type", &m_type);
        if (is_object())
        {
            m_target_index = bitstream->read_integer("target-object", 32);
            if (bitstream->read_bool("target-model-exists"))
            {
                m_object_model = bitstream->read_integer("target-model", k_model_target_index_bits);
            }
            else
            {
                m_object_model = NONE;
            }
            success = success && is_valid_for_encoding();
        }
        else if (is_laser_designation())
        {
            m_target_index = bitstream->read_integer("target-laser-designation", 32);
            success = success && is_valid_for_encoding();
        }
    }

    return success;
}

bool c_aim_target_object::setup(c_aim_target_predicted * new_target) const
{
    long entity_index;

    assert_tag_debug_untracked_jul_11_2011(307, new_target);

    if (simulation_get_world()->is_authority())
    {
        entity_index = simulation_object_get_authoritative_entity_safe(m_target_index);
    }
    else
    {
        entity_index = simulation_object_get_predictive_entity_safe(m_target_index);
    }

    if (entity_index != NONE)
    {
        if (is_object())
        {
            new_target->set_entity_index(entity_index);
            new_target->set_object_model(m_object_model);
        }
        else if (is_laser_designation())
        {
            new_target->set_laser_designation(entity_index);
        }
    }

    return new_target->is_valid();
}

bool c_aim_target_object::setup(c_aim_target_simulation_entity * new_target) const
{
    assert_tag_debug_untracked_jul_11_2011(339, new_target);

    object_datum const * object = static_cast<object_datum const *>(object_get(m_target_index));
    long glue_index = object->object.simulation_object_glue_index;

    if (glue_index != NONE)
    {
        long entity_index = simulation_object_glue_get_simulation_entity_index(glue_index);

        if (entity_index != NONE)
        {
            if (is_object())
            {
                new_target->set_entity_index(entity_index);
                new_target->set_object_model(m_object_model);
            }
            else if (is_laser_designation())
            {
                new_target->set_laser_designation(entity_index);
            }
        }
    }

    return new_target->is_valid();
}

char const * c_aim_target_object::object_describe(void) const
{
    char const * description = NULL;

    if (is_object())
    {
        description = ::object_describe(get_object_index());
    }
    else if (is_laser_designation())
    {
        description = ::object_describe(get_laser_designation());
    }

    return description;
}

c_aim_target_predicted::c_aim_target_predicted(void) :
    m_target_index(NONE)
{
}

void c_aim_target_predicted::reset(void)
{
    m_type = _aim_target_type_none;
    m_target_index = NONE;
    m_object_model = NONE;
}

bool c_aim_target_predicted::is_valid(void) const
{
    return m_type != _aim_target_type_none;
}

long c_aim_target_predicted::get(e_aim_target_type type) const
{
    long target_index = NONE;

    if (m_type == type)
    {
        target_index = m_target_index;
    }

    return target_index;
}

long c_aim_target_predicted::get_entity_index(void) const
{
    return get(_aim_target_type_object);
}

long c_aim_target_predicted::get_laser_designation(void) const
{
    return get(_aim_target_type_laser_designation);
}

void c_aim_target_predicted::set(long target_index, e_aim_target_type type)
{
    reset();
    if (target_index != NONE)
    {
        m_target_index = target_index;
        m_type = type;
    }
}

void c_aim_target_predicted::set_entity_index(long entity_index)
{
    set(entity_index, _aim_target_type_object);
}

void c_aim_target_predicted::set_laser_designation(long laser_designation)
{
    set(laser_designation, _aim_target_type_laser_designation);
}

void c_aim_target_predicted::encode(c_bitstream * bitstream) const
{
    assert_tag_debug_untracked_jul_11_2011(454, bitstream);
    assert_tag_debug_untracked_jul_11_2011(455, is_valid());

    bitstream->write_enum("target-type", m_type);
    if (is_object())
    {
        replication_entity_index_encode("aim_target", bitstream, _replication_entity_encoding_type_object_prefer_biped_or_vehicle, m_target_index);
        bitstream->write_bool("target-model-exists", has_model());
        if (has_model())
        {
            bitstream->write_integer("target-model", m_object_model, k_model_target_index_bits);
        }
    }
    else if (is_laser_designation())
    {
        replication_entity_index_encode("laser_designation", bitstream, _replication_entity_encoding_type_biped, get_laser_designation());
    }
}

bool c_aim_target_predicted::decode(c_bitstream * bitstream)
{
    assert_tag_debug_untracked_jul_11_2011(481, bitstream);

    bool success = true;

    bitstream->read_enum("target-type", &m_type);
    if (is_object())
    {
        replication_entity_index_decode("aim_target", bitstream, _replication_entity_encoding_type_object_prefer_biped_or_vehicle, &m_target_index);
        set_entity_index(m_target_index);
        if (bitstream->read_bool("target-model-exists"))
        {
            m_object_model = bitstream->read_integer("target-model", k_model_target_index_bits);
        }
        success = success && is_valid();
    }
    else if (is_laser_designation())
    {
        replication_entity_index_decode("laser_designation", bitstream, _replication_entity_encoding_type_biped, &m_target_index);
        set_laser_designation(m_target_index);
        success = success && is_valid();
    }

    return success;
}

bool c_aim_target_predicted::setup(c_aim_target_object * new_target) const
{
    assert_tag_debug_untracked_jul_11_2011(518, new_target);

    if (is_valid())
    {
        long object_index = simulation_object_get_replicated_object_from_entity(m_target_index);

        if (object_index != NONE)
        {
            if (is_object())
            {
                new_target->set_object_index(object_index);
                new_target->set_object_model(m_object_model);
            }
            else if (is_laser_designation())
            {
                new_target->set_laser_designation(object_index);
            }
        }
    }

    return new_target->is_valid();
}

c_aim_target_simulation_entity::c_aim_target_simulation_entity(void) :
    m_valid(false),
    m_target_index(NONE),
    m_object_glue_index(NONE)
{
}

bool c_aim_target_simulation_entity::is_valid(void) const
{
    return m_valid;
}

bool c_aim_target_simulation_entity::is_active(s_simulation_view_telemetry_data const * telemetry_data) const
{
    assert_tag_debug_untracked_jul_11_2011(560, telemetry_data);
    assert_tag_debug_untracked_jul_11_2011(561, telemetry_data->provider);

    return is_valid() && m_target_index != NONE && telemetry_data->provider->entity_is_active(m_target_index);
}

void c_aim_target_simulation_entity::reset(void)
{
    m_type = _aim_target_type_none;
    m_valid = false;
    m_target_index = NONE;
    m_object_glue_index = NONE;
    m_object_model = NONE;
}

long c_aim_target_simulation_entity::get(e_aim_target_type type) const
{
    long target_index = NONE;

    if (m_type == type)
    {
        target_index = m_target_index;
    }

    return target_index;
}

long c_aim_target_simulation_entity::get_entity_index(void) const
{
    return get(_aim_target_type_object);
}

long c_aim_target_simulation_entity::get_laser_designation(void) const
{
    return get(_aim_target_type_laser_designation);
}

void c_aim_target_simulation_entity::set(long target_index, e_aim_target_type type)
{
    reset();
    if (target_index != NONE)
    {
        m_target_index = target_index;
        m_type = type;
        m_valid = true;
    }
}

void c_aim_target_simulation_entity::set_entity_index(long entity_index)
{
    set(entity_index, _aim_target_type_object);
}

void c_aim_target_simulation_entity::set_laser_designation(long laser_designation)
{
    set(laser_designation, _aim_target_type_laser_designation);
}

bool c_aim_target_simulation_entity::prepare_for_gameworld(void)
{
    bool success = true;

    m_object_glue_index = NONE;
    if (m_valid)
    {
        m_object_glue_index = simulation_entity_get_simulation_object_glue_index(m_target_index);
        if (m_target_index != NONE && m_object_glue_index == NONE)
        {
            success = false;
        }
    }

    return success;
}

void c_aim_target_simulation_entity::rotate_entity_index(void)
{
    c_simulation_world * simulation_world = simulation_get_world();
    c_simulation_entity_database const * entity_database = simulation_world->get_entity_database();

    entity_database->rotate_entity_index(&m_target_index);
}

bool c_aim_target_simulation_entity::setup(c_aim_target_object * new_target) const
{
    assert_tag_debug_untracked_jul_11_2011(656, new_target);

    if (m_object_glue_index != NONE)
    {
        long object_index = simulation_object_glue_get_object_index(m_object_glue_index);

        if (object_index != NONE)
        {
            if (is_object())
            {
                new_target->set_object_index(object_index);
                new_target->set_object_model(m_object_model);
            }
            else if (is_laser_designation())
            {
                new_target->set_laser_designation(object_index);
            }
        }
    }

    return new_target->is_valid();
}

void c_aim_target_simulation_entity::encode(c_bitstream * bitstream, bool encode_for_networking) const
{
    bitstream->write_bool("data-valid", m_valid);
    if (m_valid)
    {
        bitstream->write_enum("target-type", m_type);
        if (is_object())
        {
            if (encode_for_networking)
            {
                replication_entity_index_encode("aim_target", bitstream, _replication_entity_encoding_type_object_prefer_biped_or_vehicle, m_target_index);
            }
            else
            {
                bitstream->write_integer("gamestate-index", m_object_glue_index, 32);
            }
            bitstream->write_integer("model-target-index", m_object_model, k_model_target_index_bits);
        }
        else if (is_laser_designation())
        {
            if (encode_for_networking)
            {
                replication_entity_index_encode("laser_designation", bitstream, _replication_entity_encoding_type_biped, m_target_index);
            }
            else
            {
                bitstream->write_integer("laser-designation-gamestate-index", m_object_glue_index, 32);
            }
        }
    }
}

void c_aim_target_simulation_entity::decode(c_bitstream * bitstream, bool decode_for_networking)
{
    m_valid = bitstream->read_bool("data-valid");
    if (m_valid)
    {
        bitstream->read_enum("target-type", &m_type);
        if (is_object())
        {
            if (decode_for_networking)
            {
                replication_entity_index_decode("aim_target", bitstream, _replication_entity_encoding_type_object_prefer_biped_or_vehicle, &m_target_index);
            }
            else
            {
                m_object_glue_index = bitstream->read_integer("gamestate-index", 32);
            }
            m_object_model = bitstream->read_integer("model-target-index", k_model_target_index_bits);
        }
        else if (is_laser_designation())
        {
            if (decode_for_networking)
            {
                replication_entity_index_decode("laser_designation", bitstream, _replication_entity_encoding_type_biped, &m_target_index);
            }
            else
            {
                m_object_glue_index = bitstream->read_integer("laser-designation-gamestate-index", 32);
            }
        }
    }
}

void aim_target_find_hud_aim_target(c_aim_target_object const * aim_target, c_aim_target_object * out_aim_target)
{
    assert_tag_debug_untracked_jul_11_2011(769, aim_target);
    assert_tag_debug_untracked_jul_11_2011(770, out_aim_target);

    *out_aim_target = *aim_target;
    if (aim_target->is_valid() && aim_target->has_model())
    {
        long object_index = aim_target->get_object_index();
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
        s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));

        if (object_definition->model_definition_index != NONE)
        {
            s_model_definition const * model = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, object_definition->model_definition_index));
            long target_count = model_definition_get_target_count(model);

            for (long model_target_index = 0; model_target_index < target_count; model_target_index++)
            {
                s_model_target const * model_target = model_definition_get_target(model, model_target_index);

                if (model_target->flags.test(_model_target_headshot_bit))
                {
                    out_aim_target->set_object_model(model_target_index);
                    break;
                }
            }
        }
    }
}

/* ---------- private code */
