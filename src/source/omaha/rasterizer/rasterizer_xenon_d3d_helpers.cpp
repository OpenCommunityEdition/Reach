/* ---------- headers */

#include "omaha\rasterizer\rasterizer_xenon_d3d_helpers.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "foundation\baselib\datatypes\static_string.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\graphicslib\\rasterizer_xenon_d3d_helpers.cpp"

/* ---------- public code */

bool d3d_resource_locked_direct(D3DDevice * d3d_device, D3DResource * d3d_resource)
{
    assert_tag_debug_untracked_jul_11_2011(20, d3d_resource);

    bool in_use = d3d_resource->ReferenceCount > 1;
    bool set = d3d_resource->IsSet(d3d_device) != 0;
    bool is_busy = d3d_resource->IsBusy() != 0;
    bool locked = in_use || set || is_busy;

    vassert_tag_debug_untracked_jul_11_2011(32, !locked,
        c_string_builder("D3D Resource is still locked on: RefCount %d, Set %d, Busy %d",
            d3d_resource->ReferenceCount, set ? 1 : 0, is_busy ? 1 : 0));
    return locked;
}

bool d3d_resource_is_locked_volatile(D3DResource * d3d_resource)
{
    D3DDevice * d3d_device = c_rasterizer::get_device();
    bool locked = d3d_resource_locked_direct(d3d_device, d3d_resource);
    assert_tag_debug_untracked_jul_11_2011(43, !locked);
    return locked;
}
