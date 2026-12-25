#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_files.cpp"

/* ---------- headers */

#include "omaha\networking\online\online_files.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\online\files\online_file_transfer_manager.h"
#include "omaha\networking\online\files\online_file_transfer_tracker.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\toolbox\file_helpers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_shared_files_enable = true;

/* ---------- public code */

void online_files_initialize(void)
{
    online_file_transfer_tracker_initialize();
}

void online_files_dispose(void)
{
    online_file_transfer_tracker_dispose();
}

void online_files_update(void)
{
    online_file_transfer_tracker_update();
    online_file_transfer_manager_update();
}

void online_files_memory_initialize(e_map_memory_configuration configuration)
{
    if (map_memory_configuration_is_main_menu(configuration))
    {
        online_file_transfer_tracker_start();
    }
    online_file_transfer_manager_memory_initialize(configuration);
}

void online_files_memory_dispose(void)
{
    online_file_transfer_tracker_stop();
    online_file_transfer_manager_memory_dispose();
}

void online_files_start(void)
{
    online_file_transfer_manager_start();
}

void online_files_stop(void)
{
    online_file_transfer_manager_stop();
}

void online_files_set_upstream_quota(long bytes_per_second)
{
    online_file_transfer_manager_set_upstream_quota(bytes_per_second);
}

bool online_files_processing_system_transfers(void)
{
    return online_file_transfer_manager_processing_system_transfers();
}

bool online_files_create_system_upload(char const * filename, s_content_item_metadata const * metadata, unsigned __int64 share_id)
{
    c_online_file_transfer_tracker * tracker = online_file_transfer_tracker_get();
    bool result = false;
    if (tracker != NULL)
    {
        result = tracker->enqueue_insert(c_online_file_transfer(filename, metadata, share_id));
    }
    return result;
}

bool online_files_create_transfer(c_online_file_transfer const * transfer)
{
#line 100
    assert_tag_debug_untracked_jul_11_2011(100, transfer);
    c_online_file_transfer_tracker * tracker = online_file_transfer_tracker_get();
    bool result = false;
    if (tracker != NULL)
    {
        result = tracker->enqueue_insert(*transfer);
    }
    return result;
}

void online_files_test_upload(char const * filename)
{
    unsigned long source_file_size = 0;
    bool is_blf = false;
    c_static_string<256> upload_path;

    {
        c_file_reference source_file(filename, _permission_read_bit);
        char buffer[4096];
        if (file_get_size(&source_file, &source_file_size) && source_file_size > sizeof(s_blf_chunk_start_of_file) && file_read(&source_file, sizeof(s_blf_chunk_start_of_file), true, buffer))
        {
            is_blf = network_blf_verify_start_of_file(buffer, sizeof(s_blf_chunk_start_of_file), NULL, NULL);
        }
    }

    if (is_blf)
    {
        upload_path.set(filename);
    }
    else
    {
        c_static_string<256> blf_filename(filename);
        bool success = false;
        blf_filename.append(".blf");

        c_file_reference source_file(filename, _permission_read_bit);
        c_file_reference destination_file(blf_filename.get_string(), _permission_read_bit | _permission_write_bit);
        if (file_get_size(&source_file, &source_file_size))
        {
            c_aligned_stored_buffered_file_writer<4096> writer;
            s_blf_chunk_start_of_file start_of_file;
            s_blf_chunk_end_of_file end_of_file;
            s_blf_header header;

            writer.initialize(&destination_file);
            header.setup('test', source_file_size + sizeof(s_blf_header), 1, 1);
            end_of_file.authentication_data_size = source_file_size + sizeof(s_blf_chunk_start_of_file) + sizeof(s_blf_header);

            if (writer.write(reinterpret_cast<char const *>(&start_of_file), sizeof(start_of_file)) &&
                writer.write(reinterpret_cast<char const *>(&header), sizeof(header)))
            {
                success = true;
                while (file_get_position(&source_file) < source_file_size)
                {
                    char buffer[4096];
                    long bytes_to_read = int_min<long>(sizeof(buffer), source_file_size - file_get_position(&source_file));
                    if (!file_read(&source_file, bytes_to_read, true, buffer) || !writer.write(buffer, sizeof(buffer)))
                    {
                        success = false;
                        break;
                    }
                }

                if (success && writer.flush())
                {
                    source_file_size = writer.get_position();
                    upload_path.set(blf_filename.get_string());
                }
            }
        }
    }

    if (!upload_path.is_empty())
    {
        bool uploaded = false;
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            c_controller_interface * controller = controller_get(controller_index);
            if (controller->is_signed_in_to_live())
            {
                unsigned __int64 const xuid = controller->get_player_xuid();
                c_content_item_metadata metadata;
                metadata.general.file_size = source_file_size;
                online_file_transfer_tracker_get()->enqueue_insert(c_online_file_transfer(xuid, upload_path, &metadata, xuid));
                uploaded = true;
                break;
            }
        }

        if (!uploaded)
        {
            generate_event(_event_error, "no controllers signed into live");
        }
    }
}

void online_files_test_throttle_bandwidth(long bytes_per_second)
{
    online_file_transfer_manager_set_test_upstream_quota_override(bytes_per_second);
}

/* ---------- private code */
