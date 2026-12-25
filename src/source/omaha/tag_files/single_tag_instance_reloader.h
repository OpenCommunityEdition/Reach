#pragma once
#ifndef __SINGLE_TAG_INSTANCE_RELOADER_H__
#define __SINGLE_TAG_INSTANCE_RELOADER_H__

/* ---------- headers */

#include "omaha\cseries\cseries_strings.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_files.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_groups_sync.h"

/* ---------- constants */

/* ---------- definitions */

class c_single_tag_instance_reloader
{
public:
    c_single_tag_instance_reloader(void);
    ~c_single_tag_instance_reloader(void);
    void initialize(char const * name, e_tag_instance_loader_priority loader_priority, e_tag_files_sync_source sync_source);
    void reset_quick_preview_tag_list(void);
    void dispose(void);
    s_tag_block * get_block(void);
    s_tag_block * get_block_ifp(void);
    void set_block_context(unsigned long group_tag, char const * name);
    void set_block_context_ifp(unsigned long group_tag, char const * name);
    bool check_block_context_ifp(unsigned long group_tag, char const * name);
    bool set_block_delay_load_file(unsigned long group_tag, char const * name, bool needs_byteswapping, s_file_reference * out_file);
    void create_file_reference(char const * name, unsigned long group_tag, bool needs_byteswapping, s_file_reference * out_file);
    long get_file_reference(char const * name, unsigned long group_tag, s_file_reference * out_file);
    void clear_block(void);

private:
    enum e_block_context
    {
        _block_context_none = 0,
        _block_context_block,
        _block_context_block_ifp,
        _block_context_delay_load_file,
    };

    enum
    {
        k_maximum_quick_preview_tags = 16,
    };

    struct s_quick_preview_tag
    {
        unsigned long group_tag;
        char name[256];
        bool needs_byteswapping;
    };

    class c_instance_loader_redirector_thunk :
        public c_tag_instance_loader_redirector
    {
    public:
        c_instance_loader_redirector_thunk(c_single_tag_instance_reloader * self);
        virtual c_tag_instance_loader * lookup_instance_loader(s_tag_group const * group, char const * name, c_load_tag_flag flags);
        virtual void reset_instance_loader(void);
        virtual char const * get_name(void);
        virtual void release_instance_loader(c_tag_instance_loader * instance_loader);

    private:
        c_single_tag_instance_reloader * m_self;
    };

    class c_instance_loader_thunk :
        public c_tag_instance_loader
    {
    public:
        c_instance_loader_thunk(c_single_tag_instance_reloader * self);
        virtual bool load_into_block(s_tag_block * block, s_tag_group const * group, char const * name, c_load_tag_flag flags, e_tag_file_open_result * out_open_result, bool * out_byteswapped, unsigned long * out_checksum, c_tag_alternate_stream_consumer * stream_consumer);

    private:
        c_single_tag_instance_reloader * m_self;
    };

    class c_sync_source_thunk :
        public c_tag_file_sync_source
    {
    public:
        c_sync_source_thunk(c_single_tag_instance_reloader * self);
        virtual void idle(void);
        virtual bool any_changes(void);
        virtual void begin(void);
        virtual c_tag_file_difference_iterator * get_difference_iterator(void);
        virtual void dispose_difference_iterator(c_tag_file_difference_iterator * difference_iterator);
        virtual void end(void);
        virtual char const * get_name(void);

    private:
        c_single_tag_instance_reloader * m_self;
    };

    class c_sync_difference_iterator_thunk :
        public c_tag_file_difference_iterator
    {
    public:
        c_sync_difference_iterator_thunk(c_single_tag_instance_reloader * self);
        virtual void reset(void);
        virtual bool next(void);
        virtual bool get_changed_tag_file(s_tag_files_sync_file * out_file);

    private:
        c_single_tag_instance_reloader * m_self;
    };

    c_typed_opaque_data<c_instance_loader_redirector_thunk, 8, 4> m_instance_loader_redirector;
    c_typed_opaque_data<c_instance_loader_thunk, 8, 4> m_instance_loader;
    c_typed_opaque_data<c_sync_source_thunk, 8, 4> m_sync_source;
    c_typed_opaque_data<c_sync_difference_iterator_thunk, 8, 4> m_sync_difference_iterator;
    c_static_string<64> m_instance_loader_name;
    e_tag_instance_loader_priority m_instance_loader_priority;
    c_static_string<64> m_sync_source_name;
    e_tag_files_sync_source m_sync_source_type;
    bool m_difference_visited;
    e_block_context m_block_context;
    s_tag_block m_block;
    unsigned long m_block_group_tag;
    char m_block_name[256];
    s_quick_preview_tag m_quick_preview_tags[k_maximum_quick_preview_tags];
    long m_quick_preview_tag_head;
    long m_quick_preview_tag_tail;
    unsigned long m_block_ifp_group_tag;
    char m_block_ifp_name[256];
    s_tag_block m_block_ifp;
};

/* ---------- prototypes */

extern void generate_quick_preview_file_name(long file_index, s_file_reference * out_file);

/* ---------- globals */

/* ---------- public code */

#endif // __SINGLE_TAG_INSTANCE_RELOADER_H__

