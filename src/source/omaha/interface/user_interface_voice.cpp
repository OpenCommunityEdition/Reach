/* ---------- headers */

#include "omaha\interface\user_interface_voice.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\players.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\online\voice.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool user_interface_voice_is_squad(void)
{
    return voice_get_session() == _voice_session_squad;
}

e_voice_session voice_get_session(void)
{
    return _voice_session_none;
}

bool user_interface_voice_is_posse(void)
{
    return voice_get_session() == _voice_session_posse;
}

bool user_interface_voice_is_group(void)
{
    return voice_get_session() == _voice_session_group;
}

bool user_interface_voice_player_away_in_private_chat(s_user_interface_session_player_index const * player_index)
{
    bool result = false;
    if (!user_interface_session_player_matches_voice_session(player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_player_away_in_private_chat: voice session %d does not match player session %d",
            voice_get_session(),
            player_index->session_type);
    }
    else
    {
        result = voice_player_away_in_private_chat(player_index->absolute_player_index);
    }
    return result;
}

bool voice_player_away_in_private_chat(long player_index)
{
    return false;
}

bool user_interface_voice_player_has_voice(s_user_interface_session_player_index const * player_index)
{
    bool result = false;
    if (!user_interface_session_player_matches_voice_session(player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_player_has_voice: voice session %d does not match player session %d",
            voice_get_session(),
            player_index->session_type);
    }
    else
    {
        result = voice_player_has_voice(player_index->absolute_player_index);
    }
    return result;
}

bool voice_player_has_voice(long player_index)
{
    return false;
}

bool user_interface_voice_lifecycle_allows_any_local_player_to_communicate_with_player(s_user_interface_session_player_index const * player_index)
{
    bool result = false;
    if (!user_interface_session_player_matches_voice_session(player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice: user_interface_voice_lifecycle_allows_any_local_player_to_communicate_with_player() voice session %d does not match player session %d",
            voice_get_session(),
            player_index->session_type);
    }
    else
    {
        result = voice_lifecycle_allows_any_local_player_to_communicate_with_player(player_index->absolute_player_index);
    }
    return result;
}

bool voice_lifecycle_allows_any_local_player_to_communicate_with_player(long player_index)
{
    return false;
}

bool user_interface_voice_lifecycle_allows_controller_to_communicate_with_player(e_controller_index controller_index, s_user_interface_session_player_index const * player_index)
{
    bool result = false;
    if (!user_interface_session_player_matches_voice_session(player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_lifecycle_allows_controller_to_communicate_with_player: voice session %d does not match player session %d",
            voice_get_session(),
            player_index->session_type);
    }
    else
    {
        result = voice_lifecycle_allows_controller_to_communicate_with_player(controller_index, player_index->absolute_player_index);
    }
    return result;
}

bool voice_lifecycle_allows_controller_to_communicate_with_player(e_controller_index controller_index, long player_index)
{
    return false;
}

bool user_interface_voice_player_is_talking(s_user_interface_session_player_index const * player_index)
{
    bool result = false;
    if (!user_interface_session_player_matches_voice_session(player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_player_is_talking: voice session %d does not match player session %d",
            voice_get_session(),
            player_index->session_type);
    }
    else
    {
        result = voice_player_is_talking(player_index->absolute_player_index);
    }
    return result;
}

bool user_interface_voice_any_local_player_muting(s_user_interface_session_player_index const * player_index)
{
    bool result = false;
    if (!user_interface_session_player_matches_voice_session(player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_any_local_player_muting: voice session %d does not match player session %d",
            voice_get_session(),
            player_index->session_type);
    }
    else
    {
        result = voice_any_local_player_muting(player_index->absolute_player_index);
    }
    return result;
}

bool voice_any_local_player_muting(long player_index)
{
    return false;
}

bool user_interface_voice_get_controller_player_index(e_controller_index controller_index, s_user_interface_session_player_index * player_index_out)
{
    bool success = false;
    long player_index = voice_get_controller_player_index(controller_index);
    if (player_index != NONE)
    {
        build_user_interface_session_player_from_voice(player_index, player_index_out);
        success = true;
    }
    return success;
}

long voice_get_controller_player_index(e_controller_index controller_index)
{
    return NONE;
}

bool user_interface_voice_get_mute(s_user_interface_session_player_index const * source_player_index, s_user_interface_session_player_index const * dest_player_index)
{
    bool result = false;
    if (!user_interface_session_player_matches_voice_session(source_player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_get_mute: voice session %d does not match source player session %d",
            voice_get_session(),
            source_player_index->session_type);
    }
    else if (!user_interface_session_player_matches_voice_session(dest_player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_get_mute: voice session %d does not match dest player session %d",
            voice_get_session(),
            dest_player_index->session_type);
    }
    else
    {
        result = voice_get_mute(source_player_index->absolute_player_index, dest_player_index->absolute_player_index);
    }
    return result;
}

bool voice_get_mute(long source_player_index, long dest_player_index)
{
    return false;
}

bool user_interface_voice_get_voluntary_mute_mask(s_user_interface_session_player_index const * player_index, c_flags<long, unsigned long, 16> * mute_mask_out)
{
    bool result = false;
    if (!user_interface_session_player_matches_voice_session(player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_get_mute_mask: voice session %d does not match source player session %d",
            voice_get_session(),
            player_index->session_type);
    }
    else
    {
        *mute_mask_out = voice_get_player_voluntary_mute_mask(player_index->absolute_player_index);
        result = true;
    }
    return result;
}

c_flags<long, unsigned long, 16> voice_get_player_voluntary_mute_mask(long player_index)
{
    c_flags<long, unsigned long, 16> mute_mask(0);
    return mute_mask;
}

bool user_interface_voice_get_local_mute_through_guide(s_user_interface_session_player_index const * source_player_index, s_user_interface_session_player_index const * dest_player_index)
{
    bool result = false;
    if (!user_interface_session_player_matches_voice_session(source_player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_get_local_mute_through_guide: voice session %d does not match source player session %d",
            voice_get_session(),
            source_player_index->session_type);
    }
    else if (!user_interface_session_player_matches_voice_session(dest_player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_get_local_mute_through_guide: voice session %d does not match dest player session %d",
            voice_get_session(),
            dest_player_index->session_type);
    }
    else
    {
        result = voice_get_local_mute_through_guide(source_player_index->absolute_player_index, dest_player_index->absolute_player_index);
    }
    return result;
}

bool voice_get_local_mute_through_guide(long source_player_index, long dest_player_index)
{
    return false;
}

void user_interface_voice_set_mute(s_user_interface_session_player_index const * source_player_index, s_user_interface_session_player_index const * dest_player_index, bool mute)
{
    if (!user_interface_session_player_matches_voice_session(source_player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_set_mute: voice session %d does not match source player session %d",
            voice_get_session(),
            source_player_index->session_type);
    }
    else if (!user_interface_session_player_matches_voice_session(dest_player_index))
    {
        generate_event(
            _event_warning,
            "networking:user_interface_voice:user_interface_voice_set_mute: voice session %d does not match dest player session %d",
            voice_get_session(),
            dest_player_index->session_type);
    }
    else
    {
        voice_set_mute(source_player_index->absolute_player_index, dest_player_index->absolute_player_index, mute);
    }
}

e_user_interface_voice_state user_interface_voice_get_player_state(e_controller_index controller_index, s_user_interface_session_player_index const * session_player_index)
{
#line 273 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_voice.cpp"
    assert(session_player_index);
    e_user_interface_voice_state voice_state = _user_interface_voice_state_none;
    if (user_interface_voice_is_squad() || user_interface_voice_is_group() || user_interface_voice_is_posse())
    {
        bool can_communicate = false;
        if (controller_index == k_any_controller && user_interface_voice_lifecycle_allows_any_local_player_to_communicate_with_player(session_player_index))
        {
            can_communicate = true;
        }
        else if (VALID_CONTROLLER(controller_index) && user_interface_voice_lifecycle_allows_controller_to_communicate_with_player(controller_index, session_player_index))
        {
            can_communicate = true;
        }

        if (can_communicate)
        {
            if (user_interface_voice_player_away_in_private_chat(session_player_index))
            {
                voice_state = _user_interface_voice_state_away_in_private_chat;
            }
            if (user_interface_voice_player_has_voice(session_player_index) && voice_state == _user_interface_voice_state_none)
            {
                voice_state = user_interface_voice_player_is_talking(session_player_index)
                    ? _user_interface_voice_state_speaking
                    : _user_interface_voice_state_quiet;
            }
        }

        if (controller_index == k_any_controller && user_interface_voice_any_local_player_muting(session_player_index))
        {
            voice_state = _user_interface_voice_state_muted;
        }
        else if (VALID_CONTROLLER(controller_index))
        {
            s_user_interface_session_player_index local_player_index;
            if (user_interface_voice_get_controller_player_index(controller_index, &local_player_index) &&
                user_interface_voice_get_mute(&local_player_index, session_player_index))
            {
                voice_state = _user_interface_voice_state_muted;
            }
        }
    }
    return voice_state;
}

bool user_interface_session_player_matches_voice_session(s_user_interface_session_player_index const * player_index)
{
    e_voice_session session = voice_get_session();
    bool result = false;
#line 341 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_voice.cpp"
    assert(player_index);
#line 342 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_voice.cpp"
    assert(player_index->session_type != k_life_cycle_session_type_none);
    switch (session)
    {
    case _voice_session_squad:
        result = (player_index->session_type == _life_cycle_session_type_squad);
        break;
    case _voice_session_posse:
        result = (player_index->session_type == _life_cycle_session_type_posse);
        break;
    case _voice_session_group:
        result = (player_index->session_type == _life_cycle_session_type_group);
        break;
    }
    return result;
}

void build_user_interface_session_player_from_voice(long absolute_player_index, s_user_interface_session_player_index * player_index_out)
{
    e_voice_session voice_session = voice_get_session();
#line 366 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_voice.cpp"
    assert(player_index_out);
#line 367 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_voice.cpp"
    assert(VALID_INDEX(absolute_player_index, k_network_maximum_players_per_session));
    switch (voice_session)
    {
    case _voice_session_squad:
        player_index_out->session_type = _life_cycle_session_type_squad;
        break;
    case _voice_session_posse:
        player_index_out->session_type = _life_cycle_session_type_posse;
        break;
    case _voice_session_group:
        player_index_out->session_type = _life_cycle_session_type_group;
        break;
    }
    player_index_out->absolute_player_index = absolute_player_index;
}

e_ringspeak_bitmap_frame user_interface_get_ringspeak_bitmap_frame(e_controller_index controller_index, e_user_interface_voice_state voice_state)
{
    e_ringspeak_bitmap_frame result = _ringspeak_bitmap_frame_none;
    if (voice_state == _user_interface_voice_state_speaking)
    {
        result = _ringspeak_bitmap_frame_speaking;
    }
    else if (voice_state == _user_interface_voice_state_away_in_private_chat)
    {
        result = _ringspeak_bitmap_frame_away_in_private_chat;
    }
    else if (controller_index != k_no_controller)
    {
        result = static_cast<e_ringspeak_bitmap_frame>(controller_index);
    }
    else if (voice_state == _user_interface_voice_state_quiet)
    {
        result = _ringspeak_bitmap_frame_quiet;
    }
    else if (voice_state == _user_interface_voice_state_muted)
    {
        result = _ringspeak_bitmap_frame_muted;
    }
    return result;
}

/* ---------- private code */
