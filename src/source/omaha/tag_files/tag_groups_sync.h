#pragma once
#ifndef __TAG_GROUPS_SYNC_H__
#define __TAG_GROUPS_SYNC_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum e_tag_files_sync_source
{
    _tag_files_sync_source_default = 0,
    _tag_files_sync_source_remote,
    k_tag_files_sync_source_count,
};

enum e_tag_reload_flag
{
    _tag_reload_map_reset_bit = 0,
    _tag_reload_lights_reset_bit,
    _tag_reload_active_zone_set_bit,
    _tag_reload_havok_environment_bit,
    _tag_reload_structure_materials_bit,
    _tag_reload_scripts_bit,
    _tag_reload_in_place_bit,
    _tag_reload_structure_seams_bit,
    _tag_reload_bsp_geometry_flags_bit,
};

/* ---------- definitions */

struct s_tag_files_sync_file
{
    unsigned long group_tag;
    char name[256];
};

class c_tag_file_difference_iterator
{
public:
    virtual void reset(void) = 0;
    virtual bool next(void) = 0;
    virtual bool get_changed_tag_file(s_tag_files_sync_file * out_file) = 0;
};

class c_tag_file_sync_source
{
public:
    virtual void idle(void) = 0;
    virtual bool any_changes(void) = 0;
    virtual void begin(void) = 0;
    virtual c_tag_file_difference_iterator * get_difference_iterator(void) = 0;
    virtual void dispose_difference_iterator(c_tag_file_difference_iterator * iterator) = 0;
    virtual void end(void) = 0;
    virtual char const * get_name(void) = 0;
};

class c_default_tag_file_sync_source :
    public c_tag_file_sync_source
{
public:
    virtual void idle(void);
    virtual bool any_changes(void);
    virtual void begin(void);
    virtual c_tag_file_difference_iterator * get_difference_iterator(void);
    virtual void dispose_difference_iterator(c_tag_file_difference_iterator * iterator);
    virtual void end(void);
    virtual char const * get_name(void);
};

struct s_tag_groups_sync_globals
{
    s_static_array<c_tag_file_sync_source *, k_tag_files_sync_source_count> sync_sources;
    c_default_tag_file_sync_source default_sync_source;
    bool reload_requested;
};

/* ---------- prototypes */

extern void tag_files_sync_register_source(e_tag_files_sync_source source_type, c_tag_file_sync_source * sync_source);
extern void tag_files_sync_unregister_source(e_tag_files_sync_source source_type, c_tag_file_sync_source * sync_source);
extern void tag_groups_sync_initialize(void);
extern void tag_groups_sync_dispose(void);
extern void tag_groups_sync_reload_fake(char const * path);
extern void tag_groups_sync_reload_tags(void);
extern void tag_groups_sync_prepare_for_tag_reload(unsigned long reload_flags);
extern void tag_groups_sync_recover_from_tag_reload(unsigned long reload_flags);
extern void tag_groups_sync_update_from_source(c_tag_file_sync_source * sync_source, class c_tag_marker * reload_marker);
extern void tag_groups_sync_update(void);
extern void tag_groups_sync_ensure_enough_memory(void);

/* ---------- globals */

extern bool g_time_xsync;
extern bool allow_restricted_active_zone_reloads;
extern bool force_xsync_memory_buyback;

/* ---------- public code */

#endif // __TAG_GROUPS_SYNC_H__

