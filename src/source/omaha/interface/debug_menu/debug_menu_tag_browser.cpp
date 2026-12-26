/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_tag_browser.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\cheats.h"
#include "omaha\interface\debug_menu\debug_menu_item_numbered.h"
#include "omaha\main\main_game_launch.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_file_index.h"
#include "omaha\tag_files\tag_group_files.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_tag_browser::c_debug_menu_tag_browser(
    c_debug_menu * parent,
    short num_visible,
    char const * name,
    unsigned long group_tag) :
    c_debug_menu_scroll(parent, num_visible, name)
{
    m_group_tag = group_tag;
    strncpy(m_current_path, "", sizeof(m_current_path));
    m_storage_used = 0;
    m_stack_depth = 0;
}

void c_debug_menu_tag_browser::open(void)
{
    c_debug_menu_scroll::open();
    strncpy(m_current_path, "", sizeof(m_current_path));
    m_stack_depth = 0;
    rebuild_menu();
}

void c_debug_menu_tag_browser::close(bool selected)
{
    if (strlen(m_current_path) <= strlen(""))
    {
        c_debug_menu::close(selected);
    }
    else
    {
        long last_slash = NONE;
        long previous_slash = NONE;
        for (long index = 0; index < NUMBEROF(m_current_path) && m_current_path[index] != '\0'; index++)
        {
            if (m_current_path[index] == '\\')
            {
                previous_slash = last_slash;
                last_slash = index;
            }
        }
        m_current_path[previous_slash + 1] = '\0';
        rebuild_menu();
        m_stack_depth = static_cast<short>(PIN(m_stack_depth - 1, 0, NUMBEROF(m_selection_stack) - 1));
        set_selection(static_cast<short>(PIN(m_selection_stack[m_stack_depth], 0, MAX(get_num_items() - 1, 0))));
    }
}

void c_debug_menu_tag_browser::notify_selected(short selection)
{
    if (strstr(get_item(selection)->get_name(), "\\") != NULL)
    {
        assert_decomp(
            VALID_INDEX(m_stack_depth, NUMBEROF(m_selection_stack)),
            "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_tag_browser.cpp",
            102);
        m_selection_stack[m_stack_depth] = get_selection();
        m_stack_depth = static_cast<short>(PIN(m_stack_depth + 1, 0, NUMBEROF(m_selection_stack) - 1));
        strncat(m_current_path, get_item(selection)->get_name(), sizeof(m_current_path));
        rebuild_menu();
        set_selection(0);
    }
    else
    {
        char full_path[k_path_length];
        strncpy(full_path, m_current_path, sizeof(full_path));
        strncat(full_path, get_item(selection)->get_name(), sizeof(full_path));
        if (strlen(full_path) > strlen(""))
        {
            tag_selected(full_path + strlen(""));
        }
    }
}

char const * c_debug_menu_tag_browser::get_caption(void)
{
    char const * result = "";
    if (strlen(m_current_path) >= strlen(""))
    {
        result = m_current_path + strlen("");
    }
    return result;
}

c_debug_menu_scenario_loader::c_debug_menu_scenario_loader(
    c_debug_menu * parent,
    short num_visible,
    char const * name) :
    c_debug_menu_tag_browser(parent, num_visible, name, 'scnr')
{
}

void c_debug_menu_scenario_loader::tag_selected(char const * tag_name)
{
    char map_name[1024];
    char * search = map_name;
    char * last_dot = NULL;

    strncpy(map_name, tag_name, sizeof(map_name));
    while ((search = strstr(search, ".")) != NULL)
    {
        last_dot = search;
        search++;
    }
    if (last_dot != NULL)
    {
        *last_dot = '\0';
    }
    main_game_launch(map_name);
}

c_debug_menu_object_dropper::c_debug_menu_object_dropper(
    c_debug_menu * parent,
    short num_visible,
    char const * name) :
    c_debug_menu_tag_browser(parent, num_visible, name, 'obje')
{
}

void c_debug_menu_object_dropper::tag_selected(char const * tag_name)
{
    cheat_drop_tag_name(tag_name);
}

/* ---------- private code */

bool c_debug_menu_tag_browser::include_extension(char const * filename)
{
    bool result = false;
    char const * extension = csstristr(filename, ".");
    if (extension != NULL)
    {
        extension++;
    }

    if (m_group_tag == NONE)
    {
        result = true;
    }
    else if (extension != NULL)
    {
        s_tag_group const * matching_group = NULL;
        for (s_tag_group const * group = tag_group_get_next(NULL); group != NULL; group = tag_group_get_next(group))
        {
            if (csstricmp(group->name, extension) == 0)
            {
                matching_group = group;
                break;
            }
        }

        while (matching_group != NULL)
        {
            if (matching_group->group_tag == m_group_tag)
            {
                result = true;
                break;
            }
            matching_group = tag_group_get(matching_group->parent_group_tag);
        }
    }

    return result;
}

bool c_debug_menu_tag_browser::allocate_item(char const * name)
{
    size_t name_size = strlen(name) + 1;
    size_t const item_size = 6;
    bool result = false;

    if (m_storage_used + item_size + name_size < NUMBEROF(m_storage) && get_num_items() < k_debug_menu_maximum_items)
    {
        char * item_name = reinterpret_cast<char *>(&m_storage[m_storage_used]);
        csstrnzcpy(item_name, name, name_size);
        m_storage_used += static_cast<unsigned long>(name_size);
        add_item(new(&m_storage[m_storage_used]) c_debug_menu_item_numbered(this, item_name, NULL, true));
        m_storage_used += static_cast<unsigned long>(item_size);
        result = true;
    }

    return result;
}

void c_debug_menu_tag_browser::rebuild_menu(void)
{
    size_t current_path_length = strlen(m_current_path);
    set_num_items(0);
    m_storage_used = 0;

    void const * tag_file_index = tag_group_files_try_to_get_master_tag_file_index_DONT_CACHE_DONT_MODIFY();
    s_tag_file_index_entry entry;
    if (tag_file_index != NULL)
    {
        tag_file_index_iterator iterator;
        tag_file_index_iterator_new(&iterator, tag_file_index, m_group_tag, NULL, false);

        while (tag_file_index_iterator_next(&iterator, &entry))
        {
            if (entry.get_wide_block_index() != NONE)
            {
                char const * tag_name = entry.name;
                long character_index;
                bool is_file;
                if (tag_name != NULL && strlen(tag_name) != 0 && tag_name[0] != '@' && strstr(tag_name, m_current_path) == tag_name)
                {
                    char const * relative_name = tag_name + current_path_length;
                    char display_name[k_path_length] = "";
                    character_index = 0;
                    is_file = true;

                    while (relative_name[character_index] != '\0' && VALID_INDEX(character_index + 1, NUMBEROF(display_name)))
                    {
                        display_name[character_index] = relative_name[character_index];
                        display_name[character_index + 1] = '\0';
                        if (display_name[character_index] == '\\')
                        {
                            is_file = false;
                            break;
                        }
                        character_index++;
                    }

                    if (is_file)
                    {
                        char const * group_name = tag_group_get_name(entry.group_tag);
                        strncat(display_name, ".", sizeof(display_name));
                        strncat(display_name, group_name, sizeof(display_name));
                    }

                    if (!is_file || include_extension(display_name))
                    {
                        bool already_present = false;
                        for (long item_index = 0; item_index < get_num_items(); item_index++)
                        {
                            if (strcmp(get_item(static_cast<short>(item_index))->get_name(), display_name) == 0)
                            {
                                already_present = true;
                                break;
                            }
                        }

                        if (!already_present && !allocate_item(display_name))
                        {
                            break;
                        }
                    }
                }
            }
        }
    }

    sort_items_alphabetically();
}
