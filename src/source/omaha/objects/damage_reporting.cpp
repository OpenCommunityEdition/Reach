/* ---------- headers */

#include "omaha\objects\damage_reporting.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\tag_files\tag_group_series.h"

#include <stdio.h>

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\damage_reporting.cpp"

/* ---------- globals */

char const * g_global_damage_reporting_enum_strings[k_damage_reporting_type_count] =
{
    "unknown",
    "teh guardians",
    "scripting",
    "ai suicide",
    "magnum pistol",
    "assault rifle",
    "marksman rifle",
    "shotgun",
    "sniper rifle",
    "rocket launcher",
    "spartan laser",
    "frag grenade",
    "grenade launcher",
    "plasma pistol",
    "needler",
    "plasma rifle",
    "plasma repeater",
    "needle rifle",
    "spike rifle",
    "plasma launcher",
    "gravity hammer",
    "energy sword",
    "plasma grenade",
    "plasma shot",
    "ghost",
    "revenant driver",
    "revenant gunner",
    "wraith",
    "wraith anti-infantry",
    "banshee",
    "banshee bomb",
    "seraph",
    "mongoose",
    "warthog driver",
    "warthog gunner",
    "warthog gunner gauss",
    "warthog gunner rocket",
    "scorpion",
    "scorpion gunner",
    "falcon driver",
    "falcon gunner",
    "falling damage",
    "generic collision damage",
    "generic melee damage",
    "generic explosion",
    "birthday party explosion",
    "flag melee damage",
    "bomb melee damage",
    "bomb explosion damage",
    "ball melee damage",
    "teleporter",
    "transfer damage",
    "armor lock crush",
    "airstrike",
    "human turret",
    "plasma cannon",
    "plasma mortar",
    "plasma turret",
    "shade turret",
    "excavator",
    "smg",
    "battle rifle",
    "carbine",
    "beam rifle",
    "flak cannon",
    "missile launcher{missle launcher}",
    "brute shot",
    "flame thrower",
    "sentinal gun",
    "claymore grenade",
    "firebomb grenade",
    "elephant turret",
    "spectre driver",
    "spectre gunner",
    "tank",
    "chopper",
    "hornet",
    "mantis",
    "mauler",
    "sentinel beam",
    "sentinel rpg",
    "prox-mine",
};

s_string_list_definition global_damage_reporting_enum_definition =
{
    "global_damage_reporting_enum_definition",
    k_damage_reporting_type_count,
    g_global_damage_reporting_enum_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 119 }
};

extern long const g_damage_reporting_type_string_list[k_damage_reporting_type_count] =
{
    0x138, // unknown
    0x40F, // teh guardians
    0x410, // scripting
    0x411, // ai suicide
    0x412, // magnum pistol
    0x413, // assault rifle
    0x414, // marksman rifle
    0x415, // shotgun
    0x416, // sniper rifle
    0x417, // rocket launcher
    0x418, // spartan laser
    0x419, // frag grenade
    0x41A, // grenade launcher
    0x41B, // plasma pistol
    0x41C, // needler
    0x41D, // plasma rifle
    0x41E, // plasma repeater
    0x41F, // needle rifle
    0x420, // spike rifle
    0x421, // plasma launcher
    0x422, // gravity hammer
    0x423, // energy sword
    0x424, // plasma grenade
    0x425, // plasma shot
    0x34F, // ghost
    0x426, // revenant driver
    0x427, // revenant gunner
    0x352, // wraith
    0x428, // wraith anti-infantry
    0x355, // banshee
    0x460, // banshee bomb
    0x35D, // seraph
    0x35A, // mongoose
    0x429, // warthog driver
    0x42A, // warthog gunner
    0x45E, // warthog gunner gauss
    0x45F, // warthog gunner rocket
    0x34E, // scorpion
    0x42B, // scorpion gunner
    0x42C, // falcon driver
    0x42D, // falcon gunner
    0x42E, // falling damage
    0x42F, // generic collision damage
    0x00A, // generic melee damage
    0x430, // generic explosion
    0x431, // birthday party explosion
    0x432, // flag melee damage
    0x433, // bomb melee damage
    0x434, // bomb explosion damage
    0x435, // ball melee damage
    0x436, // teleporter
    0x437, // transfer damage
    0x438, // armor lock crush
    0x439, // airstrike
    0x43A, // human turret
    0x43B, // plasma cannon
    0x43C, // plasma mortar
    0x43D, // plasma turret
    0x43E, // shade turret
    0x43F, // excavator
    0x440, // smg
    0x441, // battle rifle
    0x442, // carbine
    0x443, // beam rifle
    0x444, // flak cannon
    0x445, // missile launcher{missle launcher}
    0x446, // brute shot
    0x447, // flame thrower
    0x448, // sentinal gun
    0x449, // claymore grenade
    0x44A, // firebomb grenade
    0x44B, // elephant turret
    0x44C, // spectre driver
    0x44D, // spectre gunner
    0x44E, // tank
    0x358, // chopper
    0x357, // hornet
    0x44F, // mantis
    0x359, // mauler
    0x450, // sentinel beam
    0x451, // sentinel rpg
    0x452, // prox-mine
};

extern e_damage_reporting_breakdown_type const g_damage_reporting_breakdown_types[k_damage_reporting_type_count] =
{
    _damage_reporting_breakdown_type_none, // unknown
    _damage_reporting_breakdown_type_none, // teh guardians
    _damage_reporting_breakdown_type_none, // scripting
    _damage_reporting_breakdown_type_none, // ai suicide
    _damage_reporting_breakdown_type_weapon, // magnum pistol
    _damage_reporting_breakdown_type_weapon, // assault rifle
    _damage_reporting_breakdown_type_weapon, // marksman rifle
    _damage_reporting_breakdown_type_weapon, // shotgun
    _damage_reporting_breakdown_type_weapon, // sniper rifle
    _damage_reporting_breakdown_type_weapon, // rocket launcher
    _damage_reporting_breakdown_type_weapon, // spartan laser
    _damage_reporting_breakdown_type_grenade, // frag grenade
    _damage_reporting_breakdown_type_weapon, // grenade launcher
    _damage_reporting_breakdown_type_weapon, // plasma pistol
    _damage_reporting_breakdown_type_weapon, // needler
    _damage_reporting_breakdown_type_weapon, // plasma rifle
    _damage_reporting_breakdown_type_weapon, // plasma repeater
    _damage_reporting_breakdown_type_weapon, // needle rifle
    _damage_reporting_breakdown_type_weapon, // spike rifle
    _damage_reporting_breakdown_type_weapon, // plasma launcher
    _damage_reporting_breakdown_type_melee, // gravity hammer
    _damage_reporting_breakdown_type_melee, // energy sword
    _damage_reporting_breakdown_type_grenade, // plasma grenade
    _damage_reporting_breakdown_type_weapon, // plasma shot
    _damage_reporting_breakdown_type_vehicle, // ghost
    _damage_reporting_breakdown_type_vehicle, // revenant driver
    _damage_reporting_breakdown_type_vehicle, // revenant gunner
    _damage_reporting_breakdown_type_vehicle, // wraith
    _damage_reporting_breakdown_type_vehicle, // wraith anti-infantry
    _damage_reporting_breakdown_type_vehicle, // banshee
    _damage_reporting_breakdown_type_vehicle, // banshee bomb
    _damage_reporting_breakdown_type_vehicle, // seraph
    _damage_reporting_breakdown_type_vehicle, // mongoose
    _damage_reporting_breakdown_type_vehicle, // warthog driver
    _damage_reporting_breakdown_type_vehicle, // warthog gunner
    _damage_reporting_breakdown_type_vehicle, // warthog gunner gauss
    _damage_reporting_breakdown_type_vehicle, // warthog gunner rocket
    _damage_reporting_breakdown_type_vehicle, // scorpion
    _damage_reporting_breakdown_type_vehicle, // scorpion gunner
    _damage_reporting_breakdown_type_vehicle, // falcon driver
    _damage_reporting_breakdown_type_vehicle, // falcon gunner
    _damage_reporting_breakdown_type_none, // falling damage
    _damage_reporting_breakdown_type_none, // generic collision damage
    _damage_reporting_breakdown_type_melee, // generic melee damage
    _damage_reporting_breakdown_type_none, // generic explosion
    _damage_reporting_breakdown_type_none, // birthday party explosion
    _damage_reporting_breakdown_type_melee, // flag melee damage
    _damage_reporting_breakdown_type_melee, // bomb melee damage
    _damage_reporting_breakdown_type_none, // bomb explosion damage
    _damage_reporting_breakdown_type_melee, // ball melee damage
    _damage_reporting_breakdown_type_none, // teleporter
    _damage_reporting_breakdown_type_none, // transfer damage
    _damage_reporting_breakdown_type_none, // armor lock crush
    _damage_reporting_breakdown_type_none, // airstrike
    _damage_reporting_breakdown_type_weapon, // human turret
    _damage_reporting_breakdown_type_weapon, // plasma cannon
    _damage_reporting_breakdown_type_weapon, // plasma mortar
    _damage_reporting_breakdown_type_weapon, // plasma turret
    _damage_reporting_breakdown_type_weapon, // shade turret
    _damage_reporting_breakdown_type_weapon, // excavator
    _damage_reporting_breakdown_type_weapon, // smg
    _damage_reporting_breakdown_type_weapon, // battle rifle
    _damage_reporting_breakdown_type_weapon, // carbine
    _damage_reporting_breakdown_type_weapon, // beam rifle
    _damage_reporting_breakdown_type_weapon, // flak cannon
    _damage_reporting_breakdown_type_weapon, // missile launcher{missle launcher}
    _damage_reporting_breakdown_type_weapon, // brute shot
    _damage_reporting_breakdown_type_weapon, // flame thrower
    _damage_reporting_breakdown_type_weapon, // sentinal gun
    _damage_reporting_breakdown_type_grenade, // claymore grenade
    _damage_reporting_breakdown_type_grenade, // firebomb grenade
    _damage_reporting_breakdown_type_weapon, // elephant turret
    _damage_reporting_breakdown_type_vehicle, // spectre driver
    _damage_reporting_breakdown_type_vehicle, // spectre gunner
    _damage_reporting_breakdown_type_vehicle, // tank
    _damage_reporting_breakdown_type_vehicle, // chopper
    _damage_reporting_breakdown_type_vehicle, // hornet
    _damage_reporting_breakdown_type_vehicle, // mantis
    _damage_reporting_breakdown_type_vehicle, // mauler
    _damage_reporting_breakdown_type_weapon, // sentinel beam
    _damage_reporting_breakdown_type_weapon, // sentinel rpg
    _damage_reporting_breakdown_type_none, // prox-mine
};

/* ---------- public code */

e_damage_reporting_breakdown_type damage_reporting_get_breakdown_type(e_damage_reporting_type damage_reporting_type)
{
    e_damage_reporting_breakdown_type breakdown_type = _damage_reporting_breakdown_type_none;
    if (VALID_INDEX(damage_reporting_type, k_damage_reporting_type_count))
    {
        breakdown_type = g_damage_reporting_breakdown_types[damage_reporting_type];
    }
    return breakdown_type;
}

void damage_reporting_get_description(s_damage_reporting_info const & damage_reporting_info, char * buffer, long buffer_size)
{
    char const * modifier_strings[k_damage_reporting_modifier_count] =
    {
        "",
        " (headshot)",
        " (silent melee or attached damage)",
        " (collision damage)",
        " (attached damage)",
        " (fancy assassination)"
    };

    assert_tag_debug_untracked_jul_11_2011(364, VALID_INDEX(damage_reporting_info.type, k_damage_reporting_type_count));
    assert_tag_debug_untracked_jul_11_2011(365, VALID_INDEX(damage_reporting_info.modifier, k_damage_reporting_modifier_count));

    sprintf_s(buffer, buffer_size, "%s %s", g_global_damage_reporting_enum_strings[damage_reporting_info.type], modifier_strings[damage_reporting_info.modifier]);
}
