/* ---------- headers */

#define BITSTREAM_H_INCLUDE_PATH "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory/bitstream.h"

#include "blamlib\megalogamengine_statistics.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\memory\bitstream.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_megalo_game_statistic_name_string_index_bits = 7,
    k_megalo_game_statistic_maximum_string_count = 112
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_megalo_game_statistic::encode(c_bitstream * packet) const
{
    packet->write_integer("name-string-index", m_name_string_index, k_megalo_game_statistic_name_string_index_bits);
    packet->write_enum("format", m_format);
    packet->write_enum("sort-order", m_sort);
    packet->write_enum("grouping", m_grouping);
}

void c_megalo_game_statistic::decode(c_bitstream * packet)
{
    m_name_string_index = static_cast<unsigned char>(packet->read_integer("name-string-index", k_megalo_game_statistic_name_string_index_bits));
    packet->read_enum("format", &m_format);
    packet->read_enum("sort-order", &m_sort);
    packet->read_enum("grouping", &m_grouping);
}

bool c_megalo_game_statistic::is_valid(void) const
{
    bool result = (m_name_string_index == NONE || (m_name_string_index >= 0 && m_name_string_index < k_megalo_game_statistic_maximum_string_count));
    result = result && m_format.in_range();
    result = result && m_sort.in_range();
    result = result && m_grouping.in_range();
    return result;
}

bool c_megalo_game_statistic::format_value_for_display(long value, c_static_wchar_string<1024> * buffer) const
{
    bool result = true;
    switch (m_format)
    {
    case _megalo_game_statistic_format_number:
        buffer->print(L"%i", value);
        break;
    case _megalo_game_statistic_format_signed_number:
        buffer->print(L"%+i", value);
        break;
    case _megalo_game_statistic_format_percentage:
        buffer->print(L"%i%%", value);
        break;
    case _megalo_game_statistic_format_time:
        result = user_interface_get_timespan_string(value, _user_interface_timespan_format_hours_minutes_seconds, false, buffer);
        break;
    default:
        generate_event(_event_error, "megalo: megalo_game_statistic: unknown format in format_value_for_display");
        buffer->clear();
        result = false;
        break;
    }
    return result;
}

/* ---------- private code */
