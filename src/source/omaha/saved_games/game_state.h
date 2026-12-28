#pragma once
#ifndef __GAME_STATE_H__
#define __GAME_STATE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_game_state_header
{
    s_game_state_header(void);

    unsigned long header_data[0x1E720 / sizeof(unsigned long)];
};

/* ---------- prototypes */

extern bool game_state_read_header_from_persistent_storage_blocking(enum e_controller_index controller_index, s_game_state_header * out_header);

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

/* ---------- globals */

extern bool game_state_verify_on_write;

/* ---------- public code */

#endif // __GAME_STATE_H__

