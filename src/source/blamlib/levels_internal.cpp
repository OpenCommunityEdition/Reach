/* ---------- headers */

#include "blamlib\levels_internal.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

static unsigned long const k_campaign_info_file_maximum_size = 6316;
static unsigned long const k_level_info_file_maximum_size = 53804;

/* ---------- prototypes */

extern char * file_reference_get_name(s_file_reference const * reference, unsigned long flags, char * name, long maximum_length);

/* ---------- public code */

void levels_find_campaign_chunk(s_file_reference * file, char * const buffer, s_blf_chunk_campaign const ** out_campaign_chunk, bool * out_byte_swapped)
{
    bool success = false;
    unsigned long error;
    char file_name[256];

    *out_campaign_chunk = NULL;
    *out_byte_swapped = false;

    if (file_open(file, 1, &error))
    {
        unsigned long file_size;
        if (file_get_size(file, &file_size))
        {
            if (file_size <= k_campaign_info_file_maximum_size)
            {
                if (file_read(file, file_size, false, buffer))
                {
                    s_blf_chunk_campaign const * campaign_chunk = NULL;
                    char const * found_chunk_data = NULL;
                    long chunk_size = 0;
                    bool eof_found = false;
                    bool must_byte_swap;

                    if (network_blf_verify_start_of_file(buffer, file_size, &must_byte_swap, &chunk_size))
                    {
                        if (network_blf_find_chunk(buffer, file_size, must_byte_swap, 'cmpn', 1, &chunk_size, &found_chunk_data, NULL, NULL, &eof_found))
                        {
                            campaign_chunk = found_chunk_data ? reinterpret_cast<s_blf_chunk_campaign const *>(found_chunk_data - sizeof(s_blf_header)) : NULL;
                            if (campaign_chunk && network_blf_find_chunk(buffer, file_size, must_byte_swap,
                                s_blf_chunk_end_of_file::k_chunk_type, s_blf_chunk_end_of_file::k_version_major,
                                &chunk_size, &found_chunk_data, NULL, NULL, &eof_found))
                            {
                                if (found_chunk_data && chunk_size == sizeof(s_blf_chunk_end_of_file_with_rsa) && eof_found &&
                                    network_blf_verify_end_of_file(buffer, file_size, must_byte_swap, found_chunk_data - sizeof(s_blf_header), _blf_file_authentication_type_rsa))
                                {
                                    success = true;
                                }
                                else
                                {
                                    generate_event(_event_warning, "levels: failed to verify blf end of file chunk");
                                }
                            }
                            else
                            {
                                generate_event(_event_warning, "levels: failed to find blf end of file chunk");
                            }
                        }
                        else
                        {
                            generate_event(_event_warning, "levels: failed to find blf campaign chunk");
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "levels: failed to verify blf start of file for campaign info file");
                    }

                    if (success)
                    {
                        *out_campaign_chunk = campaign_chunk;
                        *out_byte_swapped = must_byte_swap;
                    }
                }
                else
                {
                    generate_event(_event_warning, "levels: failed to read campaign info file");
                }
            }
            else
            {
                generate_event(_event_warning, "levels: unexpected file size for campaign info file");
            }
        }
        else
        {
            generate_event(_event_warning, "levels: failed to get file size of campaign info file");
        }

        file_close(file);
    }
    else
    {
        generate_event(_event_warning, "levels: failed to open campaign info file");
    }

    if (!success)
    {
        generate_event(_event_warning, "levels: failed to add campaign file '%s'", file_reference_get_name(file, 13, file_name, sizeof(file_name)));
    }
}

void levels_find_scenario_chunk(s_file_reference * file, char * const buffer, s_blf_chunk_scenario const ** out_scenario_chunk, bool * out_byte_swapped)
{
    bool success = false;
    unsigned long error;
    char file_name[256];

    *out_scenario_chunk = NULL;
    *out_byte_swapped = false;

    if (file_open(file, 1, &error))
    {
        unsigned long file_size;
        if (file_get_size(file, &file_size))
        {
            if (file_size <= k_level_info_file_maximum_size)
            {
                if (file_read(file, file_size, false, buffer))
                {
                    s_blf_chunk_scenario const * scenario_chunk = NULL;
                    char const * found_chunk_data = NULL;
                    long chunk_size = 0;
                    bool eof_found = false;
                    bool must_byte_swap;

                    if (network_blf_verify_start_of_file(buffer, file_size, &must_byte_swap, &chunk_size))
                    {
                        if (network_blf_find_chunk(buffer, file_size, must_byte_swap, 'levl', 7, &chunk_size, &found_chunk_data, NULL, NULL, &eof_found))
                        {
                            scenario_chunk = found_chunk_data ? reinterpret_cast<s_blf_chunk_scenario const *>(found_chunk_data - sizeof(s_blf_header)) : NULL;
                            if (scenario_chunk && network_blf_find_chunk(buffer, file_size, must_byte_swap,
                                s_blf_chunk_end_of_file::k_chunk_type, s_blf_chunk_end_of_file::k_version_major,
                                &chunk_size, &found_chunk_data, NULL, NULL, &eof_found))
                            {
                                if (found_chunk_data && chunk_size == sizeof(s_blf_chunk_end_of_file_with_rsa) && eof_found)
                                {
                                    if (network_blf_verify_end_of_file(buffer, file_size, must_byte_swap, found_chunk_data - sizeof(s_blf_header), _blf_file_authentication_type_rsa))
                                    {
                                        success = true;
                                    }
                                    else
                                    {
                                        generate_event(_event_warning, "levels: failed to verify blf end of file chunk");
                                    }
                                }
                                else
                                {
                                    generate_event(_event_warning, "levels: failed to find expected blf end of file chunk");
                                }
                            }
                            else
                            {
                                generate_event(_event_warning, "levels: failed to find blf end of file chunk");
                            }
                        }
                        else
                        {
                            generate_event(_event_warning, "levels: failed to find blf scenario chunk");
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "levels: failed to verify blf start of file");
                    }

                    if (success)
                    {
                        *out_scenario_chunk = scenario_chunk;
                        *out_byte_swapped = must_byte_swap;
                    }
                }
                else
                {
                    generate_event(_event_warning, "levels: failed to read level info file");
                }
            }
            else
            {
                generate_event(_event_warning, "levels: level info file had unexpected size");
            }
        }
        else
        {
            generate_event(_event_warning, "levels: failed to get file size for level info file");
        }

        file_close(file);
    }
    else
    {
        generate_event(_event_warning, "levels: failed to open level info file");
    }

    if (!success)
    {
        generate_event(_event_warning, "levels: failed to add level file '%s'", file_reference_get_name(file, 13, file_name, sizeof(file_name)));
    }
}
