#pragma once
#ifndef __PC_SHADER_COMPILER_H__
#define __PC_SHADER_COMPILER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


struct _D3DXMACRO;
struct ID3DXInclude;
struct ID3DXBuffer;

extern long shader_compiler_pc(
    char const * source_data,
    unsigned int source_data_length,
    _D3DXMACRO const * defines,
    ID3DXInclude * include,
    char const * function_name,
    char const * profile,
    unsigned long flags,
    ID3DXBuffer ** shader,
    ID3DXBuffer ** error_messages);

#endif // __PC_SHADER_COMPILER_H__

