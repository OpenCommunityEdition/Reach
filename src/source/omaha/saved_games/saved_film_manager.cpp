#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\saved_film_manager.cpp"

/* ---------- headers */

#include <xtl.h>
#include <string.h>

#include "omaha\saved_games\saved_film_manager.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\camera\camera.h"
#include "omaha\interface\cui\cui_buffer.h"
#include "omaha\saved_games\saved_game_files.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_saved_film_reference::s_saved_film_reference(void)
{
    type = _saved_film_reference_type_none;
    memset(&storage, 0, sizeof(storage));
    memset(&content_item, 0, sizeof(content_item));
}

s_saved_film_reference::s_saved_film_reference(
    char const * filename,
    wchar_t const * display_name)
{
    type = _saved_film_reference_type_file;
#line 34
    assert_tag_debug_untracked_jul_11_2011(34, filename);
    memset(&content_item, 0, sizeof(content_item));
    csstrnzcpy(file.filename, filename, sizeof(file.filename));
    memset(file.display_name, 0, sizeof(file.display_name));
    if (display_name)
    {
        ustrnzcpy(file.display_name, display_name, k_saved_film_display_name_length);
    }
}

s_saved_film_reference::s_saved_film_reference(
    e_controller_index controller_index,
    e_content_item_type content_item_type,
    s_content_item_platform_handle const * platform_handle)
{
    type = _saved_film_reference_type_content_item;
#line 54
    assert_tag_debug_untracked_jul_11_2011(54, platform_handle);
    memset(&storage, 0, sizeof(storage));
    content_item.controller_index = controller_index;
    content_item.content_item_type = content_item_type;
    *content_item.platform_handle.get() = *platform_handle;
}

s_saved_film_description::s_saved_film_description(void)
{
    category = 0;
    campaign_id = NONE;
    map_id = NONE;
    field_210 = 0;
    field_214 = 0;
    field_218 = 0;
    field_21C = 0;
    field_220 = 0;
}

bool saved_film_reference_get_filename(
    s_saved_film_reference const * reference,
    c_static_string<256> * out_filename)
{
#line 79
    assert_tag_debug_untracked_jul_11_2011(79, reference);
    assert_tag_debug_untracked_jul_11_2011(80, out_filename);

    bool success = false;
    if (reference->type == _saved_film_reference_type_file)
    {
        out_filename->set(reference->file.filename);
        success = true;
    }
    else if (reference->type == _saved_film_reference_type_content_item)
    {
        s_static_string<256> filename;
        s_static_string<256> content_filename;

        filename.set(saved_game_files_get_filename_for_type(reference->content_item.content_item_type));
        content_build_filename(reference->content_item.platform_handle.get_const(), &filename, &content_filename);
        out_filename->set(content_filename.get_string());
        success = true;
    }

    return success;
}

wchar_t const * saved_film_reference_get_display_name(
    s_saved_film_reference const * reference)
{
#line 108
    assert_tag_debug_untracked_jul_11_2011(108, reference);

    wchar_t const * display_name = NULL;
    if (reference->type == _saved_film_reference_type_file)
    {
        display_name = reference->file.display_name;
    }
    else if (reference->type == _saved_film_reference_type_content_item)
    {
        display_name = reference->content_item.platform_handle.get_const()->content_data.get_const()->szDisplayName;
    }

    return display_name;
}

void saved_film_reference_set_display_name(
    s_saved_film_reference * reference,
    wchar_t const * display_name)
{
#line 130
    assert_tag_debug_untracked_jul_11_2011(130, reference);
    assert_tag_debug_untracked_jul_11_2011(131, display_name);

    if (reference->type == _saved_film_reference_type_file)
    {
        memset(reference->file.display_name, 0, sizeof(reference->file.display_name));
        ustrnzcpy(reference->file.display_name, display_name, k_saved_film_display_name_length);
    }
    else if (reference->type == _saved_film_reference_type_content_item)
    {
        memset(reference->content_item.platform_handle.get()->content_data.get()->szDisplayName, 0, sizeof(reference->file.display_name));
        ustrnzcpy(reference->content_item.platform_handle.get()->content_data.get()->szDisplayName, display_name, k_saved_film_display_name_length);
    }
}

/* ---------- private code */
