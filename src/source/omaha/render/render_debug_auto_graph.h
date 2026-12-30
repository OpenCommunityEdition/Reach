#pragma once
#ifndef __RENDER_DEBUG_AUTO_GRAPH_H__
#define __RENDER_DEBUG_AUTO_GRAPH_H__

/* ---------- headers */

/* ---------- constants */

enum e_auto_graph_domain
{
    _auto_graph_domain_0 = 0,
    _auto_graph_domain_1 = 1,
    k_auto_graph_domain_count
};

/* ---------- definitions */

/* ---------- prototypes */

extern void render_debug_auto_graph(char const * name, float value, e_auto_graph_domain domain);
extern void render_debug_auto_graph_initialize(void);
extern void render_debug_auto_graph_dispose(void);
extern void render_debug_auto_graph_update(float dt);
extern void render_debug_auto_graph_game_tick(void);
extern void render_debug_auto_graph_draw(void);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_DEBUG_AUTO_GRAPH_H__

