#include "blamlib\aim_assist_encoding.h"

#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"

static float const k_lead_vector_minimum_magnitude = 0.01f;
static float const k_lead_vector_maximum_magnitude = 10.0f;

long lead_vector_magnitude_bits(e_aim_assist_encoding_precision precision);
long lead_vector_orientation_bits(e_aim_assist_encoding_precision precision);

void aim_assist_encode_lead_vector(c_bitstream * packet, vector3d const * lead_vector, e_aim_assist_encoding_precision precision)
{
    packet->write_vector("lead_vector", lead_vector, k_lead_vector_minimum_magnitude, k_lead_vector_maximum_magnitude,
        lead_vector_magnitude_bits(precision), lead_vector_orientation_bits(precision));
}

void aim_assist_decode_lead_vector(c_bitstream * packet, vector3d * lead_vector, e_aim_assist_encoding_precision precision)
{
    packet->read_vector("lead_vector", lead_vector, k_lead_vector_minimum_magnitude, k_lead_vector_maximum_magnitude,
        lead_vector_magnitude_bits(precision), lead_vector_orientation_bits(precision));
}

bool aim_assist_compare_lead_vectors(vector3d const * a, vector3d const * b, e_aim_assist_encoding_precision precision)
{
    bool result = c_bitstream::compare_vectors(a, b, k_lead_vector_minimum_magnitude, k_lead_vector_maximum_magnitude,
        lead_vector_magnitude_bits(precision), lead_vector_orientation_bits(precision));
    return result;
}

bool aim_assist_can_encode_lead_vector(vector3d * lead_vector)
{
    bool result = true;
    if (magnitude_squared3d(lead_vector) > k_lead_vector_maximum_magnitude * k_lead_vector_maximum_magnitude)
    {
        result = false;
    }
    return result;
}

long lead_vector_magnitude_bits(e_aim_assist_encoding_precision precision)
{
    return precision == _aim_assist_encoding_precision_1 ? 14 : 7;
}

long lead_vector_orientation_bits(e_aim_assist_encoding_precision precision)
{
    return precision == _aim_assist_encoding_precision_1 ? 20 : 15;
}
