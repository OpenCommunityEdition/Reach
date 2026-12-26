#ifndef __CUI_SCREEN_PIPE_H__
#define __CUI_SCREEN_PIPE_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_pipe;

class c_cui_screen_pipe_endpoint
{
public:
    void connect(c_cui_screen_pipe * pipe);

private:
    c_cui_screen_pipe * m_pipe;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_SCREEN_PIPE_H__

