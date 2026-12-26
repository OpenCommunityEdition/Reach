/* ---------- headers */

#include "omaha\camera\camera.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\editor\editor_stubs.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\input_xenon.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\interface\gui_screens\scoreboard\gui_screen_scoreboard.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\main\main.h"
#include "omaha\objects\objects.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\camera.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool camera_input_inhibited(e_controller_index controller_index)
{
    bool inhibit = false;
    c_cui_screen_manager * screen_manager = cui_screen_manager_get();
    e_window_index window_index = user_interface_get_window_for_controller(controller_index);
    c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> active_flags =
        screen_manager->get_active_category_flags(_console_window) |
        screen_manager->get_active_category_flags(window_index);
    c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> closing_flags =
        screen_manager->get_closing_category_flags(_console_window) |
        screen_manager->get_closing_category_flags(window_index);
    c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> active_mask;
    active_mask.set_all();
    active_mask.set(static_cast<e_cui_screen_category>(4), false);
    active_mask.set(static_cast<e_cui_screen_category>(5), false);
    active_mask.set(_cui_screen_category_8, false);
    active_mask.set(_cui_screen_category_scoreboard, c_gui_screen_scoreboard::is_scoreboard_interactive(controller_index));
    active_mask.set(static_cast<e_cui_screen_category>(14), false);
    c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> inhibited_closing_categories = active_mask;
    inhibited_closing_categories.set(_cui_screen_category_default, false);
    inhibit |= !((active_flags & active_mask) | (closing_flags & inhibited_closing_categories)).is_clear();
    inhibit |= main_events_pending();
    inhibit |= game_in_editor() && (input_get_mouse_state() == NULL || editor_input_inhibited());
    inhibit |= debug_menu_get_active();
    return inhibit;
}

c_camera::c_camera(void)
{
    m_base_camera_flags.clear();
    m_object_index = NONE;
    m_move_instantly_ticks = 0;
}

void c_camera::pre_update(void)
{
    get_target();
}

void c_camera::post_update(s_observer_command * result)
{
    if (m_base_camera_flags.test(_move_instantly))
    {
        result->timer = 0.0f;
        long remaining = m_move_instantly_ticks - 1;
        m_move_instantly_ticks = remaining;
        if (remaining == 0)
        {
            m_base_camera_flags.set(_move_instantly, false);
        }
    }
}

void c_camera::set_next_move_instantly(void)
{
    m_move_instantly_ticks = 5;
    m_base_camera_flags.set(_move_instantly, true);
}

long c_camera::get_target(void) const
{
    return m_object_index;
}

void c_camera::set_target(long object_index)
{
    assert_tag_debug_untracked_jul_11_2011(145, object_index==NONE || object_get(object_index)!=NULL);
    m_object_index = object_index;
}

void c_camera::handle_deleted_player(long player_index)
{
}

void c_camera::handle_deleted_object(long object_index)
{
    if (m_object_index == object_index)
    {
        m_object_index = NONE;
    }
}

void c_camera::assemble_screen_effects(c_global_screen_effect_state * state)
{
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- reverse engineering */

// char const **global_camera_mode_names; // "?global_camera_mode_names@@3PAPBDA"

// bool camera_input_inhibited(enum e_controller_index);
// public: class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_cui_screen_manager::get_active_category_flags(enum e_window_index) const;
// public: class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_cui_screen_manager::get_closing_category_flags(enum e_window_index) const;
// public: c_camera::c_camera(void);
// public: void c_camera::pre_update(void);
// public: void c_camera::post_update(struct s_observer_command *);
// public: void c_camera::set_next_move_instantly(void);
// public: virtual long c_camera::get_target(void) const;
// public: virtual void c_camera::set_target(long);
// public: virtual void c_camera::handle_deleted_player(long);
// public: virtual void c_camera::handle_deleted_object(long);
// public: virtual void c_camera::assemble_screen_effects(class c_global_screen_effect_state *);
// public: void c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::clear(void);
// public: bool c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::test(enum c_camera::e_base_camera_flags) const;
// public: void c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::set(enum c_camera::e_base_camera_flags, bool);
// public: bool c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::is_clear(void) const;
// public: void c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::set_all(void);
// public: void c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::set(enum e_cui_screen_category, bool);
// public: class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::operator&(class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> const &) const;
// public: class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::operator|(class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> const &) const;
// public: static bool c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::valid_bit(enum c_camera::e_base_camera_flags);
// private: static long c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::flag_size_type(enum c_camera::e_base_camera_flags);
// public: static class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::make_mask_from_range(enum e_cui_screen_category, enum e_cui_screen_category);
// public: void c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::set_unsafe(unsigned long);
// private: static unsigned long c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::make_mask_with_all_valid_bits_on_size_type(void);
// public: bool c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::valid(void) const;
// private: static unsigned long c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::make_N_bit_mask_size_type(enum e_cui_screen_category);

//bool camera_input_inhibited(enum e_controller_index)
//{
//    mangled_ppc("?camera_input_inhibited@@YA_NW4e_controller_index@@@Z");
//};

//public: class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_cui_screen_manager::get_active_category_flags(enum e_window_index) const
//{
//    mangled_ppc("?get_active_category_flags@c_cui_screen_manager@@QBA?AV?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@W4e_window_index@@@Z");
//};

//public: class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_cui_screen_manager::get_closing_category_flags(enum e_window_index) const
//{
//    mangled_ppc("?get_closing_category_flags@c_cui_screen_manager@@QBA?AV?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@W4e_window_index@@@Z");
//};

//public: c_camera::c_camera(void)
//{
//    mangled_ppc("??0c_camera@@QAA@XZ");
//};

//public: void c_camera::pre_update(void)
//{
//    mangled_ppc("?pre_update@c_camera@@QAAXXZ");
//};

//public: void c_camera::post_update(struct s_observer_command *)
//{
//    mangled_ppc("?post_update@c_camera@@QAAXPAUs_observer_command@@@Z");
//};

//public: void c_camera::set_next_move_instantly(void)
//{
//    mangled_ppc("?set_next_move_instantly@c_camera@@QAAXXZ");
//};

//public: virtual long c_camera::get_target(void) const
//{
//    mangled_ppc("?get_target@c_camera@@UBAJXZ");
//};

//public: virtual void c_camera::set_target(long)
//{
//    mangled_ppc("?set_target@c_camera@@UAAXJ@Z");
//};

//public: virtual void c_camera::handle_deleted_player(long)
//{
//    mangled_ppc("?handle_deleted_player@c_camera@@UAAXJ@Z");
//};

//public: virtual void c_camera::handle_deleted_object(long)
//{
//    mangled_ppc("?handle_deleted_object@c_camera@@UAAXJ@Z");
//};

//public: virtual void c_camera::assemble_screen_effects(class c_global_screen_effect_state *)
//{
//    mangled_ppc("?assemble_screen_effects@c_camera@@UAAXPAVc_global_screen_effect_state@@@Z");
//};

//public: void c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::clear(void)
//{
//    mangled_ppc("?clear@?$c_flags_no_init@W4e_base_camera_flags@c_camera@@J$00Us_default_enum_string_resolver@@@@QAAXXZ");
//};

//public: bool c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::test(enum c_camera::e_base_camera_flags) const
//{
//    mangled_ppc("?test@?$c_flags_no_init@W4e_base_camera_flags@c_camera@@J$00Us_default_enum_string_resolver@@@@QBA_NW4e_base_camera_flags@c_camera@@@Z");
//};

//public: void c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::set(enum c_camera::e_base_camera_flags, bool)
//{
//    mangled_ppc("?set@?$c_flags_no_init@W4e_base_camera_flags@c_camera@@J$00Us_default_enum_string_resolver@@@@QAAXW4e_base_camera_flags@c_camera@@_N@Z");
//};

//public: bool c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::is_clear(void) const
//{
//    mangled_ppc("?is_clear@?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@QBA_NXZ");
//};

//public: void c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::set_all(void)
//{
//    mangled_ppc("?set_all@?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@QAAXXZ");
//};

//public: void c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::set(enum e_cui_screen_category, bool)
//{
//    mangled_ppc("?set@?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@QAAXW4e_cui_screen_category@@_N@Z");
//};

//public: class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::operator&(class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> const &) const
//{
//    mangled_ppc("??I?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@QBA?AV0@ABV0@@Z");
//};

//public: class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::operator|(class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> const &) const
//{
//    mangled_ppc("??U?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@QBA?AV0@ABV0@@Z");
//};

//public: static bool c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::valid_bit(enum c_camera::e_base_camera_flags)
//{
//    mangled_ppc("?valid_bit@?$c_flags_no_init@W4e_base_camera_flags@c_camera@@J$00Us_default_enum_string_resolver@@@@SA_NW4e_base_camera_flags@c_camera@@@Z");
//};

//private: static long c_flags_no_init<enum c_camera::e_base_camera_flags, long, 1, struct s_default_enum_string_resolver>::flag_size_type(enum c_camera::e_base_camera_flags)
//{
//    mangled_ppc("?flag_size_type@?$c_flags_no_init@W4e_base_camera_flags@c_camera@@J$00Us_default_enum_string_resolver@@@@CAJW4e_base_camera_flags@c_camera@@@Z");
//};

//public: static class c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver> c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::make_mask_from_range(enum e_cui_screen_category, enum e_cui_screen_category)
//{
//    mangled_ppc("?make_mask_from_range@?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@SA?AV1@W4e_cui_screen_category@@0@Z");
//};

//public: void c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::set_unsafe(unsigned long)
//{
//    mangled_ppc("?set_unsafe@?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@QAAXK@Z");
//};

//private: static unsigned long c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::make_mask_with_all_valid_bits_on_size_type(void)
//{
//    mangled_ppc("?make_mask_with_all_valid_bits_on_size_type@?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@CAKXZ");
//};

//public: bool c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::valid(void) const
//{
//    mangled_ppc("?valid@?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@QBA_NXZ");
//};

//private: static unsigned long c_flags_no_init<enum e_cui_screen_category, unsigned long, 18, struct s_default_enum_string_resolver>::make_N_bit_mask_size_type(enum e_cui_screen_category)
//{
//    mangled_ppc("?make_N_bit_mask_size_type@?$c_flags_no_init@W4e_cui_screen_category@@K$0BC@Us_default_enum_string_resolver@@@@CAKW4e_cui_screen_category@@@Z");
//};

