#pragma once
#ifndef __STORY_COMPONENTS_H__
#define __STORY_COMPONENTS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_story_parameters
{
public:
    c_cui_story_parameters(void);
    c_cui_story_parameters(long terminal_definition_index) :
        m_terminal_definition_index(terminal_definition_index)
    {
    }

private:
    long m_terminal_definition_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STORY_COMPONENTS_H__

