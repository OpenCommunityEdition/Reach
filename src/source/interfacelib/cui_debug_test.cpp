#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_debug_test.cpp"
/* ---------- headers */

#include "interfacelib\cui_debug_test.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\interface\cui\debug\cui_debug.h"
#include "omaha\interface\cui\debug\cui_debug_path.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static bool parse_path(char const * path_string, s_cui_debug_path * path);
static void add_state_property_watch(s_cui_debug_state * state, s_cui_debug_path const & path);
static void remove_state_property_watch(s_cui_debug_state * state, s_cui_debug_path const & path);
static void clear_state_property_watches(s_cui_debug_state * state);
static void add_state_binding_watch(s_cui_debug_state * state, s_cui_debug_path const & path);
static void remove_state_binding_watch(s_cui_debug_state * state, s_cui_debug_path const & path);
static void clear_state_binding_watches(s_cui_debug_state * state);
static void clear_state(s_cui_debug_state * state);

/* ---------- globals */

/* ---------- public code */

void cui_debug_add_global_property_watch(char const * path_string)
{
    s_cui_debug_path path;
    if (parse_path(path_string, &path))
    {
        add_state_property_watch(cui_debug_get_global_state(), path);
    }
}

void cui_debug_remove_global_property_watch(char const * path_string)
{
    s_cui_debug_path path;
    if (parse_path(path_string, &path))
    {
        remove_state_property_watch(cui_debug_get_global_state(), path);
    }
}

void cui_debug_add_property_watch(char const * path_string)
{
    s_cui_debug_path path;
    if (parse_path(path_string, &path))
    {
        add_state_property_watch(cui_debug_get_state(), path);
    }
}

void cui_debug_remove_property_watch(char const * path_string)
{
    s_cui_debug_path path;
    if (parse_path(path_string, &path))
    {
        remove_state_property_watch(cui_debug_get_state(), path);
    }
}

void cui_debug_clear_global_property_watches(void)
{
    clear_state_property_watches(cui_debug_get_global_state());
}

void cui_debug_clear_property_watches(void)
{
    clear_state_property_watches(cui_debug_get_state());
}

void cui_debug_add_global_binding_watch(char const * path_string)
{
    s_cui_debug_path path;
    if (parse_path(path_string, &path))
    {
        add_state_binding_watch(cui_debug_get_global_state(), path);
    }
}

void cui_debug_remove_global_binding_watch(char const * path_string)
{
    s_cui_debug_path path;
    if (parse_path(path_string, &path))
    {
        remove_state_binding_watch(cui_debug_get_global_state(), path);
    }
}

void cui_debug_add_binding_watch(char const * path_string)
{
    s_cui_debug_path path;
    if (parse_path(path_string, &path))
    {
        add_state_binding_watch(cui_debug_get_state(), path);
    }
}

void cui_debug_remove_binding_watch(char const * path_string)
{
    s_cui_debug_path path;
    if (parse_path(path_string, &path))
    {
        remove_state_binding_watch(cui_debug_get_state(), path);
    }
}

void cui_debug_clear_global_binding_watches(void)
{
    clear_state_binding_watches(cui_debug_get_global_state());
}

void cui_debug_clear_binding_watches(void)
{
    clear_state_binding_watches(cui_debug_get_state());
}

void cui_debug_clear_global(void)
{
    clear_state(cui_debug_get_global_state());
}

void cui_debug_clear(void)
{
    clear_state(cui_debug_get_state());
}

/* ---------- private code */

static bool parse_path(char const * path_string, s_cui_debug_path * path)
{
    bool success = true;
    if (!cui_debug_parse_path(path_string, path))
    {
        generate_event(_event_error, "cui:debug: failed to parse path \"%s\"", path_string);
        success = false;
    }
    return success;
}

static void add_state_property_watch(s_cui_debug_state * state, s_cui_debug_path const & path)
{
    if (!state || !cui_static_vector_push_back(state->property_watches, path))
    {
        generate_event(_event_error, "cui:debug: couldn't add property watch '%s'", cui_debug_path_to_string(path).get_string());
    }
}

static void remove_state_property_watch(s_cui_debug_state * state, s_cui_debug_path const & path)
{
    bool removed = false;
    if (state)
    {
        s_cui_debug_path * end = state->property_watches.end();
        s_cui_debug_path * watch = cui_find(state->property_watches.begin(), end, path);
        if (watch != end)
        {
            state->property_watches.erase(watch);
            removed = true;
        }
    }
    if (!removed)
    {
        generate_event(_event_error, "cui:debug: couldn't remove binding watch '%s'", cui_debug_path_to_string(path).get_string());
    }
}

static void clear_state_property_watches(s_cui_debug_state * state)
{
    if (state)
    {
        state->property_watches.clear();
    }
}

static void add_state_binding_watch(s_cui_debug_state * state, s_cui_debug_path const & path)
{
    if (!state || !cui_static_vector_push_back(state->binding_watches, path))
    {
        generate_event(_event_error, "cui:debug: couldn't add binding watch '%s'", cui_debug_path_to_string(path).get_string());
    }
}

static void remove_state_binding_watch(s_cui_debug_state * state, s_cui_debug_path const & path)
{
    bool removed = false;
    if (state)
    {
        s_cui_debug_path * end = state->binding_watches.end();
        s_cui_debug_path * watch = cui_find(state->binding_watches.begin(), end, path);
        if (watch != end)
        {
            state->binding_watches.erase(watch);
            removed = true;
        }
    }
    if (!removed)
    {
        generate_event(_event_error, "cui:debug: couldn't remove binding watch '%s'", cui_debug_path_to_string(path).get_string());
    }
}

static void clear_state_binding_watches(s_cui_debug_state * state)
{
    if (state)
    {
        state->binding_watches.clear();
    }
}

static void clear_state(s_cui_debug_state * state)
{
    if (state)
    {
        state->property_watches.clear();
        state->binding_watches.clear();
    }
}
