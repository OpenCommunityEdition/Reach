/* ---------- headers */

#include "blamlib\megalogamengine_loading.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\logic\network_session_parameter_interface.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\logic\storage\network_storage_files.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\files.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\units\units.h"

/* ---------- prototypes */

bool load_variant_from_file(s_file_reference * file, c_game_engine_custom_variant * variant);

/* ---------- globals */

static char g_pending_megalo_variant_name[256];

/* ---------- public code */

void megalogamengine_load_binary_game_engine_from_file(char const * name)
{
    if (game_in_progress())
    {
        if (game_is_ui_shell())
        {
            c_game_variant game_variant;
            game_variant.set_game_engine_index(_game_engine_type_megalogamengine);
            c_game_engine_custom_variant * custom_variant = game_variant.get_custom_variant_writeable();
            megalogamengine_load_binary_variant(name, custom_variant);
            if (ustrlen(custom_variant->get_name()) == 0)
            {
                c_static_wchar_string<128> variant_name(name);
                custom_variant->set_name(variant_name.get_string());
            }
            if (!network_squad_session_set_game_variant(&game_variant))
            {
                generate_event(_event_error, "megalogamengine:failed to set network session game variant");
            }
        }
        else if (game_is_multiplayer())
        {
            if (get_current_game_engine_index() == _game_engine_type_megalogamengine ||
                get_current_game_engine_index() == _game_engine_type_sandbox)
            {
                csnzprintf(g_pending_megalo_variant_name, sizeof(g_pending_megalo_variant_name), name);
                game_engine_end_round_with_winner(NONE, false, static_cast<e_game_engine_end_condition>(21));
            }
            else
            {
                generate_event(_event_error, "megalogamengine:tried to load a megalo variant in a non-megalo game");
            }
        }
    }
    else
    {
        csnzprintf(g_pending_megalo_variant_name, sizeof(g_pending_megalo_variant_name), name);
    }
}

void megalogamengine_loading_initialize_for_new_round(void)
{
    if (g_pending_megalo_variant_name[0])
    {
        if (get_current_game_engine_index() == _game_engine_type_megalogamengine ||
            get_current_game_engine_index() == _game_engine_type_sandbox)
        {
            megalogamengine_load_binary_variant(g_pending_megalo_variant_name,
                const_cast<c_game_engine_custom_variant *>(get_custom_game_engine_variant()));
            megalogamengine_initialize_for_new_script();
        }
        g_pending_megalo_variant_name[0] = 0;
    }
}

bool megalogamengine_load_binary_variant(char const * name, c_game_engine_custom_variant * variant)
{
    char filename[256];
    csnzprintf(filename, sizeof(filename), "%s.mglo", name);
    return megalogamengine_load_binary_variant_full_filename(filename, variant);
}

bool megalogamengine_load_binary_variant_full_filename(char const * filename, c_game_engine_custom_variant * variant)
{
    bool success = true;
    c_debug_output_path debug_path;
    s_file_reference variant_file;
    char path[256];
    csnzprintf(path, sizeof(path), "%s%s\\%s", debug_path.get_root(), k_megalogamengine_directory, filename);
    file_reference_create_from_path(&variant_file, path, false);
    if (!load_variant_from_file(&variant_file, variant))
    {
        success = false;
        generate_event(_event_error, "megalogamengine:failed to open file %s", filename);
    }
    variant->validate();
    return success;
}

bool load_variant_from_file(s_file_reference * file, c_game_engine_custom_variant * variant)
{
    unsigned char file_buffer[s_blf_chunk_game_variant::k_maximum_encoded_size];
    bool success = false;
    unsigned long data_size;
    variant->initialize();
    if (file_read_into_buffer(file, file_buffer, sizeof(file_buffer)) && file_get_size(file, &data_size))
    {
        c_bitstream stream(file_buffer, data_size);
        stream.begin_reading();
        variant->decode(&stream);
        stream.finish_reading();
        success = !stream.error_occurred();
    }
    return success;
}

bool megalogamengine_try_and_load_variant(char const * name, c_game_variant * variant)
{
    bool success = false;
    c_debug_output_path debug_path;
    s_file_reference variant_file;
    char path[256];
    csnzprintf(path, sizeof(path), "%s%s\\%s.mglo", debug_path.get_root(), k_megalogamengine_directory, name);
    file_reference_create_from_path(&variant_file, path, false);
    if (file_exists(&variant_file))
    {
        c_game_variant game_variant;
        game_variant.set_game_engine_index(_game_engine_type_megalogamengine);
        if (megalogamengine_load_binary_variant(name, game_variant.get_custom_variant_writeable()))
        {
            variant->copy_from_and_validate(&game_variant);
            success = true;
        }
    }
    return success;
}

void megalo_convert_variant_files(char ** arguments)
{
    s_find_file_data find_data;
    s_file_reference file;
    s_file_reference source_directory;
    s_file_reference destination_directory;
    file_reference_create_from_path(&source_directory, arguments[0], true);
    file_reference_create_from_path(&destination_directory, arguments[1], true);
    find_files_start_with_search_spec(&find_data, 0, &source_directory, "*.mglo");
    while (find_files_next(&find_data, &file, NULL))
    {
        c_game_variant game_variant;
        build_default_game_variant(&game_variant, _game_engine_type_megalogamengine);
        if (!load_variant_from_file(&file, game_variant.get_custom_variant_writeable()))
        {
            generate_event(_event_critical, "failed to load megalo file!");
        }
        else
        {
            unsigned char packed_variant[s_blf_chunk_game_variant::k_maximum_encoded_size];
            long encoded_size = multiplayer_game_hopper_pack_game_variant(packed_variant, sizeof(packed_variant), &game_variant);
            char file_path[260] = { 0 };
            char filename[260];
            file_reference_get_name(&file, 4, filename);
            file_reference_get_directory(&destination_directory, file_path);
            csnzappendf(file_path, sizeof(file_path), "\\%s_%03u.bin", filename, s_blf_chunk_game_variant::k_version_major);
            if (!create_configuration_file(file_path, packed_variant, encoded_size))
            {
                generate_event(_event_critical, "failed to write megalo variant file!");
            }
        }
    }
    find_files_end(&find_data);
}
