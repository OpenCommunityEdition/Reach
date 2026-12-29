#pragma once
#ifndef __MAP_DATA_COMPONENT_H__
#define __MAP_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

#ifndef __E_MAP_TYPE_DEFINED__
#define __E_MAP_TYPE_DEFINED__
enum e_map_type
{
    _map_type_none = 0,
    _map_type_campaign = 1,
    _map_type_multiplayer = 2,
    _map_type_firefight = 3,
    k_map_type_count = 4
};
#endif

/* ---------- definitions */

class c_map_data_component :
    public c_cui_object_component
{
public:
    struct s_item
    {
        s_item(e_map_id map_id, wchar_t const * name, wchar_t const * description);
        s_item(e_map_id map_id, wchar_t const * name, wchar_t const * description, bool locked);
        s_item(e_map_id map_id, wchar_t const * name, wchar_t const * description, unsigned __int64 marketplace_offer_id);

        e_map_id map_id;
        c_static_wchar_string<32> name;
        c_static_wchar_string<128> description;
        bool is_locked;
        bool is_dlc;
        unsigned __int64 marketplace_offer_id;
        e_campaign_difficulty_level best_completion_difficulty_solo;
        e_campaign_difficulty_level best_completion_difficulty_coop;
    };

    c_map_data_component(void);
    long get_item_count(void) const;
    long get_current_map_index(void) const;
    bool is_item_locked(long index) const;
    bool is_item_dlc(long index) const;
    unsigned __int64 get_item_marketplace_offer_id(long index) const;
    c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> get_item_best_completion_difficulty_solo(long index) const;
    c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> get_item_best_completion_difficulty_coop(long index) const;
    long get_item_map_id(long index) const;
    wchar_t const * get_item_name(long index) const;
    wchar_t const * get_item_description(long index) const;
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    c_enum<e_map_type, char, _map_type_none, k_map_type_count> get_map_type(void) const;
    void set_map_type(c_enum<e_map_type, char, _map_type_none, k_map_type_count> map_type);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    static unsigned int const k_max_item_count = 64;

    void update_campaign(e_campaign_id campaign_id);
    void update_multiplayer(void);
    void update_firefight(void);
    static bool compare_campaign_items_sort(void const * a, void const * b, void const * context);
    static bool compare_items_sort(void const * a, void const * b, void const * context);

    e_controller_index m_controller_index;
    e_map_type m_map_type;
    c_cui_static_vector<s_item, k_max_item_count> m_items;
    __declspec(align(8)) long m_current_map_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MAP_DATA_COMPONENT_H__
