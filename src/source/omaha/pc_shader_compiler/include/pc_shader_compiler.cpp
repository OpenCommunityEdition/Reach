/* ---------- headers */

#include "omaha\pc_shader_compiler\include\pc_shader_compiler.h"

/* ---------- public code */

long shader_compiler_pc(
    char const * source_data,
    unsigned int source_data_length,
    _D3DXMACRO const * defines,
    ID3DXInclude * include,
    char const * function_name,
    char const * profile,
    unsigned long flags,
    ID3DXBuffer ** shader,
    ID3DXBuffer ** error_messages)
{
    return 0x80004005L;
}
