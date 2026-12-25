#pragma once
#ifndef __FILE_BROWSER_NEW_ITEM_DATA_H__
#define __FILE_BROWSER_NEW_ITEM_DATA_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_catalog_data;
class c_file_browser_remote_search_data;
class c_file_browser_predefined_search_data;
class c_file_browser_recommendation_data;

class c_file_browser_new_item_data
{
public:
    c_file_browser_new_item_data(void);

    bool get_new_file_share(void);
    bool get_new_recommended(void);
    bool get_new_remote_search(long saved_search_index);
    bool get_new_predefined_search(long predefined_search_index);

    void viewed_file_share(e_controller_index controller_index);
    void viewed_recommended(e_controller_index controller_index);
    void viewed_remote_search(e_controller_index controller_index, long saved_search_index);
    void viewed_predefined_search(e_controller_index controller_index, unsigned __int64 predefined_search_id);

    void update(
        e_controller_index controller_index,
        c_file_browser_catalog_data * catalog_data,
        c_file_browser_remote_search_data * remote_search_data,
        c_file_browser_predefined_search_data * predefined_search_data,
        c_file_browser_recommendation_data * recommendation_data);

private:
    bool m_new_file_share; // 0x0
    bool m_new_recommended; // 0x1
    bool m_new_remote_search[5]; // 0x2
    bool m_new_predefined_search[10]; // 0x7
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_NEW_ITEM_DATA_H__

