/* ---------- headers */

#include "interfacelib\cui_emblem_info_property.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool emblem_info_property_can_convert_from(enum e_cui_property_type type)
{
    return false;
}

bool emblem_info_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination)
{
    return false;
}

bool emblem_info_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length)
{
    return false;
}

/* ---------- private code */
