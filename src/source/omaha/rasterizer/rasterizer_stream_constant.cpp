/* ---------- headers */

#include "omaha\rasterizer\rasterizer_stream_constant.h"

/* ---------- public code */

void c_rasterizer_stream_constant::set_d3d_stream(
    void * buffer,
    unsigned long size,
    GPUSURFACESWAP swap,
    GPUSURFACENUMBER number,
    GPUCOLORFORMAT format,
    GPUENDIAN128 endian)
{
    GPU_SET_MEMEXPORT_STREAM_CONSTANT(
        reinterpret_cast<GPU_MEMEXPORT_STREAM_CONSTANT *>(this),
        buffer,
        size,
        swap,
        number,
        format,
        endian);
}
