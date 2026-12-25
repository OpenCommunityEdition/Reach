#pragma once
#ifndef __ONLINE_URL_H__
#define __ONLINE_URL_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

enum e_content_item_category;
struct s_online_file_search_query;
struct s_online_file_tag;

class c_url_string :
    public c_static_string<256>
{
public:
    c_url_string(void);
    c_url_string(char const * string);
    void append_parameter_string(char const * name, char const * value);
    void append_parameter_string_as_hex(char const * name, char const * value);
    void append_parameter_qword(char const * name, unsigned __int64 value);
    void append_parameter_long(char const * name, long value);
    void append_parameter_dword(char const * name, unsigned long value);
    void append_parameter_name(char const * name);

private:
    void append_start_parameter_list_token_if_needed(void);
    bool start_parameter_list_token_exists(void);
    void append_start_parameter_list_token(void);
    void append_next_parameter_token(void);
};

/* ---------- prototypes */

extern void online_url_make_shared_files_get_catalog(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, char const * locale);
extern void online_url_make_shared_files_get_catalog_summaries(c_url_string * url, unsigned __int64 user_id, unsigned __int64 const * share_xuids, long share_xuid_count);
extern void online_url_make_shared_files_delete(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id);
extern void online_url_make_shared_files_get_search_summary(c_url_string * url, unsigned __int64 user_id, s_online_file_search_query const * search_query);
extern void online_url_make_shared_files_get_search_results(c_url_string * url, unsigned __int64 user_id, s_online_file_search_query const * search_query, long page, char const * locale);
extern void online_url_make_shared_files_tag(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id, s_online_file_tag const * tag);
extern void online_url_make_shared_files_get_details(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id, char const * locale);
extern void online_url_make_shared_files_get_predefined_search_summary(c_url_string * url, unsigned __int64 user_id, long search_id);
extern void online_url_make_shared_files_get_predefined_search_results(c_url_string * url, unsigned __int64 user_id, long search_id, e_content_item_category category, long page, char const * locale);
extern void online_url_make_shared_files_post_recommendation(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id, unsigned __int64 server_id);
extern void online_url_make_shared_files_get_recommendations(c_url_string * url, unsigned __int64 user_id, unsigned __int64 share_id);
extern void online_url_initialize(void);
extern void online_url_dispose(void);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_URL_H__

