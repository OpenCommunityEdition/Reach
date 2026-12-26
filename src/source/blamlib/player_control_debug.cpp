/* ---------- headers */

#include "blamlib\player_control_debug.h"

#include "omaha\game\player_mapping.h"
#include "omaha\input\input.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\simple_font.h"

/* ---------- constants */

static float const k_font_scale = 1.5f;

/* ---------- public code */

void player_control_debug_render(void)
{
    if (debug_player_input)
        player_control_debug_render_controller(controller_index_from_output_user_index(player_mapping_first_active_output_user()));
}

void player_control_debug_render_controller(e_controller_index controller_index)
{
    if (controller_index >= first_controller() && controller_index != k_no_controller)
    {
        e_input_user_index input_user_index = player_mapping_get_input_user(player_mapping_get_player_by_input_controller(controller_index));
        gamepad_state const * gamepad = input_get_gamepad_state(short(controller_index));
        s_input_abstraction_debug * input_debug = NULL;
        input_abstraction_get_input_debug(controller_index, &input_debug);

        if (gamepad && input_debug)
        {
            s_player_control_debug_stick_widget const stick_widgets[NUMBER_OF_GAMEPAD_STICKS] =
            {
                { { 675, 450 }, "Move Stick" },
                { { 950, 450 }, "Look Stick" }
            };

            c_simple_font_screen_display display;
            if (display.open_session(k_font_scale))
            {
                unsigned long color = 0xFFFFFFFF;
                display.draw(45, 8, color, "PLAYER_INPUT_DEBUGGING");
                display.close_session();
            }

            for (unsigned long stick_index = 0; stick_index < NUMBER_OF_GAMEPAD_STICKS; stick_index++)
            {
                s_gamepad_stick_settings const * settings = player_control_get_gamepad_stick_settings(input_user_index, stick_index);
                if (settings)
                {
                    real_point2d raw_stick;
                    real_point2d post_dead_zone;
                    set_real_point2d(&raw_stick, gamepad->sticks[stick_index].x / 32767.0f, gamepad->sticks[stick_index].y / 32767.0f);
                    set_real_point2d(&post_dead_zone, input_debug->sticks_after_dead_zone[stick_index].x / 32767.0f, input_debug->sticks_after_dead_zone[stick_index].y / 32767.0f);
                    player_control_debug_draw_stick_widget(stick_widgets[stick_index].name, &stick_widgets[stick_index].center,
                        &raw_stick, &post_dead_zone, &input_debug->baked_sticks[stick_index],
                        input_abstraction_get_axial_dead_zone(stick_index), input_abstraction_get_radial_dead_zone(stick_index),
                        e_gamepad_stick_remap_shape(static_cast<unsigned char>(settings->input_shape)), settings->peg_threshold);
                }
            }
        }
    }
}

void player_control_debug_draw_stick_widget(char const * name, int16_point2d const * center,
    real_point2d const * raw, real_point2d const * post_dead_zone, real_point2d const * baked,
    short axial_dead_zone, short radial_dead_zone, e_gamepad_stick_remap_shape shape, float peg_threshold)
{
    unsigned long const k_white = 0xFFFFFFFF;
    unsigned long const k_background_color = 0xFF808080;
    unsigned long const k_axis_color = 0xFF505050;
    unsigned long const k_radial_dead_zone_color = 0xFF000000;
    unsigned long const k_range_color = 0xFF0000FF;
    unsigned long const peg_color = 0xFF505000;
    unsigned long const k_raw_color = 0xFFFF0000;
    unsigned long const k_post_dz_color = 0xFFFFFF00;
    unsigned long const k_green = 0xFF00FF00;
    int16_point2d const display_size = { 100, 100 };
    int16_point2d const k_crosshair_size = { 3, 3 };

    vector2d aspect_ratio_scaling = interface_get_aspect_ratio_scaling();
    float aspect_factor = aspect_ratio_scaling.i / aspect_ratio_scaling.j;
    {
        int16_point2d stick_center = *center;
        int16_point2d box_size = { display_size.x, display_size.y };
        player_control_debug_draw_box(&stick_center, &box_size, k_background_color);

        float normalized_axial_dead_zone = axial_dead_zone / 32767.0f;
        long axial_radius = long(normalized_axial_dead_zone * 0.5f * display_size.x);
        {
            int16_point2d horizontal = { display_size.x, short(display_size.y * normalized_axial_dead_zone) };
            player_control_debug_draw_box(center, &horizontal, k_axis_color);
            int16_point2d vertical = { short(display_size.x * normalized_axial_dead_zone), display_size.y };
            player_control_debug_draw_box(center, &vertical, k_axis_color);
        }

        if (shape == _gamepad_stick_remap_shape_unit_square)
        {
            short threshold_width = short(__max(display_size.x * 0.5f * (1.0f - peg_threshold), 1.0f));
            short vertical_thickness = short(__max(display_size.y * 0.5f * (1.0f - peg_threshold), 1.0f));
            if (peg_threshold > 0.0f)
            {
                threshold_width = short(__max(threshold_width, 1));
                vertical_thickness = short(__max(vertical_thickness, 1));
            }
            int16_point2d half_border_size = { short(0.5f * threshold_width * aspect_factor), short(0.5f * vertical_thickness) };
            int16_point2d half_size = { short(0.5f * display_size.x * aspect_factor), short(0.5f * display_size.y) };

            int16_point2d region_size;
            int16_point2d peg_position;
            set_point2d(&region_size, display_size.x, vertical_thickness);
            set_point2d(&peg_position, center->x, short(center->y - half_size.y + half_border_size.y));
            player_control_debug_draw_box(&peg_position, &region_size, peg_color);
            set_point2d(&peg_position, center->x, short(center->y + half_size.y - half_border_size.y));
            player_control_debug_draw_box(&peg_position, &region_size, peg_color);

            set_point2d(&region_size, threshold_width, display_size.y);
            set_point2d(&peg_position, short(center->x - half_size.x + half_border_size.x), center->y);
            player_control_debug_draw_box(&peg_position, &region_size, peg_color);
            set_point2d(&peg_position, short(center->x + half_size.x - half_border_size.x), center->y);
            player_control_debug_draw_box(&peg_position, &region_size, peg_color);
        }
        else if (shape == _gamepad_stick_remap_shape_unit_circle)
        {
            player_control_debug_draw_circle(center, peg_threshold * 0.5f * display_size.x, peg_color);
        }

        {
            static float const k_angles[] = { 0.0f, k_half_pi, k_pi, k_pi + k_half_pi, k_2pi };
            int16_point2d origins[4] =
            {
                { short(center->x + axial_radius * aspect_factor), short(center->y + axial_radius) },
                { short(center->x - axial_radius * aspect_factor), short(center->y + axial_radius) },
                { short(center->x - axial_radius * aspect_factor), short(center->y - axial_radius) },
                { short(center->x + axial_radius * aspect_factor), short(center->y - axial_radius) }
            };
            float radial_dead_zone_scale = radial_dead_zone / 32767.0f;
            long radius = long(radial_dead_zone_scale * 0.5f * display_size.x);
            player_control_debug_draw_arc(&origins[0], float(radius), k_angles[0], k_angles[1], k_radial_dead_zone_color);
            player_control_debug_draw_arc(&origins[1], float(radius), k_angles[1], k_angles[2], k_radial_dead_zone_color);
            player_control_debug_draw_arc(&origins[2], float(radius), k_angles[2], k_angles[3], k_radial_dead_zone_color);
            player_control_debug_draw_arc(&origins[3], float(radius), k_angles[3], k_angles[4], k_radial_dead_zone_color);
        }
        player_control_debug_draw_circle(center, 0.5f * display_size.x, k_range_color);

        {
            float radius = box_size.x * 0.5f;
            {
                int16_point2d raw_position = { short(stick_center.x + radius * raw->x * aspect_factor), short(stick_center.y - radius * raw->y) };
                player_control_debug_draw_box(&raw_position, &k_crosshair_size, k_raw_color);
            }
            {
                int16_point2d post_dead_zone_position = { short(stick_center.x + radius * post_dead_zone->x * aspect_factor), short(stick_center.y - radius * post_dead_zone->y) };
                player_control_debug_draw_box(&post_dead_zone_position, &k_crosshair_size, k_post_dz_color);
            }
            {
                int16_point2d baked_position = { short(stick_center.x + radius * baked->x * aspect_factor), short(stick_center.y - radius * baked->y) };
                player_control_debug_draw_box(&baked_position, &k_crosshair_size, k_green);
            }
        }
    }

    {
        c_simple_font_screen_display display;
        if (display.open_session(k_font_scale))
        {
            int16_point2d label_position = { short(center->x - 0.5f * display_size.x * aspect_factor), short(center->y - 0.5f * display_size.y) };
            long text_column, text_row;
            display.get_text_row_column_from_screen_pos(label_position, &text_column, &text_row);
            text_row--;
            display.draw(text_column, text_row, k_white, "%10s", name);
            display.close_session();
        }

        if (display.open_session(k_font_scale))
        {
            int16_point2d info_position = { short(center->x - 0.5f * display_size.x * aspect_factor), short(center->y + 0.5f * display_size.y) };
            long start_column, start_row;
            display.get_text_row_column_from_screen_pos(info_position, &start_column, &start_row);
            start_column -= 6;
            long row = start_row + 1;
            display.draw(start_column, row, k_raw_color, "raw: ");
            display.draw(start_column + 9, row, k_white, "(%+.5f, %+.5f)", raw->x, raw->y);
            row += 2;
            display.draw(start_column, row, k_post_dz_color, "post_dz: ");
            display.draw(start_column + 9, row, k_white, "(%+.5f, %+.5f)", post_dead_zone->x, post_dead_zone->y);
            row += 2;
            display.draw(start_column, row, k_green, "baked: ");
            display.draw(start_column + 9, row, k_white, "(%+.5f, %+.5f)", baked->x, baked->y);
            row += 2;
            display.close_session();
        }
    }
}

void player_control_debug_draw_box(int16_point2d const * center, int16_point2d const * size, unsigned long color)
{
    real_point2d half_size;
    set_real_point2d(&half_size, 0.5f * size->x, 0.5f * size->y);

    vector2d aspect_ratio_scaling = interface_get_aspect_ratio_scaling();
    float aspect_ratio = aspect_ratio_scaling.i / aspect_ratio_scaling.j;
    half_size.x *= aspect_ratio;

    real_point2d points[4];
    set_real_point2d(&points[0], center->x - half_size.x, center->y - half_size.y);
    set_real_point2d(&points[1], center->x + half_size.x, center->y - half_size.y);
    set_real_point2d(&points[2], center->x + half_size.x, center->y + half_size.y);
    set_real_point2d(&points[3], center->x - half_size.x, center->y + half_size.y);

    unsigned long colors[4];
    colors[0] = colors[1] = colors[2] = colors[3] = color;
    render_debug_screenspace_quad(true, points, colors);
}

void player_control_debug_draw_arc(int16_point2d const * center, float radius, float start_angle, float end_angle, unsigned long color)
{
    long const k_steps = 64;
    float arc_span = end_angle - start_angle;
    float angular_step = fabs(arc_span) / k_steps;
    vector2d scale = interface_get_aspect_ratio_scaling();
    float aspect_factor = scale.i / scale.j;
    float point_angle = start_angle;
    int16_point2d points[k_steps];
    for (long point_index = 0; point_index < k_steps; point_index++)
    {
        set_point2d(&points[point_index],
            short(center->x + radius * cosine(point_angle) * aspect_factor),
            short(center->y + radius * sine(point_angle)));
        point_angle += angular_step;
    }

    c_render_debug_line_drawer line_drawer;
    line_drawer.set_color(color);
    for (long point_index = 1; point_index < k_steps; point_index++)
        line_drawer.add_line_2d(&points[point_index - 1], &points[point_index]);
    if (fabs(arc_span / k_pi) < k_real_epsilon)
        line_drawer.add_line_2d(&points[k_steps - 1], &points[0]);
}

void player_control_debug_draw_circle(int16_point2d const * center, float radius, unsigned long color)
{
    player_control_debug_draw_arc(center, radius, 0.0f, k_full_circle, color);
}

void player_control_debug_render_toggle(void)
{
    debug_player_input = !debug_player_input;
}
