#pragma once
#ifndef __GAME_STATE_H__
#define __GAME_STATE_H__

/* ---------- headers */

#ifdef __GAME_STATE_WITH_OPTIONS__
#include "omaha\game\game_options.h"
#endif

/* ---------- constants */

/* ---------- definitions */

struct s_game_state_header
{
    s_game_state_header(void);

#ifdef __GAME_STATE_WITH_OPTIONS__
    union
    {
        unsigned long header_data[0x1E720 / sizeof(unsigned long)];
        struct
        {
            unsigned char header_metadata[0x130];
            s_game_options options;
        };
    };
#else
    unsigned long header_data[0x1E720 / sizeof(unsigned long)];
#endif
};

/* ---------- prototypes */

extern bool game_state_read_header_from_persistent_storage_blocking(enum e_controller_index controller_index, s_game_state_header * out_header);
extern bool game_state_header_valid_for_saving(s_game_state_header const * header);
extern bool player_identifier_exists_in_game_header(struct s_player_identifier const * player_identifier, s_game_state_header const * header);

extern void game_state_reset_mapping(long game_state_proc_flags);
extern void game_state_handle_saved_game(long game_state_proc_flags);
extern void game_state_set_revert_time(long game_state_proc_flags);
extern void game_state_restore_internal(long game_state_proc_flags);
extern void game_state_store_tag_file_checksum(long game_state_proc_flags);
extern void game_state_lock(bool lock);
extern void game_state_security_write_signature(bool use_insecure_signature, void * header);
extern void game_state_security_invalidate_signature(void);
extern bool game_state_security_verify_signature_secure(void * header);
extern bool game_state_security_verify_signature_insecure(void * header);
extern bool game_state_is_locked(void);
extern void game_state_buffer_handle_read(void);

/* ---------- globals */

extern bool game_state_verify_on_write;

/* ---------- public code */

#endif // __GAME_STATE_H__
