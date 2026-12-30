/* ---------- headers */

#include "omaha\ai\actor_type_elite.h"

/* ---------- globals */

long charge_when_cornered_impulse_condition_flags = 0xFFF007E0L;
Behavior_impulse charge_when_cornered_impulse(91, charge_when_cornered_impulse_condition_flags, berserk_get_impulse);
