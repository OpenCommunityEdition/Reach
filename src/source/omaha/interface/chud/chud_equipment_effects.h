#pragma once
#ifndef __CHUD_EQUIPMENT_EFFECTS_H__
#define __CHUD_EQUIPMENT_EFFECTS_H__

#include "omaha\math\real_math.h"

class c_chud_equipment_effect_manager
{
public:
    enum
    {
        k_max_noisemaker_zones = 8
    };

    static c_chud_equipment_effect_manager * get(void);
    bool noisemaker_zone_is_active(long zone_index, real_point3d const * origin, bool ignore_radius);
    bool noisemaker_zone_should_affect_player(long zone_index, long player_index);
    long noisemaker_zone_get_blip_count(long zone_index);
    void noisemaker_zone_calculate_blip(long zone_index, long blip_index, real_point3d * position);
};

#endif
