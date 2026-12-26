/* ---------- headers */

#include "blamlib\megalogamengine_user_defined_options.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool s_player_trait_option::is_valid(void) const
{
    bool valid = (name_string_index == NONE || VALID_INDEX(name_string_index, k_maximum_user_defined_option_string_count));
    valid = valid && (description_string_index == NONE || VALID_INDEX(description_string_index, k_maximum_user_defined_option_string_count));
    return valid;
}

void s_player_trait_option::encode(c_bitstream * packet) const
{
    packet->write_integer("name-string-index", name_string_index, 7);
    packet->write_integer("description-string-index", description_string_index, 7);
    player_traits.encode(packet);
}

void s_player_trait_option::decode(c_bitstream * packet)
{
    name_string_index = static_cast<unsigned char>(packet->read_integer("name-string-index", 7));
    description_string_index = static_cast<unsigned char>(packet->read_integer("description-string-index", 7));
    player_traits.decode(packet);
}

void s_user_defined_option::initialize(void)
{
    values.clear();
    name_string_index = static_cast<unsigned char>(NONE);
    description_string_index = static_cast<unsigned char>(NONE);
    is_ranged_option = false;
}

bool s_user_defined_option::is_valid(void) const
{
    bool valid = (name_string_index == NONE || VALID_INDEX(name_string_index, k_maximum_user_defined_option_string_count));
    valid = valid && (description_string_index == NONE || VALID_INDEX(description_string_index, k_maximum_user_defined_option_string_count));
    valid = valid && VALID_COUNT(values.count(), k_maximum_user_defined_option_values);
    if (is_ranged_option)
    {
        valid = valid && values.count() == 2;
        valid = valid && values[0].value <= values[1].value;
    }
    for (long value_index = 0; valid && value_index < values.count(); value_index++)
    {
        s_user_defined_option_value const * option_value = values.get(value_index);
        if (is_ranged_option)
        {
            valid = valid && option_value->name_string_index == NONE;
            valid = valid && option_value->description_string_index == NONE;
        }
        else
        {
            valid = valid && (option_value->description_string_index == NONE || VALID_INDEX(option_value->description_string_index, k_maximum_user_defined_option_string_count));
            valid = valid && (option_value->name_string_index == NONE || VALID_INDEX(option_value->name_string_index, k_maximum_user_defined_option_string_count));
        }
        valid = valid && option_value->value >= k_user_defined_option_value_minimum && option_value->value <= k_user_defined_option_value_maximum;
    }
    return valid;
}

bool s_user_defined_option::value_or_index_is_valid(long value_or_index) const
{
    bool valid = false;
    if (is_ranged_option)
    {
        valid = value_or_index >= values[0].value && value_or_index <= values[1].value;
    }
    else
    {
        valid = VALID_INDEX(value_or_index, values.count());
    }
    return valid;
}

void s_user_defined_option::encode(c_bitstream * packet) const
{
    packet->write_integer("name-string-index", name_string_index, 7);
    packet->write_integer("description-string-index", description_string_index, 7);
    packet->write_bool("is-ranged-option", is_ranged_option);
    if (is_ranged_option)
    {
        packet->write_signed_integer("default-value", default_value_or_index, 10);
    }
    else
    {
        packet->write_integer("default-value-index", default_value_or_index, 3);
        packet->write_integer("value-count", values.count(), 4);
    }
    for (long value_index = 0; value_index < values.count(); value_index++)
    {
        values[value_index].encode(packet, is_ranged_option);
    }
}

void s_user_defined_option::decode(c_bitstream * packet)
{
    initialize();
    name_string_index = static_cast<unsigned char>(packet->read_integer("name-string-index", 7));
    description_string_index = static_cast<unsigned char>(packet->read_integer("description-string-index", 7));
    is_ranged_option = packet->read_bool("is-ranged-option");
    long value_count = 0;
    if (is_ranged_option)
    {
        value_count = 2;
        default_value_or_index = static_cast<short>(packet->read_signed_integer("default-value", 10));
    }
    else
    {
        default_value_or_index = static_cast<short>(packet->read_integer("default-value-index", 3));
        value_count = packet->read_integer("value-count", 4);
    }
    for (long value_index = 0; value_index < value_count; value_index++)
    {
        values.push();
        values.get_top()->decode(packet, is_ranged_option);
    }
}

void s_user_defined_option_value::encode(c_bitstream * packet, bool is_ranged_option) const
{
    packet->write_signed_integer("value", value, 10);
    if (!is_ranged_option)
    {
        packet->write_integer("name-string-index", name_string_index, 7);
        packet->write_integer("description-string-index", description_string_index, 7);
    }
}

void s_user_defined_option_value::decode(c_bitstream * packet, bool is_ranged_option)
{
    value = static_cast<short>(packet->read_signed_integer("value", 10));
    if (is_ranged_option)
    {
        name_string_index = static_cast<unsigned char>(NONE);
        description_string_index = static_cast<unsigned char>(NONE);
    }
    else
    {
        name_string_index = static_cast<unsigned char>(packet->read_integer("name-string-index", 7));
        description_string_index = static_cast<unsigned char>(packet->read_integer("description-string-index", 7));
    }
}
