/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\objects\multiplayer_game_objects_boundary.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\multiplayer_game_objects_boundary.cpp"

/* ---------- constants */

static float const k_boundary_dimension_min = 0.0f;
static float const k_boundary_dimension_max = 200.0f;
static long const k_boundary_dimension_bits = 11;
static bool const k_boundary_dimension_exact_zero = false;
static bool const k_boundary_dimension_exact_endpoints = true;

/* ---------- definitions */

/* ---------- prototypes */

void encode_boundary_dimension(c_bitstream * stream, char const * name, float value);
float decode_boundary_dimension(c_bitstream * stream, char const * name);
bool lossy_compare_boundary_dimension(float a, float b);
float override_dimension(bool enabled, float current_value, float override_value);
void assert_boundary_pointer_aligned(s_multiplayer_object_boundary const * boundary);

/* ---------- globals */

/* ---------- public code */

void s_multiplayer_object_boundary::initialize(void)
{
    assert_boundary_pointer_aligned(this);
    memset(this, 0, sizeof(*this));
    c_multiplayer_object_boundary_shape default_shape(_multiplayer_object_boundary_shape_unused);
    this->shape = default_shape;
}

void s_multiplayer_object_boundary::encode(c_bitstream * stream) const
{
    assert_boundary_pointer_aligned(this);
    stream->write_enum("shape", this->shape);
    switch (this->shape)
    {
    case _multiplayer_object_boundary_shape_sphere:
        encode_boundary_dimension(stream, "radius", this->width_or_radius);
        break;
    case _multiplayer_object_boundary_shape_cylinder:
        encode_boundary_dimension(stream, "radius", this->width_or_radius);
        encode_boundary_dimension(stream, "pos-height", this->positive_height);
        encode_boundary_dimension(stream, "neg-height", fabs(this->negative_height));
        break;
    case _multiplayer_object_boundary_shape_box:
        encode_boundary_dimension(stream, "width", this->width_or_radius);
        encode_boundary_dimension(stream, "length", this->box_length);
        encode_boundary_dimension(stream, "pos-height", this->positive_height);
        encode_boundary_dimension(stream, "neg-height", fabs(this->negative_height));
        break;
    }
}

void s_multiplayer_object_boundary::decode(c_bitstream * stream)
{
    assert_boundary_pointer_aligned(this);
    stream->read_enum("shape", &this->shape);
    switch (this->shape)
    {
    case _multiplayer_object_boundary_shape_sphere:
        this->width_or_radius = decode_boundary_dimension(stream, "radius");
        break;
    case _multiplayer_object_boundary_shape_cylinder:
        this->width_or_radius = decode_boundary_dimension(stream, "radius");
        this->positive_height = decode_boundary_dimension(stream, "pos-height");
        this->negative_height = decode_boundary_dimension(stream, "neg-height");
        break;
    case _multiplayer_object_boundary_shape_box:
        this->width_or_radius = decode_boundary_dimension(stream, "width");
        this->box_length = decode_boundary_dimension(stream, "length");
        this->positive_height = decode_boundary_dimension(stream, "pos-height");
        this->negative_height = decode_boundary_dimension(stream, "neg-height");
        break;
    }
}

bool s_multiplayer_object_boundary::lossy_compare_to(s_multiplayer_object_boundary const * other) const
{
    assert_boundary_pointer_aligned(this);
    bool equal = (this->shape == other->shape);
    if (this->shape == _multiplayer_object_boundary_shape_unused)
    {
        // unused boundaries have no dimensions to compare
    }
    else
    {
        if (this->shape == _multiplayer_object_boundary_shape_box)
        {
            equal = equal && lossy_compare_boundary_dimension(this->box_length, other->box_length);
        }
        equal = equal && lossy_compare_boundary_dimension(this->width_or_radius, other->width_or_radius);
        if (this->shape == _multiplayer_object_boundary_shape_cylinder || this->shape == _multiplayer_object_boundary_shape_box)
        {
            equal = equal && lossy_compare_boundary_dimension(this->positive_height, other->positive_height);
            equal = equal && lossy_compare_boundary_dimension(fabs(this->negative_height), fabs(other->negative_height));
        }
    }
    return equal;
}

bool s_multiplayer_object_boundary::build_update(s_multiplayer_object_boundary * out_update) const
{
    assert_boundary_pointer_aligned(this);
    bool changed = false;
    if (!this->lossy_compare_to(out_update))
    {
        *out_update = *this;
        changed = true;
    }
    return changed;
}

void s_multiplayer_object_boundary::apply_update(s_multiplayer_object_boundary const * update)
{
    assert_boundary_pointer_aligned(this);
    *this = *update;
}

void s_multiplayer_object_boundary::apply_override_settings(s_multiplayer_object_boundary const * overrides)
{
    assert_boundary_pointer_aligned(this);
    if (overrides->shape != _multiplayer_object_boundary_shape_unused)
    {
        this->shape = overrides->shape;
    }
    this->width_or_radius = override_dimension(
        this->shape != _multiplayer_object_boundary_shape_unused,
        this->width_or_radius,
        overrides->width_or_radius);
    this->box_length = override_dimension(
        this->shape == _multiplayer_object_boundary_shape_box,
        this->box_length,
        overrides->box_length);
    this->positive_height = override_dimension(
        this->shape == _multiplayer_object_boundary_shape_cylinder || this->shape == _multiplayer_object_boundary_shape_box,
        this->positive_height,
        overrides->positive_height);
    this->negative_height = override_dimension(
        this->shape == _multiplayer_object_boundary_shape_cylinder || this->shape == _multiplayer_object_boundary_shape_box,
        this->negative_height,
        overrides->negative_height);
}

/* ---------- private code */

void encode_boundary_dimension(c_bitstream * stream, char const * name, float value)
{
    if (value >= k_boundary_dimension_max)
    {
        generate_event(
            _event_error,
            "networking:multiplayer_object_boundary: Boundary larger than %f (%f) cannot be encoded. This will be clamped, producing a discrepancy between host & client behavior.",
            k_boundary_dimension_max,
            value);
        value = real_pin(value, k_boundary_dimension_min, k_boundary_dimension_max);
    }
    stream->write_quantized_real(
        name,
        value,
        k_boundary_dimension_min,
        k_boundary_dimension_max,
        k_boundary_dimension_bits,
        k_boundary_dimension_exact_zero,
        k_boundary_dimension_exact_endpoints);
}

float decode_boundary_dimension(c_bitstream * stream, char const * name)
{
    return stream->read_quantized_real(
        name,
        k_boundary_dimension_min,
        k_boundary_dimension_max,
        k_boundary_dimension_bits,
        k_boundary_dimension_exact_zero,
        k_boundary_dimension_exact_endpoints);
}

bool lossy_compare_boundary_dimension(float a, float b)
{
    return c_bitstream::compare_quantized_reals(
        a,
        b,
        k_boundary_dimension_min,
        k_boundary_dimension_max,
        k_boundary_dimension_bits,
        k_boundary_dimension_exact_zero,
        k_boundary_dimension_exact_endpoints,
        false);
}

float override_dimension(bool enabled, float current_value, float override_value)
{
    float result;
    if (enabled)
    {
        result = (override_value > k_real_epsilon) ? override_value : current_value;
    }
    else
    {
        result = 0.0f;
    }
    return result;
}

void assert_boundary_pointer_aligned(s_multiplayer_object_boundary const * boundary)
{
#line 239
    assert_tag_debug_untracked_jul_11_2011(239, pointer_is_aligned(boundary, 2));
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
