#pragma once
#ifndef __DEBUG_MENU_TAG_BROWSER_H__
#define __DEBUG_MENU_TAG_BROWSER_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_scroll.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_tag_browser :
    public c_debug_menu_scroll
{
public:
    c_debug_menu_tag_browser(c_debug_menu * parent, short num_visible, char const * name, unsigned long group_tag);
    virtual void open(void);
    virtual void close(bool selected);
    virtual void notify_selected(short selection);
    virtual char const * get_caption(void);

protected:
    virtual void tag_selected(char const * tag_name) = 0;

private:
    bool include_extension(char const * filename);
    bool allocate_item(char const * name);
    void rebuild_menu(void);

    enum
    {
        k_storage_size = 3072,
        k_path_length = 512,
        k_selection_stack_depth = 32,
    };

    unsigned long m_group_tag;                        // 0x0230
    unsigned long m_storage[k_storage_size];          // 0x0234
    unsigned long m_storage_used;                     // 0x3234
    char m_current_path[k_path_length];               // 0x3238
    short m_selection_stack[k_selection_stack_depth]; // 0x3438
    short m_stack_depth;                              // 0x3478
};

class c_debug_menu_scenario_loader :
    public c_debug_menu_tag_browser
{
public:
    c_debug_menu_scenario_loader(c_debug_menu * parent, short num_visible, char const * name);

protected:
    virtual void tag_selected(char const * tag_name);
};

class c_debug_menu_object_dropper :
    public c_debug_menu_tag_browser
{
public:
    c_debug_menu_object_dropper(c_debug_menu * parent, short num_visible, char const * name);

protected:
    virtual void tag_selected(char const * tag_name);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_TAG_BROWSER_H__
