#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_text.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_text.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_replaceable_token::initialize(void)
{
    m_type = _replaceable_token_type_none;
}

bool c_replaceable_token::operator==(c_replaceable_token const & other) const
{
    bool equal = m_type == other.m_type;
    if (equal)
    {
        switch (m_type)
        {
        case _replaceable_token_type_player:
            equal = m_player == other.m_player;
            break;
        case _replaceable_token_type_team:
            equal = m_team == other.m_team;
            break;
        case _replaceable_token_type_object:
            equal = m_object == other.m_object;
            break;
        case _replaceable_token_type_number:
            equal = m_variable == other.m_variable;
            break;
        case _replaceable_token_type_timer:
            equal = m_timer == other.m_timer;
            break;
        }
    }
    return equal;
}

bool c_replaceable_token::operator!=(c_replaceable_token const & other) const
{
    return !(*this == other);
}

void c_replaceable_token::print_to(c_static_string<128> * string) const
{
    c_resolved_token resolved_token;
    resolve_references(&resolved_token);
    resolved_token.print_to(string);
}

void c_replaceable_token::print_to(c_static_wchar_string<128> * string) const
{
    c_resolved_token resolved_token;
    resolve_references(&resolved_token);
    resolved_token.print_to(string);
}

void c_replaceable_token::resolve_references(c_resolved_token * resolved_token) const
{
    resolved_token->m_type = m_type;
    switch (m_type)
    {
    case _replaceable_token_type_player:
        resolved_token->m_player_index = m_player.get_player_index();
        break;
    case _replaceable_token_type_team:
        resolved_token->m_team_designator = m_team.get_team_designator();
        break;
    case _replaceable_token_type_object:
        resolved_token->m_object_index = m_object.get_object_index();
        break;
    case _replaceable_token_type_number:
        resolved_token->m_number = m_variable.evaluate();
        break;
    case _replaceable_token_type_timer:
        resolved_token->m_timer_seconds = m_timer.try_and_get_seconds_left_for_display();
        break;
    }
}

void c_replaceable_token::encode(c_bitstream * packet) const
{
    packet->write_enum("token-type", m_type);
    switch (m_type)
    {
    case _replaceable_token_type_player:
        m_player.encode(packet);
        break;
    case _replaceable_token_type_team:
        m_team.encode(packet);
        break;
    case _replaceable_token_type_object:
        m_object.encode(packet);
        break;
    case _replaceable_token_type_number:
        m_variable.encode(packet);
        break;
    case _replaceable_token_type_timer:
        m_timer.encode(packet);
        break;
    }
}

void c_replaceable_token::decode(c_bitstream * packet)
{
    packet->read_enum("token-type", &m_type);
    switch (m_type)
    {
    case _replaceable_token_type_player:
        m_player.decode(packet);
        break;
    case _replaceable_token_type_team:
        m_team.decode(packet);
        break;
    case _replaceable_token_type_object:
        m_object.decode(packet);
        break;
    case _replaceable_token_type_number:
        m_variable.decode(packet);
        break;
    case _replaceable_token_type_timer:
        m_timer.decode(packet);
        break;
    }
}

void c_dynamic_string::initialize(void)
{
    string_index = NONE;
    tokens.set_memory(0);
    for (long token_index = 0; token_index < tokens.get_count(); token_index++)
    {
        tokens[token_index].initialize();
    }
}

bool c_dynamic_string::operator==(c_dynamic_string const & other) const
{
    bool equal = string_index == other.string_index;
    for (long token_index = 0; equal && token_index < tokens.get_count(); token_index++)
    {
        equal = tokens[token_index] == other.tokens[token_index];
    }
    return equal;
}

bool c_dynamic_string::operator!=(c_dynamic_string const & other) const
{
    return !(*this == other);
}

void c_dynamic_string::print_to_buffer(c_static_string<128> * buffer) const
{
    c_resolved_dynamic_string resolved_string;
    resolve_references(&resolved_string);
    resolved_string.print_to_buffer(buffer);
}

void c_dynamic_string::print_to_buffer(c_static_wchar_string<128> * buffer) const
{
    c_resolved_dynamic_string resolved_string;
    resolve_references(&resolved_string);
    resolved_string.print_to_buffer(buffer);
}

void c_dynamic_string::resolve_references(c_resolved_dynamic_string * resolved_string) const
{
    resolved_string->string_index = string_index;
    for (long token_index = 0; token_index < tokens.get_count(); token_index++)
    {
        tokens[token_index].resolve_references(&resolved_string->tokens[token_index]);
    }
}

void c_dynamic_string::encode(c_bitstream * packet) const
{
    long token_count;
    for (token_count = 0; token_count < tokens.get_count() && tokens[token_count].get_type() != _replaceable_token_type_none; token_count++)
    {
    }
    packet->write_index<112>("string-index", string_index);
    packet->write_integer("token-count", token_count, 2);
    for (long token_index = 0; token_index < token_count; token_index++)
    {
        tokens[token_index].encode(packet);
    }
}

e_replaceable_token_type c_replaceable_token::get_type(void) const
{
    return m_type;
}

void c_dynamic_string::decode(c_bitstream * packet)
{
    initialize();
    string_index = static_cast<short>(packet->read_index<112>("string-index"));
    long token_count = packet->read_integer("token-count", 2);
    for (long token_index = 0; token_index < token_count; token_index++)
    {
        tokens[token_index].decode(packet);
    }
}

void c_resolved_token::initialize(void)
{
    m_type = _replaceable_token_type_none;
    m_player_index = NONE;
}

void c_resolved_token::print_to(c_static_string<128> * string) const
{
    string->clear();
    switch (m_type)
    {
    case _replaceable_token_type_player:
        if (m_player_index != NONE)
        {
            player_datum const * player = static_cast<player_datum const *>(datum_get(player_data, m_player_index));
            string->set_wchar(player->current_configuration.host.name);
        }
        break;
    case _replaceable_token_type_team:
        break;
    case _replaceable_token_type_object:
        if (m_object_index == NONE)
        {
            string->set("none");
        }
        else
        {
            string->set(object_describe(m_object_index));
        }
        break;
    case _replaceable_token_type_number:
        string->print("%i", m_number);
        break;
    case _replaceable_token_type_timer:
        print_timer_seconds_to_string(m_timer_seconds, string);
        break;
    }
}

void c_resolved_token::print_to(c_static_wchar_string<128> * string) const
{
    string->clear();
    switch (m_type)
    {
    case _replaceable_token_type_player:
        if (m_player_index != NONE)
        {
            player_datum const * player = static_cast<player_datum const *>(datum_get(player_data, m_player_index));
            string->set(player->current_configuration.host.name);
        }
        break;
    case _replaceable_token_type_team:
        break;
    case _replaceable_token_type_object:
        if (m_object_index == NONE)
        {
            string->set(L"none");
        }
        else
        {
            string->set_char(object_describe(m_object_index));
        }
        break;
    case _replaceable_token_type_number:
        string->print(L"%i", m_number);
        break;
    case _replaceable_token_type_timer:
        print_timer_seconds_to_wchar_string(m_timer_seconds, string);
        break;
    }
}

bool c_resolved_token::operator==(c_resolved_token const & other) const
{
    bool equal = m_type == other.m_type;
    if (equal)
    {
        switch (m_type)
        {
        case _replaceable_token_type_player:
            equal = m_player_index == other.m_player_index;
            break;
        case _replaceable_token_type_team:
            equal = m_team_designator == other.m_team_designator;
            break;
        case _replaceable_token_type_object:
            equal = m_object_index == other.m_object_index;
            break;
        case _replaceable_token_type_number:
            equal = m_number == other.m_number;
            break;
        case _replaceable_token_type_timer:
            equal = m_timer_seconds == other.m_timer_seconds;
            break;
        }
    }
    return equal;
}

bool c_resolved_token::operator!=(c_resolved_token const & other) const
{
    return !(*this == other);
}

void c_resolved_token::encode(c_bitstream * packet) const
{
    packet->write_enum("token-type", m_type);
    switch (m_type)
    {
    case _replaceable_token_type_player:
        packet->write_index<16>("absolute-player-index", DATUM_INDEX_TO_ABSOLUTE_INDEX(m_player_index));
        break;
    case _replaceable_token_type_team:
        packet->write_enum("team-designator", c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver>(static_cast<e_multiplayer_team_designator>(m_team_designator)));
        break;
    case _replaceable_token_type_object:
        break;
    case _replaceable_token_type_number:
        packet->write_signed_integer("number", m_number, 16);
        break;
    case _replaceable_token_type_timer:
        packet->write_integer("timer-seconds", m_timer_seconds, 14);
        break;
    }
}

void c_resolved_token::decode(c_bitstream * packet)
{
    packet->read_enum("token-type", &m_type);
    switch (m_type)
    {
    case _replaceable_token_type_player:
        {
            long absolute_player_index = packet->read_index<16>("absolute-player-index");
            m_player_index = player_index_from_absolute_player_index(absolute_player_index);
            if (m_player_index == NONE && absolute_player_index != NONE)
            {
                generate_event(_event_error, "megalogamengine:events:decoded update for absolute player %i but failed to get player index", absolute_player_index);
            }
        }
        break;
    case _replaceable_token_type_team:
        {
            c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> team_designator;
            packet->read_enum("team-designator", &team_designator);
            m_team_designator = team_designator;
        }
        break;
    case _replaceable_token_type_object:
        break;
    case _replaceable_token_type_number:
        m_number = packet->read_signed_integer("number", 16);
        break;
    case _replaceable_token_type_timer:
        m_timer_seconds = packet->read_integer("timer-seconds", 14);
        break;
    }
}

void c_resolved_dynamic_string::initialize(void)
{
    string_index = NONE;
    for (long token_index = 0; token_index < tokens.get_count(); token_index++)
    {
        tokens[token_index].initialize();
    }
}

void c_resolved_dynamic_string::print_to_buffer(c_static_string<128> * buffer) const
{
    buffer->clear();
    if (string_index != NONE)
    {
        c_static_wchar_string<128> format_string;
        format_string.set_utf8(get_custom_game_engine_variant()->get_string(string_index));
        c_static_string<128> narrow_format;
        narrow_format.set_wchar(format_string);
        c_static_stack<s_replacement_info, 2> replacement_list;
        c_static_wchar_string<128> replacement_strings[2];
        populate_replacement_list(format_string.get_string(), &replacement_list);
        for (long replacement_index = 0; replacement_index < replacement_list.count(); replacement_index++)
        {
            narrow_format.get_buffer()[replacement_list[replacement_index].character_index] = 'S';
            assert_tag_debug_untracked_jul_11_2011(518, tokens[replacement_index].get_type()==replacement_list[replacement_index].token_type);
            tokens[replacement_index].print_to(&replacement_strings[replacement_index]);
        }
        switch (replacement_list.count())
        {
        case 0:
            buffer->print(narrow_format.get_string());
            break;
        case 1:
            buffer->print(narrow_format.get_string(), replacement_strings[0].get_string());
            break;
        case 2:
            buffer->print(narrow_format.get_string(), replacement_strings[0].get_string(), replacement_strings[1].get_string());
            break;
        }
    }
}

e_replaceable_token_type c_resolved_token::get_type(void) const
{
    return m_type;
}

void c_resolved_dynamic_string::print_to_buffer(c_static_wchar_string<128> * buffer) const
{
    buffer->clear();
    if (string_index != NONE)
    {
        c_static_wchar_string<128> format_string;
        format_string.set_utf8(get_custom_game_engine_variant()->get_string(string_index));
        c_static_stack<s_replacement_info, 2> replacement_list;
        c_static_wchar_string<128> replacement_strings[2];
        populate_replacement_list(format_string.get_string(), &replacement_list);
        for (long replacement_index = 0; replacement_index < replacement_list.count(); replacement_index++)
        {
            format_string.get_buffer()[replacement_list[replacement_index].character_index] = L's';
            assert_tag_debug_untracked_jul_11_2011(558, tokens[replacement_index].get_type()==replacement_list[replacement_index].token_type);
            tokens[replacement_index].print_to(&replacement_strings[replacement_index]);
        }
        switch (replacement_list.count())
        {
        case 0:
            buffer->print(format_string.get_string());
            break;
        case 1:
            buffer->print(format_string.get_string(), replacement_strings[0].get_string());
            break;
        case 2:
            buffer->print(format_string.get_string(), replacement_strings[0].get_string(), replacement_strings[1].get_string());
            break;
        }
    }
}

bool c_resolved_dynamic_string::operator==(c_resolved_dynamic_string const & other) const
{
    bool equal = string_index == other.string_index;
    for (long token_index = 0; equal && token_index < tokens.get_count(); token_index++)
    {
        equal = tokens[token_index] == other.tokens[token_index];
    }
    return equal;
}

bool c_resolved_dynamic_string::operator!=(c_resolved_dynamic_string const & other) const
{
    return !(*this == other);
}

void c_resolved_dynamic_string::encode(c_bitstream * packet) const
{
    long token_count;
    for (token_count = 0; token_count < tokens.get_count() && tokens[token_count].get_type() != _replaceable_token_type_none; token_count++)
    {
    }
    packet->write_index<112>("string-index", string_index);
    packet->write_integer("token-count", token_count, 2);
    for (long token_index = 0; token_index < token_count; token_index++)
    {
        tokens[token_index].encode(packet);
    }
}

void c_resolved_dynamic_string::decode(c_bitstream * packet)
{
    initialize();
    string_index = packet->read_index<112>("string-index");
    long token_count = packet->read_integer("token-count", 2);
    for (long token_index = 0; token_index < token_count; token_index++)
    {
        tokens[token_index].decode(packet);
    }
}

bool populate_replacement_list(wchar_t const * string, c_static_stack<s_replacement_info, 2> * replacement_list)
{
    bool success = true;
    replacement_list->clear();
    for (long character_index = 0; character_index < 128 && string[character_index]; character_index++)
    {
        if (string[character_index] == L'%' && character_index < 127 && string[character_index + 1])
        {
            character_index++;
            s_replacement_info info;
            info.token_type = get_token_type_for_character(string[character_index]);
            info.character_index = character_index;
            if (info.token_type != _replaceable_token_type_none)
            {
                if (replacement_list->full())
                {
                    success = false;
                    break;
                }
                replacement_list->push_back(info);
            }
        }
    }
    return success;
}

e_replaceable_token_type get_token_type_for_character(wchar_t character)
{
    e_replaceable_token_type token_type = _replaceable_token_type_none;
    switch (character)
    {
    case L'p':
        token_type = _replaceable_token_type_player;
        break;
    case L'n':
        token_type = _replaceable_token_type_number;
        break;
    case L't':
        token_type = _replaceable_token_type_team;
        break;
    case L's':
        token_type = _replaceable_token_type_timer;
        break;
    case L'o':
        token_type = _replaceable_token_type_object;
        break;
    }
    return token_type;
}

bool strings_have_same_replacement_tokens(utf8 const * string0, utf8 const * string1)
{
    c_static_stack<s_replacement_info, 2> replacement_list_a;
    c_static_stack<s_replacement_info, 2> replacement_list_b;
    c_static_wchar_string<128> string_a;
    c_static_wchar_string<128> string_b;
    string_a.set_utf8(string0);
    string_b.set_utf8(string1);
    bool valid_a = populate_replacement_list(string_a, &replacement_list_a);
    bool valid_b = populate_replacement_list(string_b, &replacement_list_b);
    bool identical = true;
    if (valid_a != valid_b)
    {
        identical = false;
    }
    else if (valid_a && valid_b)
    {
        if (replacement_list_a.count() != replacement_list_b.count())
        {
            identical = false;
        }
        else
        {
            for (long replacement_index = 0; replacement_index < replacement_list_a.count(); replacement_index++)
            {
                identical = identical && replacement_list_a[replacement_index].token_type == replacement_list_b[replacement_index].token_type;
            }
        }
    }
    return identical;
}
