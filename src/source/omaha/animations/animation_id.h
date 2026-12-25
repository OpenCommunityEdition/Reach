#pragma once
#ifndef __ANIMATION_ID_H__
#define __ANIMATION_ID_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_animation_id
{
public:
    c_animation_id(void);
    ~c_animation_id(void);
    bool valid(void) const;
    void clear(void);
    short get_index(void) const;
    short get_subgraph(void) const;
    void set_subgraph(short subgraph);
    void set_index(short index);
    bool operator==(c_animation_id const & rsa) const;
    bool operator!=(c_animation_id const & rsa) const;
    c_animation_id(void);
    ~c_animation_id(void);
    bool valid(void) const;

private:
    short m_subgraph; // 0x0
    short m_index; // 0x2
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_ID_H__
