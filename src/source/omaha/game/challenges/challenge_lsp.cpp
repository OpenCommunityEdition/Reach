#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\challenges\\challenge_lsp.cpp"

/* ---------- headers */

#include "omaha\game\challenges\challenge_lsp.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\logic\storage\network_storage_files.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool challenges_notify_user_user_file_updated(unsigned __int64 player_xuid, bool file_found)
{
    bool success = true;
    e_controller_index controller_index = get_controller_index_from_xuid(player_xuid);
    if (controller_index != k_no_controller)
    {
        if (!file_found)
        {
            generate_event(_event_message, "challenges:challenges_notify_user_user_file_updated: user file not found for controller %I64d / %d", player_xuid, controller_index);
        }
        else if (file_found)
        {
            char const * buffer = NULL;
            long buffer_length = 0;
            s_challenge_progress_chunk const * challenge_progress_chunk = NULL;

            {
                s_network_storage_user_files * user_files = network_storage_files_get_user_files(player_xuid);
                assert_tag_debug_untracked_jul_11_2011(51, user_files);
                buffer = reinterpret_cast<char const *>(user_files->user_file.get(&buffer_length));
                assert_tag_debug_untracked_jul_11_2011(55, buffer);
                assert_tag_debug_untracked_jul_11_2011(56, buffer_length > 0);

                bool byte_swapped = false;
                if (network_blf_verify_start_of_file(buffer, buffer_length, &byte_swapped, NULL))
                {
                    long chunk_size = 0;
                    char const * chunk = NULL;
                    if (network_blf_find_chunk(buffer, buffer_length, byte_swapped, s_challenge_progress_chunk::k_chunk_type, s_challenge_progress_chunk::k_version_major, &chunk_size, &chunk, NULL, NULL, NULL))
                    {
                        assert_tag_debug_untracked_jul_11_2011(84, chunk_size==sizeof(s_challenge_progress_chunk));
                        generate_event(_event_message, "challenges:challenges_notify_user_user_file_updated: Got challenge progress chunk in user file for controller %d.", controller_index);
                        challenge_progress_chunk = reinterpret_cast<s_challenge_progress_chunk const *>(chunk - sizeof(s_blf_header));
                    }
                }
            }

            if (challenge_progress_chunk)
            {
                challenges_inject_controller_progress(controller_index, challenge_progress_chunk);
            }
        }

        challenges_notify_user_file_received(controller_index);
    }
    return success;
}

/* ---------- private code */
