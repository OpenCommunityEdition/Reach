#pragma once
#ifndef __USER_INTERFACE_WIDGET_GROUP_H__
#define __USER_INTERFACE_WIDGET_GROUP_H__

/* ---------- headers */

#include "omaha\interface\user_interface.h"

#include "omaha\game\campaign_metagame_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_user_interface_globals_tag = 'wgtz',
    k_user_interface_shared_globals_tag = 'wigl',
};

enum e_gui_error_category
{
    _gui_error_category_default = 0,
    _gui_error_category_networking,
    _gui_error_category_storage,
    _gui_error_category_controller,
    k_gui_error_category_count
};

enum e_gui_error_icon
{
    _gui_error_icon_default = 0,
    _gui_error_icon_download_started,
    _gui_error_icon_transfer_paused,
    _gui_error_icon_upload_started,
    _gui_error_icon_transfer_complete,
    k_gui_error_icon_count
};

enum e_gui_alert_description_flags
{
    _gui_alert_description_flag_allow_auto_dismissal = 0,
    _gui_alert_description_flag_show_spinner,
    k_gui_alert_description_flag_count
};

/* ---------- definitions */

struct s_user_interface_color_preset
{
    long name;
    argb_color color;
};

struct s_user_interface_color_list
{
    s_tag_block player_text_tint_colors;
    s_tag_block team_text_tint_colors;
    s_tag_block player_bitmap_tint_colors;
    s_tag_block team_bitmap_tint_colors;
};

struct s_pgcr_enemy_to_category_entry
{
    c_enum<e_campaign_metagame_bucket_type, char, 0, k_campaign_metagame_bucket_type_count, s_default_enum_string_resolver> bucket_type;
    c_enum<e_campaign_metagame_bucket_class, char, 0, k_campaign_metagame_bucket_class_count, s_default_enum_string_resolver> bucket_class;
};

struct s_cui_pgcr_incident
{
    long incident_name;
    long maximum_stat_count;
};

struct s_pgcr_incident
{
    long incident_name;
    long value;
};

struct s_gui_alert_description
{
    long error_name;
    union
    {
        unsigned char data[0xC];
        struct
        {
            unsigned char flags;
            c_enum_no_init<e_gui_error_category, unsigned char, _gui_error_category_default, k_gui_error_category_count> error_category;
            c_enum_no_init<e_gui_error_icon, unsigned char, _gui_error_icon_default, k_gui_error_icon_count> error_icon;
            unsigned char unused;
            long title_string;
            long message_string;
        };
    };
};

struct s_gui_dialog_description
{
    long dialog_name;
    unsigned char data[0x24];
};

struct s_user_interface_shared_globals
{
    union
    {
    unsigned char pad_0[0x84];
        struct
        {
            float reserved_00;
            float near_clip_plane_distance;
            float projection_plane_distance;
            float far_clip_plane_distance;
        };
        struct
        {
            unsigned char pad_00[0x10];
            s_tag_reference ui_string_list;
            union
            {
            unsigned char pad_20[0x50 - 0x20];
                s_tag_reference weapon_string_list;
            };
            s_tag_reference main_menu_music;
            long main_menu_music_fade_time;
        };
    };
    s_tag_block color_presets;
    s_tag_block color_lists;
    union
    {
    unsigned char pad_9C[0xE0 - 0x9C];
        struct
        {
            unsigned char reserved_9C[0xA0 - 0x9C];
            s_tag_reference default_sounds;
        };
        struct
        {
            unsigned char pad_before_alerts[0xB0 - 0x9C];
            s_tag_block alert_descriptions;
            s_tag_block dialog_descriptions;
            vector2d aspect_ratio_content_scale_factor[2];
        };
    };
    long spartan_appearance_biped_name_id;
    char spartan_appearance_ai_squad_name[32];
    long spartan_appearance_ai_starting_position;
    long elite_appearance_biped_name_id;
    char elite_appearance_ai_squad_name[32];
    long elite_appearance_ai_starting_position;
    long navigation_tab_delay;
    unsigned long navigation_tab_fast_wait;
    unsigned long navigation_tab_fast_delay;
    unsigned char reserved_13C[0x158 - 0x13C];
    s_tag_block pgcr_incidents;
};

struct s_gui_alert_description_design_mode_comparator
{
    typedef s_gui_alert_description t_element_type;
    bool operator()(s_gui_alert_description const *lhs, s_gui_alert_description const *rhs) const;
};

struct s_gui_dialog_description_design_mode_comparator
{
    typedef s_gui_dialog_description t_element_type;
    bool operator()(s_gui_dialog_description const *lhs, s_gui_dialog_description const *rhs) const;
};

class c_pgcr_incident_block_struct_vtable :
    public c_null_tag_vtable
{
public:
    static bool on_new_proc(void *data);
};

/* ---------- prototypes */

extern bool cui_definitions_postprocess_overlay_cameras_block(s_tag_block *block, bool for_editor);

extern bool postprocess_pgcr_enemy_to_category_entry_block(long tag_index, void *element, bool for_editor);
extern bool user_interface_shared_globals_postprocess(long tag_index, bool for_editor);
extern bool postprocess_user_interface_globals_tag(long tag_index, bool for_editor);
extern bool postprocess_user_interface_globals(s_user_interface_tag_globals *globals, bool for_editor);
extern s_user_interface_tag_globals const * user_interface_globals_definition_get(long tag_index);
extern s_user_interface_shared_globals const * user_interface_shared_globals_definition_get(long tag_index);

extern s_user_interface_shared_globals const * user_interface_shared_tag_globals_try_and_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_WIDGET_GROUP_H__
