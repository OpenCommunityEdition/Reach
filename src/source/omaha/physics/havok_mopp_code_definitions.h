#pragma once
#ifndef __HAVOK_MOPP_CODE_DEFINITIONS_H__
#define __HAVOK_MOPP_CODE_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern class hkpMoppCode * havok_mopp_code_definitions_get_mopp_code(struct s_tag_block const * mopp_codes, long mopp_code_index);

extern void mopp_code_data_byte_swap_data(void * source, void * dest, long size, bool unknown);
extern void mopp_code_data_teardown_hack(void * dest, long size);
extern void havok_mopp_code_definitions_fixup(struct s_tag_block * mopp_codes);

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_MOPP_CODE_DEFINITIONS_H__
