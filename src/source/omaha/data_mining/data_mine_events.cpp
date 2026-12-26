#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\data_mining\\data_mine_events.cpp"

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\data_mining\data_mine_events.h"
#include "omaha\data_mining\data_mine_management.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void datamine_event_handler(enum e_event_level level, char const * context, char const * format, char * arg_list)
{
    assert_tag_debug_untracked_jul_11_2011(22, format);

    if (data_mine_enabled() && strncmp(format, "", 1) != 0)
    {
        c_static_string<512> format_str(format);
        c_static_string<32> categories[16];
        c_network_session * session = NULL;
        long number_of_categories = 0;
        long start_offset = 0;
        long stop_index = format_str.index_of(" ");

        if (stop_index == NONE)
        {
            stop_index = format_str.length();
        }

        while (number_of_categories < 16)
        {
            long colon_offset = format_str.next_index_of(":", start_offset);
            if (colon_offset != NONE && colon_offset < stop_index)
            {
                c_static_string<512> current_category;
                format_str.substring(start_offset, colon_offset - start_offset, &current_category);
                categories[number_of_categories].set(current_category.get_string());
                number_of_categories++;
                start_offset = colon_offset + 1;
            }
            else
            {
                break;
            }
        }

        if (number_of_categories == 0)
        {
            categories[number_of_categories++].set("uncategorized");
        }

        {
            c_datamine data_mine(level, format_str.get_string(), 0);
            long index;
            for (index = 0; index < number_of_categories; index++)
            {
                data_mine.additional_category(categories[index].get_string());
            }

            __int64 squad_session_id = 0;
            unsigned long squad_ts = 0;
            __int64 target_uid = 0;
            unsigned long target_session_time = 0;
            __int64 grp_id = 0;
            unsigned long grp_timestamp = 0;

            if (network_life_cycle_in_squad_session(&session) &&
                session != NULL &&
                session->get_session_id(NULL) &&
                session->time_exists())
            {
                session->get_session_id(reinterpret_cast<s_transport_secure_identifier *>(&squad_session_id));
                squad_ts = session->time_get();
            }

            if (network_life_cycle_in_target_session(&session) &&
                session != NULL &&
                session->get_session_id(NULL) &&
                session->time_exists())
            {
                session->get_session_id(reinterpret_cast<s_transport_secure_identifier *>(&target_uid));
                target_session_time = session->time_get();
            }

            if (network_life_cycle_in_group_session(&session) &&
                session != NULL &&
                session->get_session_id(NULL) &&
                session->time_exists())
            {
                session->get_session_id(reinterpret_cast<s_transport_secure_identifier *>(&grp_id));
                grp_timestamp = session->time_get();
            }

            data_mine.add_int64("squad session id", squad_session_id);
            data_mine.add_long("squad session timestamp", squad_ts);
            data_mine.add_int64("target session id", target_uid);
            data_mine.add_long("target session timestamp", target_session_time);
            data_mine.add_int64("group session id", grp_id);
            data_mine.add_long("group session timestamp", grp_timestamp);
            data_mine.add_string("context", context);
            data_mine.add_args(format, arg_list);
        }
    }
}

/* ---------- private code */
