/* ---------- headers */

#include "networkinglib\voice_shared_definitions.h"

#include "omaha\game\player_configuration.h"
#include "omaha\memory\bitstream.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void s_player_voice_settings::encode(c_bitstream * packet) const
{
    packet->write_flags("mute_mask", mute_mask);
    packet->write_flags("voluntary_mute_mask", voluntary_mute_mask);
    packet->write_flags("voice_player_flags", voice_player_flags);
    if (voice_player_flags.test(_voice_player_flag_has_guest_sponsor))
    {
        packet->write_index<16>("guest_sponsor_player_index", guest_sponsor_player_index);
    }
}

void s_player_voice_settings::decode(c_bitstream * packet)
{
    packet->read_flags("mute_mask", &mute_mask);
    packet->read_flags("voluntary_mute_mask", &voluntary_mute_mask);
    packet->read_flags("voice_player_flags", &voice_player_flags);
    if (voice_player_flags.test(_voice_player_flag_has_guest_sponsor))
    {
        guest_sponsor_player_index = packet->read_index<16>("guest_sponsor_player_index");
    }
}

/* ---------- private code */
