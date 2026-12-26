#pragma once
#ifndef __CUI_SCREEN_COLLECTION_H__
#define __CUI_SCREEN_COLLECTION_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_list.h"
#include "omaha\interface\cui\cui_vector.h"

/* ---------- constants */

enum
{
    k_cui_maximum_screens = 16,
};

/* ---------- definitions */

class c_cui_component;
class c_cui_screen_widget;

class c_cui_screen_collection
{
public:
    ~c_cui_screen_collection(void);

    c_cui_screen_widget * get(long index) const;
    bool add(c_cui_screen_widget * screen);
    bool insert(long index, c_cui_screen_widget * screen);
    bool remove(c_cui_screen_widget * screen);
    bool destroy(c_cui_screen_widget * screen);
    void destroy_all(void);

private:
    c_cui_static_vector<c_cui_component *, k_cui_maximum_screens> m_screens;
    c_cui_static_vector<c_cui_component *, k_cui_maximum_screens> m_named_screens;
    c_cui_list<c_cui_component> m_screen_list;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_SCREEN_COLLECTION_H__

