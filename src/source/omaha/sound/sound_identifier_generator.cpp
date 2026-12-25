#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_identifier_generator.cpp"

/* ---------- headers */

#include "omaha\sound\sound_identifier_generator.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

enum
{
    k_number_of_sound_identifier_type_bits = 3,
    k_sound_identifier_type_shift = SHORT_BITS - k_number_of_sound_identifier_type_bits,
    k_sound_identifier_type_mask = FLAG_RANGE(k_sound_identifier_type_shift, SHORT_BITS - 1),
};

/* ---------- definitions */

/* ---------- prototypes */

unsigned short generate_sound_identifier_salt(e_sound_identifier_type type);

/* ---------- globals */

/* ---------- public code */

long create_sound_identifier(long datum_index, e_sound_identifier_type type)
{
    assert_tag_debug_untracked_jul_11_2011(30, datum_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(31, VALID_INDEX(type, k_number_of_sound_identifier_types));

    return datum_index | generate_sound_identifier_salt(type);
}

e_sound_identifier_type sound_identifier_get_type(long sound_identifier)
{
    return static_cast<e_sound_identifier_type>((sound_identifier & k_sound_identifier_type_mask) >> k_sound_identifier_type_shift);
}

long sound_identifier_get_datum_index(long sound_identifier, e_sound_identifier_type type)
{
    assert_tag_debug_untracked_jul_11_2011(44, sound_identifier_get_type(sound_identifier)==type);

    return sound_identifier & ~generate_sound_identifier_salt(type);
}

/* ---------- private code */

unsigned short generate_sound_identifier_salt(e_sound_identifier_type type)
{
    return static_cast<unsigned short>((type << k_sound_identifier_type_shift) & k_sound_identifier_type_mask);
}
