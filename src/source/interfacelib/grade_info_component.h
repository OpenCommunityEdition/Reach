#pragma once
#ifndef __GRADE_INFO_COMPONENT_H__
#define __GRADE_INFO_COMPONENT_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "blamlib\player_grades.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_grade_info_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_player_grade, char, k_player_grade_none, k_player_grade_count> t_player_grade_enum;
    typedef c_enum<e_player_sub_grade, char, NONE, k_player_sub_grade_count> t_player_sub_grade_enum;

    c_grade_info_component(void);
    c_grade_info_component(c_grade_info_component const & other);

    long get_cookie_count(void) const;
    void set_cookie_count(long cookie_count);
    t_player_grade_enum get_player_grade(void) const;
    void set_player_grade(t_player_grade_enum player_grade);
    t_player_sub_grade_enum get_player_sub_grade(void) const;
    void set_player_sub_grade(t_player_sub_grade_enum player_sub_grade);
    c_cui_string_id get_grade_name(void) const;
    long get_grade_image_index(void) const;
    long get_grade_cookie_count(void) const;
    c_cui_string_id get_next_grade_name(void) const;
    long get_next_grade_cookie_count(void) const;
    long get_next_grade_remaining_cookie_count(void) const;
    bool is_max_grade(void) const;

protected:
    void update_cookie_info(void);

    long m_cookie_count;
    e_player_grade m_player_grade;
    e_player_sub_grade m_player_sub_grade;
    bool m_is_max_grade;
    long m_grade_name;
    short m_grade_image_index;
    long m_grade_cookie_count;
    long m_next_grade_name;
    long m_next_grade_cookie_count;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GRADE_INFO_COMPONENT_H__

