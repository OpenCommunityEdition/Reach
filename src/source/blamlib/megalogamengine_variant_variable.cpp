#include "omaha\game\megalogamengine\megalogamengine_variant_variable.h"
#include "omaha\memory\bitstream.h"

void s_variant_variable::encode(c_bitstream * packet) const
{
    packet->write_enum("variable-type", type);
    switch (type)
    {
    case _variable_type_number:
        m_numeric.encode(packet);
        break;
    case _variable_type_player:
        m_player.encode(packet);
        break;
    case _variable_type_team:
        m_team.encode(packet);
        break;
    case _variable_type_object:
        m_object.encode(packet);
        break;
    case _variable_type_timer:
        m_timer.encode(packet);
        break;
    }
}

void s_variant_variable::decode(c_bitstream * packet)
{
    packet->read_enum("variable-type", &type);
    switch (type)
    {
    case _variable_type_number:
        m_numeric.decode(packet);
        break;
    case _variable_type_player:
        m_player.decode(packet);
        break;
    case _variable_type_team:
        m_team.decode(packet);
        break;
    case _variable_type_object:
        m_object.decode(packet);
        break;
    case _variable_type_timer:
        m_timer.decode(packet);
        break;
    }
}
