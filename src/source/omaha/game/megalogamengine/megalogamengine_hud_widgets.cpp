#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_hud_widgets.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_hud_widgets.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\chud\chud_megalo.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_megalogamengine_widget::initialize(e_megalo_widget_position position)
{
    m_position = position;
    m_player_visibility.set_all();
    m_label.initialize();
    m_value.initialize();
    m_meter_input.initialize();
    m_icon_index = NONE;
}

void c_megalogamengine_widget::build_interface_state(long player_index, long widget_index, s_megalogamengine_interface_state * interface_state) const
{
    if (m_player_visibility.test(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index)))
    {
        long widget_state_index = interface_state->widgets.push();
        s_megalogamengine_widget_interface_state * widget_state = interface_state->widgets.get(widget_state_index);
        widget_state->position = m_position;
        m_label.print_to_buffer(&widget_state->label);
        m_value.print_to_buffer(&widget_state->value);
        widget_state->meter_value = m_meter_input.get_theta();
        widget_state->icon_index = m_icon_index;
    }
}

void c_megalogamengine_widget::submit(long * const widget_counts) const
{
    assert_tag_debug_untracked_jul_11_2011(76, get_custom_game_engine_globals()->current_local_player==NONE);
    assert_tag_debug_untracked_jul_11_2011(77, get_custom_game_engine_globals()->current_target_player==NONE);
    assert_tag_debug_untracked_jul_11_2011(78, get_custom_game_engine_globals()->current_target_object==NONE);
    if (!m_player_visibility.is_clear())
    {
        for (e_output_user_index output_user_index = player_mapping_first_active_output_user(); output_user_index != k_output_user_none; output_user_index = player_mapping_next_active_output_user(output_user_index))
        {
            long player_index = player_mapping_get_player_by_output_user(output_user_index);
            if (player_index != NONE && m_player_visibility.test(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index)))
            {
                get_custom_game_engine_globals()->current_local_player = player_index;
                c_static_wchar_string<128> label;
                c_static_wchar_string<128> value;
                m_label.print_to_buffer(&label);
                m_value.print_to_buffer(&value);
                chud_submit_megalo_omni_widget(
                    output_user_index,
                    m_position,
                    widget_counts[m_position],
                    label,
                    value,
                    m_meter_input.m_type != _megalogamengine_hud_meter_input_type_none,
                    m_meter_input.get_theta(),
                    m_icon_index);
            }
        }
    }
    widget_counts[m_position]++;
    get_custom_game_engine_globals()->current_local_player = NONE;
}

void c_megalogamengine_widget::build_simulation_baseline(e_megalo_widget_position position)
{
    initialize(position);
}

bool c_megalogamengine_widget::build_simulation_update(c_megalogamengine_widget * baseline) const
{
    bool changed = false;
    changed = changed || m_player_visibility != baseline->m_player_visibility;
    changed = changed || m_label != baseline->m_label;
    changed = changed || m_value != baseline->m_value;
    changed = changed || m_meter_input != baseline->m_meter_input;
    changed = changed || m_icon_index != baseline->m_icon_index;
    baseline->m_position = m_position;
    baseline->m_player_visibility = m_player_visibility;
    baseline->m_label = m_label;
    baseline->m_value = m_value;
    baseline->m_meter_input = m_meter_input;
    baseline->m_icon_index = m_icon_index;
    return changed;
}

void c_megalogamengine_widget::apply_simulation_update(c_megalogamengine_widget const * update)
{
    m_position = update->m_position;
    m_player_visibility = update->m_player_visibility;
    m_label = update->m_label;
    m_value = update->m_value;
    m_meter_input = update->m_meter_input;
    m_icon_index = update->m_icon_index;
}

void c_megalogamengine_widget::encode(c_bitstream * packet) const
{
    packet->write_enum("position", m_position);
    packet->write_flags("player-visibility", m_player_visibility);
    m_label.encode(packet);
    m_value.encode(packet);
    m_meter_input.encode(packet);
    packet->write_index<64>("icon-index", m_icon_index);
}

void c_megalogamengine_widget::decode(c_bitstream * packet)
{
    packet->read_enum("position", &m_position);
    packet->read_flags("player-visibility", &m_player_visibility);
    m_label.decode(packet);
    m_value.decode(packet);
    m_meter_input.decode(packet);
    m_icon_index = packet->read_index<64>("icon-index");
}

void c_megalogamengine_hud_meter_input::initialize(void)
{
    memset(this, 0, sizeof(*this));
}

bool c_megalogamengine_hud_meter_input::operator==(c_megalogamengine_hud_meter_input const & other) const
{
    bool equal = m_type == other.m_type;
    if (equal)
    {
        switch (m_type)
        {
        case _megalogamengine_hud_meter_input_type_custom_variable:
            equal = m_value == other.m_value && m_maximum_value == other.m_maximum_value;
            break;
        case _megalogamengine_hud_meter_input_type_custom_timer:
            equal = m_timer == other.m_timer;
            break;
        }
    }
    return equal;
}

bool c_megalogamengine_hud_meter_input::operator!=(c_megalogamengine_hud_meter_input const & other) const
{
    return !(*this == other);
}

float c_megalogamengine_hud_meter_input::get_theta(void) const
{
    float theta = 0.0f;
    switch (m_type)
    {
    case _megalogamengine_hud_meter_input_type_custom_variable:
        {
            float maximum_value = static_cast<float>(m_maximum_value.evaluate());
            if (maximum_value > k_real_epsilon)
            {
                theta = static_cast<float>(m_value.evaluate()) / maximum_value;
            }
        }
        break;
    case _megalogamengine_hud_meter_input_type_custom_timer:
        if (m_timer.get_max_value_ticks() != 0)
        {
            c_game_engine_timer const * timer = m_timer.get_const_timer();
            if (timer)
            {
                theta = static_cast<float>(timer->get_ticks_left()) / static_cast<float>(m_timer.get_max_value_ticks());
            }
        }
        break;
    }
    return theta;
}

void c_megalogamengine_hud_meter_input::encode(c_bitstream * packet) const
{
    packet->write_enum("type", m_type);
    switch (m_type)
    {
    case _megalogamengine_hud_meter_input_type_custom_variable:
        m_value.encode(packet);
        m_maximum_value.encode(packet);
        break;
    case _megalogamengine_hud_meter_input_type_custom_timer:
        m_timer.encode(packet);
        break;
    }
}

void c_megalogamengine_hud_meter_input::decode(c_bitstream * packet)
{
    initialize();
    packet->read_enum("type", &m_type);
    switch (m_type)
    {
    case _megalogamengine_hud_meter_input_type_custom_variable:
        m_value.decode(packet);
        m_maximum_value.decode(packet);
        break;
    case _megalogamengine_hud_meter_input_type_custom_timer:
        m_timer.decode(packet);
        break;
    }
}
