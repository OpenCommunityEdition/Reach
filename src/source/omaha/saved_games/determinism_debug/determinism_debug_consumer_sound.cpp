#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\determinism_debug\\determinism_debug_consumer_sound.cpp"

/* ---------- headers */

#include "omaha\saved_games\determinism_debug\determinism_debug_consumer_sound.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

unsigned long c_game_state_consumer_game_sound_scripted_impulses::get_deterministic_item_checksum(unsigned long checksum, long item_index, void const * game_state_base_address)
{
    s_game_sound_impulse_datum const * impulse_datum = static_cast<s_game_sound_impulse_datum const *>(game_state_base_address);
    s_game_sound_impulse_datum datum_to_checksum;

    assert_tag_debug_untracked_jul_11_2011(23, game_state_base_address);

    impulse_datum += item_index;
    datum_to_checksum = *impulse_datum;
    datum_to_checksum.sound_impulse_index = NONE;
    datum_to_checksum.attached_to_object_index = NONE;
    datum_to_checksum.fake_cinematic_lipsync = false;
    datum_to_checksum.pad = 0;

    checksum = fast_checksum(checksum, &datum_to_checksum);
    return checksum;
}

void c_game_state_consumer_game_sound_scripted_impulses::get_deterministic_item_data(long item_index, void const * game_state_base_address, void * data_out, long max_size, long * size_out)
{
    c_game_state_consumer_generic<s_game_sound_impulse_datum, 32>::get_deterministic_item_data(item_index, game_state_base_address, data_out, max_size, size_out);

    s_game_sound_impulse_datum * impulse_datum = static_cast<s_game_sound_impulse_datum *>(data_out);
    impulse_datum->sound_impulse_index = NONE;
    impulse_datum->attached_to_object_index = NONE;
    impulse_datum->fake_cinematic_lipsync = false;
    impulse_datum->pad = 0;
}

/* ---------- private code */

/* ---------- reverse engineering */
