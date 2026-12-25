#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_user_messaging.cpp"

/* ---------- headers */

#include "omaha\networking\logic\network_user_messaging.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\logic\storage\network_storage_files.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"

#include <string.h>
#include <time.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_network_user_messaging_globals g_network_user_messaging_globals;

/* ---------- public code */

bool network_user_messaging_initialize(void)
{
    memset(&g_network_user_messaging_globals, 0, sizeof(g_network_user_messaging_globals));
    return true;
}

bool network_user_messaging_notify_user_file_updated(unsigned __int64 player_xuid, bool file_found)
{
    bool success = true;
    e_controller_index controller_index = get_controller_index_from_xuid(player_xuid);
    if (controller_index != k_no_controller)
    {
        if (!file_found)
        {
            generate_event(_event_message, "user_messaging:network_user_messaging_notify_user_file_updated: user file not found for controller %I64d / %d", player_xuid, controller_index);
        }
        else if (file_found)
        {
            char const * buffer = NULL;
            long buffer_length = 0;
            s_files_user_messaging const * user_messaging = NULL;

            {
                s_network_storage_user_files * user_files = network_storage_files_get_user_files(player_xuid);
                assert_tag_debug_untracked_jul_11_2011(67, user_files);
                buffer = reinterpret_cast<char const *>(user_files->user_file.get(&buffer_length));
                assert_tag_debug_untracked_jul_11_2011(71, buffer);
                assert_tag_debug_untracked_jul_11_2011(72, buffer_length > 0);

                bool byte_swapped = false;
                if (network_blf_verify_start_of_file(buffer, buffer_length, &byte_swapped, NULL))
                {
                    long chunk_size_including_header = 0;
                    char const * chunk = NULL;
                    if (network_blf_find_chunk(buffer, buffer_length, byte_swapped, k_user_messaging_chunk_type, k_user_messaging_chunk_major_version, &chunk_size_including_header, &chunk, NULL, NULL, NULL))
                    {
                        assert_tag_debug_untracked_jul_11_2011(100, chunk_size_including_header==sizeof(s_files_user_messaging));
                        user_messaging = reinterpret_cast<s_files_user_messaging const *>(chunk - sizeof(s_blf_header));
                    }
                }
            }

            if (user_messaging)
            {
                memcpy(&g_network_user_messaging_globals.user_messaging[controller_index], user_messaging, sizeof(s_files_user_messaging));
                g_network_user_messaging_globals.user_messaging[controller_index].player_xuid = player_xuid;
            }
        }
    }
    return success;
}

long network_user_messaging_get_per_user_nag_message_index(e_controller_index controller_index)
{
    long nag_message_index = NONE;
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller && controller->is_signed_in_to_live())
        {
            unsigned __int64 player_xuid = controller->get_player_xuid();
            s_network_user_messaging_data messaging_data = g_network_user_messaging_globals.user_messaging[controller_index];
            if (messaging_data.player_xuid == player_xuid)
            {
                __time64_t current_time = 0;
                _time64(&current_time);
                if (static_cast<unsigned __int64>(current_time) < messaging_data.file.nag_message_expiration_time)
                {
                    nag_message_index = messaging_data.file.nag_message_index;
                }
            }
        }
    }
    return nag_message_index;
}

/* ---------- private code */
