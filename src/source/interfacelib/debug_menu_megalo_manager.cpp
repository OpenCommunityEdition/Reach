#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_megalo_manager.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_megalo_manager.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\interface\debug_menu\debug_menu_item_numbered.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\network_session_interface.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static bool g_game_variant_scratchpad_changed;
static c_game_variant g_game_variant_scratchpad;

/* ---------- public code */

void debug_menu_megalo_manager_add_if_necessary(c_debug_menu * menu)
{
    if (game_is_ui_shell())
    {
        c_debug_menu * megalo_menu = new c_debug_menu_megalo_manager(menu);
        c_debug_menu_item * item = new c_debug_menu_item_numbered(menu, "megalo", megalo_menu, false);
        menu->add_item(item);
    }
}

void debug_menu_megalo_manager_notify_changed_variant(void)
{
    g_game_variant_scratchpad_changed = true;
}

c_debug_menu_megalo_manager::c_debug_menu_megalo_manager(c_debug_menu * parent) :
    c_debug_menu_scroll(parent, 16, "Megalo!")
{
    g_game_variant_scratchpad.set_game_engine_index(_game_engine_type_custom);
    c_game_engine_custom_variant * custom_variant = g_game_variant_scratchpad.get_custom_variant_writeable();

    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_megalo_score_to_win))) c_debug_menu_item_megalo_score_to_win(this, custom_variant));
    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_megalo_fire_teams_enabled))) c_debug_menu_item_megalo_fire_teams_enabled(this, custom_variant));
}

void c_debug_menu_megalo_manager::notify_activated(void)
{
    c_debug_menu::notify_activated();
    rebuild_menu();
}

void c_debug_menu_megalo_manager::notify_closed(void)
{
    if (g_game_variant_scratchpad_changed)
    {
        if (!network_squad_session_set_game_variant(&g_game_variant_scratchpad))
        {
            generate_event(_event_critical, "megalogamengine:failed to set network session game variant");
        }
    }
    g_game_variant_scratchpad_changed = false;
}

/* ---------- private code */

void c_debug_menu_megalo_manager::rebuild_menu(void)
{
    c_game_variant const * game_variant = network_squad_session_get_game_variant();

    set_num_items(2);
    m_user_defined_option_item_count = 0;

    if (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom)
    {
        g_game_variant_scratchpad.copy_from_unsafe(game_variant);
        g_game_variant_scratchpad_changed = false;

        c_game_engine_custom_variant * custom_variant = g_game_variant_scratchpad.get_custom_variant_writeable();
        for (long option_index = 0; option_index < custom_variant->user_defined_option_count(); option_index++)
        {
            c_debug_menu_item * item = new (m_user_defined_option_items[m_user_defined_option_item_count]) c_debug_menu_item_megalo_user_defined_option(this, custom_variant, option_index);
            m_user_defined_option_item_count++;
            add_item(item);
        }
    }
}
