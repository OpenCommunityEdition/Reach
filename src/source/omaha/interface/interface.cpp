/* ---------- headers */

#include <xtl.h>

#include "omaha\interface\interface.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\bitmaps\color_table_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_ui_globals.h"
#include "omaha\game\player_control.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\interface\first_person_weapons.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\interface\user_interface_mapping.h"
#include "omaha\interface\user_interface_objectives.h"
#include "omaha\main\console.h"
#include "omaha\main\main_game.h"
#include "omaha\math\integer_math.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\render\views\split_screen_config.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\interface.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void interface_splitscreen_render(void);

/* ---------- globals */

extern rgb_color const * global_real_rgb_black;

/* ---------- public code */

void interface_initialize(void)
{
    first_person_weapons_initialize();
    user_interface_objectives_initialize();
}

void interface_initialize_for_new_map(void)
{
    first_person_weapons_initialize_for_new_map();
    user_interface_objectives_initialize_for_new_map();
    console_close();
}

void interface_dispose_from_old_map(void)
{
    first_person_weapons_dispose_from_old_map();
    user_interface_objectives_dispose_from_old_map();
}

void interface_dispose(void)
{
    first_person_weapons_dispose();
    user_interface_objectives_dispose();
}

long interface_get_tag_index(short interface_tag_index)
{
    assert_tag_debug_untracked_jul_11_2011(98, interface_tag_index>=0 && interface_tag_index<NUMBER_OF_INTERFACE_TAGS);

    s_game_globals const * scenario_game_globals = scenario_get_game_globals();
    s_game_globals_interface_tag_references const * interface_tag_references = scenario_game_globals->interface_tag_references.count != 0
        ? static_cast<s_game_globals_interface_tag_references const *>(tag_block_get_element_with_size(&scenario_game_globals->interface_tag_references, 0, sizeof(s_game_globals_interface_tag_references)))
        : NULL;
    return reinterpret_cast<s_tag_reference const *>(interface_tag_references)[static_cast<unsigned int>(interface_tag_index)].index;
}

argb_color * interface_get_rgb_color(short interface_color_table_index, short color_index, argb_color * color)
{
    argb_color real_color;
    interface_get_real_argb_color(interface_color_table_index, color_index, &real_color);

    color->n[0] = 65535.0f * real_color.n[0];
    color->n[1] = 65535.0f * real_color.n[1];
    color->n[2] = 65535.0f * real_color.n[2];
    color->n[3] = 65535.0f * real_color.n[3];
    return color;
}

argb_color * interface_get_real_argb_color(short interface_color_table_index, short color_index, argb_color * color)
{
    color_table const * color_table;
    long tag_index = interface_get_tag_index(interface_color_table_index);
    color->blue = 1.0f;
    color->green = 1.0f;
    color->red = 1.0f;
    color->alpha = 1.0f;
    if (tag_index != NONE && main_game_loaded_map())
    {
        c_game_tag_defense_push_scope tag_defense_scope(false);
        color_table = static_cast<struct color_table const *>(tag_get(COLOR_TABLE_TAG, tag_index));
        if (color_table->colors.count != 0)
        {
            color_index = static_cast<short>(color_index % color_table->colors.count);
            *color = static_cast<color_table_color const *>(tag_block_get_element_with_size(&color_table->colors, color_index, sizeof(color_table_color)))->real_color;
        }
    }
    return color;
}

void interface_set_bitmap_text_draw_mode(c_draw_string * draw_string, e_font_id font, e_text_style style, e_text_justification justification, unsigned long flags, short color_table_index, short color_index)
{
    (void)flags;

    argb_color color;
    interface_get_real_argb_color(color_table_index, color_index, &color);

    argb_color shadow_color;
    shadow_color.rgb = *global_real_rgb_black;
    shadow_color.alpha = color.alpha;

    draw_string->set_font(font);
    draw_string->set_style(style);
    draw_string->set_justification(justification);
    draw_string->set_color(&color);
    draw_string->set_shadow_color(&shadow_color);
}

void interface_draw_fullscreen_overlays(void)
{
    static long profile_index = profiler_add_new_definition("interface_draw_fullscreen_overlays", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 176);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[0], "interface_draw_fullscreen_overlays");
    }

    interface_splitscreen_render();

    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

/* ---------- private code */

static void interface_splitscreen_render(void)
{
    long player_window_count = user_interface_get_local_user_window_count();
    if (player_window_count > 1)
    {
        long width;
        long height;
        short_rectangle2d display_bounds;
        short_rectangle2d divider_bounds;

        interface_get_current_display_settings(NULL, NULL, &display_bounds, NULL);
        width = display_bounds.x1 - display_bounds.x0;
        height = display_bounds.y1 - display_bounds.y0;

        switch (player_window_count)
        {
        case 2:
            {
                divider_bounds.x0 = display_bounds.x0;
                divider_bounds.x1 = display_bounds.x1;
                divider_bounds.y0 = static_cast<short>(display_bounds.y0 + (height >> 1) - 1);
                divider_bounds.y1 = static_cast<short>(display_bounds.y1 - (height >> 1) + 1);
                draw_quad(&divider_bounds, 0xFF000000);
            }
            break;
        case 3:
            {
                divider_bounds.x0 = display_bounds.x0;
                divider_bounds.x1 = display_bounds.x1;
                divider_bounds.y0 = static_cast<short>(display_bounds.y0 + (height >> 1) - 1);
                divider_bounds.y1 = static_cast<short>(display_bounds.y1 - (height >> 1) + 1);
                draw_quad(&divider_bounds, 0xFF000000);

                divider_bounds.x0 = static_cast<short>(display_bounds.x0 + (width >> 1) - 1);
                divider_bounds.x1 = static_cast<short>(display_bounds.x1 - (width >> 1) + 1);
                divider_bounds.y0 = static_cast<short>(display_bounds.y0 + (height >> 1));
                divider_bounds.y1 = display_bounds.y1;
                draw_quad(&divider_bounds, 0xFF000000);
            }
            break;
        case 4:
            {
                divider_bounds.x0 = static_cast<short>(display_bounds.x0 + (width >> 1) - 1);
                divider_bounds.x1 = static_cast<short>(display_bounds.x1 - (width >> 1) + 1);
                divider_bounds.y0 = display_bounds.y0;
                divider_bounds.y1 = display_bounds.y1;
                draw_quad(&divider_bounds, 0xFF000000);

                divider_bounds.x0 = display_bounds.x0;
                divider_bounds.x1 = display_bounds.x1;
                divider_bounds.y0 = static_cast<short>(display_bounds.y0 + (height >> 1) - 1);
                divider_bounds.y1 = static_cast<short>(display_bounds.y1 - (height >> 1) + 1);
                draw_quad(&divider_bounds, 0xFF000000);
            }
            break;
        default:
            break;
        }

        if (c_rasterizer::get_is_widescreen())
        {
            if (player_window_count == 2)
            {
                s_splitscreen_view_config const * config = c_splitscreen_config::get_view_bounds(0, 2, true);

                divider_bounds.x0 = -1;
                divider_bounds.x1 = static_cast<short>(config->left * static_cast<float>(width));
                divider_bounds.y0 = -1;
                divider_bounds.y1 = display_bounds.y1;
                draw_quad(&divider_bounds, 0xFF000000);

                divider_bounds.x0 = static_cast<short>(config->right * static_cast<float>(width) - 1.0f);
                divider_bounds.x1 = display_bounds.x1;
                divider_bounds.y0 = -1;
                divider_bounds.y1 = display_bounds.y1;
                draw_quad(&divider_bounds, 0xFF000000);
            }
            else if (player_window_count == 3)
            {
                s_splitscreen_view_config const * config = c_splitscreen_config::get_view_bounds(0, 2, true);

                divider_bounds.x0 = -1;
                divider_bounds.x1 = static_cast<short>(config->left * static_cast<float>(width));
                divider_bounds.y0 = -1;
                divider_bounds.y1 = static_cast<short>(config->bottom * static_cast<float>(height));
                draw_quad(&divider_bounds, 0xFF000000);

                divider_bounds.x0 = static_cast<short>(config->right * static_cast<float>(width) - 1.0f);
                divider_bounds.x1 = display_bounds.x1;
                divider_bounds.y0 = -1;
                divider_bounds.y1 = static_cast<short>(config->bottom * static_cast<float>(height));
                draw_quad(&divider_bounds, 0xFF000000);
            }
        }
    }
}
