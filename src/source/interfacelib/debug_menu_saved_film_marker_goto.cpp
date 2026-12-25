#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_saved_film_marker_goto.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_saved_film_marker_goto.h"

#include "omaha\interface\debug_menu\debug_menu_item_numbered.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_saved_film_marker_goto::c_debug_menu_saved_film_marker_goto(c_debug_menu * parent, short num_visible, char const * name) :
    c_debug_menu_scroll(parent, num_visible, name)
{
    long marker_index = 0;
    c_static_string<256> marker_name;
    long marker_time;

    while (saved_film_manager_get_marker_information(marker_index, &marker_time, &marker_name))
    {
        float marker_seconds = (float)(marker_time / 30);
        marker_name.append_print(" - %.1f", marker_seconds);
        add_item(new(debug_menu_malloc(sizeof(c_debug_menu_item_numbered))) c_debug_menu_item_numbered(this, marker_name.get_string(), NULL, false));
        marker_index++;
    }
}

bool saved_film_manager_get_marker_information(long marker_index, long * out_marker_time, c_static_string<256> * out_marker_name)
{
    return false;
}

void c_debug_menu_saved_film_marker_goto::notify_selected(short selection)
{
    saved_film_manager_seek_to_marker_hs(get_selection());
    debug_menu_close();
}

/* ---------- private code */
