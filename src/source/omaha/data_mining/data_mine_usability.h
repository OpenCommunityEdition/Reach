#pragma once
#ifndef __DATA_MINE_USABILITY_H__
#define __DATA_MINE_USABILITY_H__

class c_datamine;
extern void data_mine_usability_add_basic_information(c_datamine * datamine);
extern char const * data_mine_get_tag_name(long tag_index);

/* ---------- prototypes */

extern void data_mine_usability_restore_from_gamestate(long game_state_proc_flags);

#endif // __DATA_MINE_USABILITY_H__
