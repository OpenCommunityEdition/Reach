/* ---------- headers */

#include "omaha\editor\editor_flags.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"

#include <stdio.h>

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\editor\\editor_flags.cpp"

// The editor comment tag block occupies the 12-byte slot after editor_scenario_data.
#define SCENARIO_COMMENTS(map) (reinterpret_cast<s_tag_block *>((map)->pad_0EC))

extern bool user_get_look_at_point(e_output_user_index user_index, real_point3d * position);
extern void remote_flag_new(char const * name, char const * description, real_point3d const * position);
extern void render_debug_box_outline(bool immediate, real_rectangle3d const * bounds, argb_color const * color);

/* ---------- globals */

bool enable_controller_flag_drop;
bool render_comment_flags;
bool render_comment_flags_text;
bool render_comment_flags_look_at;
bool sapien_keyboard_toggle_for_camera_movement;

static c_static_string<32> g_default_flag_name;
static c_static_string<256> g_default_flag_description;
static c_static_string<32> g_valid_flag_substring;

/* ---------- public code */

void editor_set_default_flag_name(char const * name)
{
    g_default_flag_name.set(name);
}

void editor_set_default_flag_description(char const * description)
{
    g_default_flag_description.set(description);
}

void editor_set_flag_filter_string(char const * substring)
{
    g_valid_flag_substring.set(substring);
}

void editor_flags_clear(void)
{
    if (!game_in_editor())
    {
        scenario * map = global_scenario_try_and_get();
        if (map)
            tag_block_delete_all_elements(SCENARIO_COMMENTS(map));
    }
}

void editor_flag_new_at_camera(void)
{
    if (enable_controller_flag_drop)
        editor_scripted_flag_new_at_camera(g_default_flag_name.get_string(), g_default_flag_description.get_string());
}

long editor_flag_find_next_camera_flag(long flag_index, real_point3d * position)
{
    long count;
    editor_comment_definition const * flags = editor_flags_get(&count);
    long result = find_next_flag_with_substring(flag_index, "camera");
    *position = *global_origin3d;
    if (result == NONE)
        result = find_next_flag_with_substring(flag_index, NULL);
    if (result != NONE)
    {
        editor_comment_definition const * flag = &flags[result];
        *position = flag->position;
    }
    return result;
}

long find_next_flag_with_substring(long flag_index, char const * substring)
{
    long initial_index = flag_index;
    long result = NONE;
    long comment_count;
    editor_comment_definition const * editor_flags = editor_flags_get(&comment_count);
    if (initial_index > comment_count || initial_index < 0)
        initial_index = 0;
    if (comment_count > 0)
    {
        for (long index = (initial_index + 1) % comment_count; result == NONE; index = (index + 1) % comment_count)
        {
            editor_comment_definition const * flag = &editor_flags[index];
            if (!substring || strstr(flag->name, substring))
                result = index;
            if (index == initial_index)
                break;
        }
    }
    return result;
}

void editor_flag_new_at_look_at_point(void)
{
    if (enable_controller_flag_drop)
        editor_scripted_flag_new_at_look_at_point(g_default_flag_name.get_string(), g_default_flag_description.get_string());
}

void editor_scripted_flag_new_at_camera(char const * name, char const * description)
{
    e_output_user_index user_index = player_mapping_first_active_output_user();
    if (user_index >= 0 && user_index < 4)
    {
        s_observer_result const * camera = observer_get_camera(user_index);
        editor_flag_new_internal(name, description, &camera->position);
    }
}

void editor_scripted_flag_new_at_look_at_point(char const * name, char const * description)
{
    real_point3d point;
    if (user_get_look_at_point(player_mapping_first_active_output_user(), &point))
        editor_flag_new_internal(name, description, &point);
}

void editor_flag_new_internal(char const * name, char const * description, real_point3d const * position)
{
    if (!game_in_editor())
    {
        editor_comment_definition * flag = editor_flag_create();
        if (flag)
        {
            csstrnzcpy(flag->name, name, sizeof(flag->name));
            csstrnzcpy(flag->description, description, sizeof(flag->description));
            flag->position = *position;
        }
        remote_flag_new(name, description, position);
    }
}

editor_comment_definition * editor_flag_create(void)
{
    editor_comment_definition * new_flag = NULL;
    scenario * scenario = global_scenario_try_and_get();
    if (scenario)
    {
        long index = tag_block_add_element(SCENARIO_COMMENTS(scenario));
        if (index != NONE)
            new_flag = static_cast<editor_comment_definition *>(tag_block_get_element_with_size(SCENARIO_COMMENTS(scenario), index, sizeof(editor_comment_definition)));
    }
    return new_flag;
}

editor_comment_definition const * editor_flags_get(long * flag_count)
{
    assert_tag_debug_untracked_jul_11_2011(270, flag_count);
    editor_comment_definition const * flags = NULL;
    scenario * scenario = global_scenario_try_and_get();
    if (scenario)
    {
        *flag_count = SCENARIO_COMMENTS(scenario)->count;
        if (SCENARIO_COMMENTS(scenario)->count > 0)
            flags = static_cast<editor_comment_definition const *>(tag_block_get_range_with_size(
                SCENARIO_COMMENTS(scenario), 0, SCENARIO_COMMENTS(scenario)->count, sizeof(editor_comment_definition)));
    }
    else
    {
        *flag_count = 0;
    }
    return flags;
}

void editor_flag_render(char const * name, char const * description, real_point3d const * position, argb_color const * color, argb_color const * text_color)
{
    if (strstr(name, g_valid_flag_substring.get_string()))
        editor_render_flag_internal(name, description, position, color, text_color);
}

void editor_render_flag_internal(char const * name, char const * description, real_point3d const * position, argb_color const * color, argb_color const * text_color)
{
    real_rectangle3d bounds;
    bounds.x0 = position->x - 0.1f;
    bounds.x1 = position->x + 0.1f;
    bounds.y0 = position->y - 0.1f;
    bounds.y1 = position->y + 0.1f;
    bounds.z0 = position->z - 0.1f;
    bounds.z1 = position->z + 0.1f;
    render_debug_box_outline(true, &bounds, color);
    render_debug_string_at_point(position, name, color);
    if (description && *description)
    {
        c_static_string<259> text;
        render_debug_string_at_point(position, text.print("|n%s", description), text_color);
    }
}

void editor_flag_render_look_at_point(void)
{
    real_point3d point;
    if (user_get_look_at_point(player_mapping_first_active_output_user(), &point))
        editor_render_flag_internal(g_default_flag_name.get_string(), g_default_flag_description.get_string(),
            &point, global_real_argb_blue, global_real_argb_cyan);
}

void editor_flags_import(char const * filename)
{
    scenario * map = global_scenario_try_and_get();
    if (map)
    {
        c_static_string<256> path;
        path.print("d:\\%s", filename);
        FILE * file = fopen(path.get_string(), "r");
        if (file)
        {
            long count = 0;
            while (!feof(file))
            {
                long index = tag_block_add_element(SCENARIO_COMMENTS(map));
                if (index != NONE)
                {
                    editor_comment_definition * flag = static_cast<editor_comment_definition *>(
                        tag_block_get_element_with_size(SCENARIO_COMMENTS(map), index, sizeof(editor_comment_definition)));
                    if (fscanf(file, "%f %f %f\n", &flag->position.x, &flag->position.y, &flag->position.z) == 3 &&
                        fgets(flag->name, sizeof(flag->name), file) &&
                        (strchr(flag->name, '\n') || fscanf(file, "%*s\n") == 0) &&
                        fgets(flag->description, sizeof(flag->description), file) &&
                        (strchr(flag->description, '\n') || fscanf(file, "%*s\n") == 0))
                    {
                        char * newline = strchr(flag->name, '\n');
                        if (newline)
                            *newline = '\0';
                        newline = strchr(flag->description, '\n');
                        if (newline)
                            *newline = '\0';
                    }
                    else
                    {
                        generate_event(_event_warning, "could not import comments starting at %d", count);
                        tag_block_delete_element(SCENARIO_COMMENTS(map), index);
                        goto close_file;
                    }
                }
                else
                {
                    generate_event(_event_warning, "could not add comments starting at %d", count);
                    goto close_file;
                }
                ++count;
            }
        close_file:
            fclose(file);
        }
    }
}

void render_debug_scenario_comments(void)
{
    if (render_comment_flags)
    {
        long count;
        editor_comment_definition const * flags = editor_flags_get(&count);
        for (long index = 0; index < count; ++index)
        {
            editor_comment_definition const * flag = &flags[index];
            editor_flag_render(flag->name, render_comment_flags_text ? flag->description : NULL,
                &flag->position, global_real_argb_red, global_real_argb_salmon);
        }
    }
    if (enable_controller_flag_drop || render_comment_flags_look_at)
        editor_flag_render_look_at_point();
}
